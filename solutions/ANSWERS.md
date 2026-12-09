<!-- Model answers for ../ASSIGNMENT.md. Code in this folder compiled and run 2026-12-08 on the laptop (i7-8565U: L1d 32 KiB, L2 256 KiB per core, L3 8 MiB; g++ 16.2, -O3 -march=native -DNDEBUG). Numbers from sum.txt and nested.txt here. -->
# Mock graded session 3: model answers

Each answer is written at the length the graders expect: the mechanism, not only the keyword. **Bold** marks the course term they look for.

---

## Part A

**A1.** Flops: $3n$ in both versions (three additions per element). The expression templates don't change the arithmetic.

*Eager:* `t1 = a + b` allocates $n$, reads $2n$, writes $n$. `t2 = t1 + c` and `t3 = t2 + d` do the same. `z = t3` is a **move** assignment (t3 is a temporary), so only a pointer is taken over: no copy. Total: **3 allocations**, $6n$ reads + $3n$ writes = **$9n$ memory accesses**. (If `z = t3` were a copy: $11n$.)

*Expression templates:* `a + b + c + d` builds a `vector_sum<vector_sum<vector_sum<...>>>` object holding references, without computing anything. The templated `operator=` runs one loop: `z[i] = a[i] + b[i] + c[i] + d[i]`. **0 allocations**, $4n$ reads + $n$ writes = **$5n$ accesses**.

For large $n$ the run time comes from the **memory accesses and allocations**. With 3 flops per $9 \cdot 8 = 72$ bytes (eager) or $5 \cdot 8 = 40$ bytes (ET), the arithmetic intensity is below 0.1 flop/byte, far below the roofline ridge. The kernel is **memory bound**, so its time follows the bytes moved, and those drop by almost a factor 2. The allocations add more: each one is a call to `new`/`delete`, and for large vectors fresh pages from the OS that have to be touched for the first time *(extra: page faults)*.

**A2.**
1. `2.0 * b`: `operator*(S const&, V const&)` with `S = double`, which calls the constructor of `scalar_vector_multiply<double, vector<double>>`. It stores `2.0` by value and a reference to `b`. No multiplication yet.
2. `a + (...)`: `operator+(V1 const&, V2 const&)`, which calls the constructor of `vector_sum<vector<double>, scalar_vector_multiply<...>>`. It checks the sizes and stores two references.
3. `z = ...`: the **templated** `vector::operator=(const V&)`, because the right side is not a `vector`.
4. Inside its loop, for each `i`: `vector_sum::operator[](i)` calls `a[i]` (`vector::operator[] const`) and `scalar_vector_multiply::operator[](i)`, which calls `b[i]` and multiplies.
5. At the `;`, the destructors of the two temporary expression objects run.

The first addition is done in step 4, for `i = 0`, inside the assignment loop: **lazy evaluation**.

**A3.** At **compile time**: C++ is statically typed, and `auto` only asks the compiler to deduce the type, which it does from the expression. The type is `tws::vector_sum<tws::vector<double>, tws::scalar_vector_multiply<double, tws::vector<double>>>`, an expression object, not a vector. Nothing is computed by this line.

`tws::vector<double> f = e;` on the next line is **wrong** (undefined behaviour). `e` stores a reference to the `scalar_vector_multiply` object created by `2.0 * b`, a **temporary** that was destroyed at the end of the first statement. So `f = e` reads through a **dangling reference**. It may even print the right numbers by luck, because the dead object's memory still holds the old bytes. Fix: `tws::vector<double> f = a + 2.0 * b;`, so everything is evaluated before the `;`. Also, `e` reads `a` and `b` at the moment of evaluation: if `a` changes between the lines, `f` changes too.

**A4.** A vector operand holds $n$ elements. Copying it into the expression would be an allocation plus $n$ reads and writes, exactly what expression templates avoid. A reference costs one pointer. The vector also lives long enough: it is a named variable that outlives the statement. A scalar is one number: copying it costs nothing, and it is often a temporary literal (the `2.0`). A reference to it could dangle, as in A3. So: big, long-lived operands by `const&`, small or temporary ones by value. (Lecture 8 goes further: a meta-function `reference<V>::type` stores **expressions** by value and **containers** by reference.)

**A5.** No. A template is **never** the copy assignment operator. If the class doesn't declare `operator=(const vector&)`, the compiler declares one itself, and for `x = y` with two `vector<double>` it prefers that non-template over the template. Here the class has a move constructor and move assignment, so the implicit copy assignment is **deleted**, and `x = y` stops compiling ("use of deleted function"). In a class without move operations, the default would copy member by member: a shallow copy of the data pointer, then two vectors share one buffer and both free it. Either way, the ordinary copy assignment must stay.

**A6.** `T` is deduced from the scalar: `2` is an `int`, so the function returns a `vector<int>`. `result[i] = v[i] * 2` computes `0.6` and `1.4` in double, then converts them to `int` on the store, **truncating**: `w = (0, 1)`. No warning with `-Wall` (it's an implicit conversion in an assignment). The expression template computes `val_t` with `decltype(S() * typename V::val_t())` = `decltype(int * double)` = `double`, so `w[i] = 0.6, 1.4`. The result type follows the C++ promotion rules, decided at compile time. (Fix in the eager library: `vector<decltype(T() * typename V1::val_t())>`.)

**A7.** Partial pivoting looks for the largest entry in the **whole remaining column**, on and below the diagonal: all $m - j$ rows. The pivot for column $j < n_1$ can lie in any row, also below row $n_1$. An LU of $A_{00}$ alone would only search the first $n_1$ rows. That is not partial pivoting: it could pick a tiny or zero pivot while a large one sits below, which means division by zero, or multipliers $|l_{ij}| > 1$ and a large backward error. So step 1 factors the tall panel $[A_{00}; A_{10}]$ ($m \times n_1$). It computes $L_{00}$, $L_{10}$, $U_{00}$ and the swaps `ipiv0`, which step 2 applies to the right part. (This is also why the base cases are tall panels in Q4, not $64 \times 64$ blocks.)

**A8.** The only change is the loop order of the update: `lu_v1` runs the inner loop along a row (index $k$), `lu_v2` first computes the multipliers of column $j$, then updates column by column with $i$ inner. Same flops ($\frac23 n^3$), same result. The matrices are **column-major**: a column is contiguous, row neighbours are `ldim` doubles apart. At $n = 64$ the whole matrix (32 KiB) fits in L1, so cache misses can't explain the gap: 8.1 vs 3.7 GFLOP/s. The difference is **vectorization** and the instruction count. The inner loop of `lu_v2` reads and writes contiguous memory with independent iterations, so the compiler uses AVX2 (4 doubles per instruction, `-march=native`). The inner loop of `lu_v1` jumps by `ldim` each step, so it needs one load per element (or strided gathers) and doesn't vectorize well. For larger $n$, `lu_v2` also uses all 8 doubles of each 64-byte cache line it loads (**spatial locality**), while `lu_v1` uses 1 of 8 per line, and the others may be evicted before they are used. That gives its collapse at $n = 128$ (cache-set conflicts at power-of-two strides).

**A9.** `lu_v2` at $n = 1024$: the matrix is $8n^2$ = 8 MiB, the L3 size of kortrijk. Every step $j$ reads and writes the whole trailing matrix: 16 bytes (one load, one store) for 2 flops. From $n = 1024$ that stream comes from RAM, so `lu_v2` becomes memory bound: 8.6 → 7.4 → 3.9 GFLOP/s at 896 / 1024 / 2048. `lu_v3` does most flops in `matmul_blocks` on $128 \times 128$ blocks (128 KiB, they fit in the 256 KiB L2). A block is loaded once and used for many flops before it is evicted: **temporal locality**. So its data comes from L2, whatever $n$ is, and it stays at 7-8.8 GFLOP/s up to 2048. Blocking does not make the arithmetic faster (the inner loops are still plain loops), so `lu_v3` stays at `lu_v2`'s level instead of rising above it.

**A10.** Time = flops / rate. The base cases are tall panels ($512 \times 64$, $448 \times 64$, ...), factored by `lu_v2` at about 8 GFLOP/s. The other 90 % go to BLAS (dgemm, dtrsm), and `lu_v4` as a whole runs at 29 GFLOP/s at $n = 512$. Panels: 8.7 MFLOP / 8 GFLOP/s ≈ 1.1 ms. Total: 89.5 MFLOP / 29 GFLOP/s ≈ 3.1 ms. So the panels take **about 35 %** of the time for 10 % of the flops. Rule: time share = flop share × (overall rate / part rate) = 10 % × 29/8. The remaining 2.0 ms for 80.8 MFLOP is about 40 GFLOP/s, which matches BLAS at large $n$.

**A11.** No. Expression templates remove **temporaries**: they save allocations and memory passes when nested vector expressions would otherwise create intermediate vectors. The LU creates no temporaries. Every update is in place (`A(i,k) -= A(i,j) * a_jk`), and every block is a view, without allocation (no `new` in `lu_v3`). So there is nothing for them to remove: same flops, same accesses, same 0 allocations. What makes the LU fast is the order of the accesses (spatial locality in `lu_v2`, blocking in `lu_v3`) and the kernels (register blocking and vectorization in BLAS), which expression templates don't decide. (At most, a dispatcher in a templated `operator=` could recognise `C = C - A*B` and call `dgemm`: lecture 8, slide 15.)

---

## Part B

**B1.** Code: `vector_expressions.hpp` in this folder. Output: four zeros.

- `vector_negate<V>`: **one** template parameter, `val_t` = `decltype(-typename V::val_t())`, `operator[]` returns `-v_[i]`. `operator-(V const&)` with **one** argument is the unary minus: the compiler tells it apart from the binary `operator-(V1, V2)` by the number of arguments.
- `vector_product<V1, V2>`: a copy of `vector_sum` with `*` in three places (the `decltype`, `operator[]`, the operator).

**B1.a** The three `operator*` templates have different constraints: `(Scalar, Vector)`, `(Vector, Scalar)`, `(Vector, Vector)`. `Scalar` = `std::is_arithmetic`, so a `tws::vector` is not a `Scalar`, and an `int`/`double` is not a `Vector` (no `val_t`, `size()`, `[]`). For each call exactly one template has its constraints satisfied, so overload resolution has a single candidate. Without the concepts, all three would be `operator*(T1, T2)` and the call would be ambiguous (ES7 Q5).

**B1.b** `double`: `decltype(double() * float())` is `double` by the usual arithmetic conversions. It is computed by the **compiler**, at compile time, when it instantiates `vector_product<vector<double>, vector<float>>`. Nothing runs at run time to find the type.

**B2.** Code: `timing.hpp`, `time_sum.cpp`. Laptop data (`sum.txt`, s per evaluation):

| n | eager | ET | loop |
| --- | --- | --- | --- |
| 10 | 2.6e-7 | 1.3e-8 | 1.1e-8 |
| 640 | 1.1e-6 | 2.6e-7 | 2.4e-7 |
| 10 240 | 3.0e-5 | 1.7e-5 | 1.7e-5 |
| 163 840 | 3.5e-3 | 3.2e-4 | 3.0e-4 |
| 2 621 440 | 4.1e-2 | 1.5e-2 | 1.5e-2 |

**B2.a** ET and the loop are fastest everywhere and equal to each other. At $n = 10$ eager is 20 times slower; at large $n$, 2.6 to 10 times slower (factor 2.6 at 2.6M, 10 at 164k).

**B2.b** *Small $n$* (everything in L1): 3 additions of 10 elements take nanoseconds, while each eager call makes **3 allocations** (`new[]`/`delete[]`, about 80 ns each). The eager time is flat at about 0.3 µs up to $n = 160$: it measures the allocations, not the arithmetic. *Large $n$:* both versions are memory bound (3 flops per 72 or 40 bytes). Eager moves $9n$ doubles against $5n$, a factor 1.8, and its 3 temporaries are fresh memory each time: for large blocks the allocator gets new pages from the OS, and the first write to each page costs a page fault *(extra)*. Measured factor 2.6-10, larger than 1.8, because of the allocations. *Cache sizes:* ET touches 5 vectors, $40n$ bytes: L1 (32 KiB) up to $n \approx 800$, L2 (256 KiB) up to $\approx 6\,500$, L3 (8 MiB) up to $\approx 210\,000$. Eager touches 8 vectors ($64n$ bytes), so it leaves each level earlier. In the plot: the ET time per element jumps between 640 and 1280 (L1) and between 82k and 164k (L3 → RAM). The slope is 1 everywhere (reference line $O(n)$): all three versions are $O(n)$, and the gaps are constant factors in accesses and allocations, not in complexity.

**B2.c** Yes, within noise. The expression tree is a compile-time type, and with `-O3` the compiler inlines every `operator[]`, so the loop of the templated `operator=` becomes `z[i] = a[i] + b[i] + c[i] + d[i]`: the same code as the hand-written loop, vectorized the same way. The small objects with references cost nothing at run time. (With polymorphism, every `[i]` would be a virtual call: lecture 8, about 9 times slower.)

**B2.d** Without care, ET and loop gave 0 s at $n = 10$ and 5e-11 s at $n = 80$, which is less than 1 ps per element: impossible. The lambda was inlined into the timing loop, and the compiler saw that calling the same code on the same inputs twice gives the same `z`, so it did the work once. Fix: call `f` through a `[[gnu::noinline]]` function (`call_once` in `timing.hpp`), so every call is a real call whose effect the compiler can't see. Then 1.3e-8 s at $n = 10$, about 1 ns per element plus call overhead, which is plausible. Rule: always check that time per element (or GFLOP/s) is physically possible.

**B3.** Code: `time_nested.cpp`. Laptop data (`nested.txt`): lazy 1.4e-5 → 1.8 s, temp 1.3e-6 → 3.6e-3 s for $n = 25 \to 800$. Relative difference between the two results about 4e-16.

**B3.a** Lazy follows the $O(n^3)$ line, temp the $O(n^2)$ line. At $n = 800$ lazy is 500 times slower. The count: in `A * (B * x)`, element `y[i]` = $\sum_j A(i,j) \cdot (Bx)[j]$, and each `(Bx)[j]` is itself an expression that computes row $j$ of $B$ times $x$, $2n$ flops, **every time it is asked**. So `y[i]` costs $n \cdot (2n + 2) \approx 2n^2$ flops, and all of `y` costs $2n^3$. With the temporary: $2n^2$ for `tmp` and $2n^2$ for `y`, so $4n^2$. A factor $n/2$ in **flops**: that is a complexity difference, not a cache effect.

**B3.b** The temp version adds **one allocation** of $n$ doubles (here `tmp` is allocated once, outside the timing) and $2n$ extra memory accesses (write `tmp`, read it again $n$ times, from cache). That removes $2n^3 - 4n^2$ flops. Lazy evaluation is a good default when each element of a subexpression is used **once**. When it is used many times (here $n$ times), evaluate it into a temporary. A dispatcher in `operator=` could make that choice automatically (lecture 8, slide 15).

**B3.c** `x = A * x` prints `6 5 220` instead of `6 0 42`: **aliasing**. The expression holds a reference to `x`, and the assignment loop overwrites `x[0]` before `(A*x)[1]` is computed, which reads all of `x`. Fix: `x = tws::vector<double>(A * x);`. The templated constructor fills a new vector from the old `x`, then the move assignment takes it over. `x = x + y` is safe: element `i` of `x + y` reads only `x[i]` and `y[i]`, and `x[i]` is read before it is overwritten. Aliasing only bites when element `i` of the result reads **other** positions of the output vector.

**B4.** Code: `matrix_expressions.hpp`, `lu_residual.cpp`. Output: residuals 0, 0.3, 2.2, 2.2, 7.1 $\epsilon$ for $n = 1, 7, 64, 65, 300$. With one pivot changed on purpose: 0.34, so the check catches a wrong `ipiv`.

**B4.a** Element $(i, j)$ costs about $2\min(i, j)$ flops. $\sum_{i,j} 2\min(i,j) \approx 2 \cdot \frac{n^3}{3} = \frac23 n^3$: **the same as the LU itself**. That is natural, since forming $LU$ is the factorization run backwards. The subtraction and the norm add only $O(n^2)$. (A cheaper test: $\|PA_0 x - L(Ux)\| / (\|A_0\|\|x\|)$ for a random $x$, $O(n^2)$, but it only tests one direction.)

**B4.b** Mine: **one** allocation, the permutation vector `p` of $n$ ints, in the constructor of `row_permuted`, once per expression, not per element. Eager: $PA_0$, $L$, $U$, $LU$ and $PA_0 - LU$ = **5 matrices of $n^2$ doubles**, $40n^2$ bytes (2.9 MB at $n = 300$, 320 MB at $n = 2000$), plus writing and reading each one. Same flops.

**B4.c** Aliasing again, and much worse. `lu_product(A)` reads the packed factors from `A` while the templated `matrix::operator=` overwrites `A` element by element (column by column). After column 0 is written, $A(i, 0)$ holds $(LU)(i, 0)$ instead of $L(i, 0)$, and every later element that needs $L(i, 0)$ uses the wrong value. The result is wrong, with no error and no crash. Fix: `matrix<double> B = lu_product(A);`, which evaluates into new storage.

**B4.d** Pivoted LU is **not unique**: with ties, or different rounding, LAPACK can choose other pivots, and then $P$, $L$, $U$ differ while both are correct. What a backward stable LU guarantees is a small **backward error**: $\|PA - LU\|$ of order $n\,\epsilon_{mach}$ times the size of the matrix. So the test is the relative residual. **Relative**, because floating point only gives relative accuracy. In the **Frobenius norm**, because the bound is on the matrix as a whole, not on each entry (a zero entry can get an error of order $\epsilon\,|L||U|$). Tolerance $10\max(m,n)\,\epsilon_{mach}$ (as in your HW3 test). The residual also tests `ipiv`, because $P$ is built from it: the mutation above gives 0.34 instead of $10^{-15}$.
