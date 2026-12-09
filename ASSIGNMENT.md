# Mock graded session 3: expression templates + HW3

**Rules, as on Thursday:** 2h30, no internet, no own notes. Allowed: the course PDFs (slides lecture 8, course text ch. 5), the ES8 sheet and folder, offline cppreference, your **HW3 submission** (`Homeworks/hw3_bienfet_alexandregatien_r0995723/`, the code and the PDF). Don't open `solutions/` before you are done.

Write the answers to the questions in `answers.txt`. Code goes in the given files. Build with the given `Makefile` (`mingw32-make <target>`, `make` on Linux). Plots: `py plot.py ...` (see the top of `plot.py`).

**Suggested timing:** Part A 45 min, B1 15 min, B2 40 min, B3 25 min, B4 25 min. If you get stuck, go to the next task and come back later.

**Grading, as the graders do it:** a correct keyword with no explanation gets almost nothing. Every answer must give the mechanism: what differs → what happens in memory or in the flops → what you see, with numbers.

---

## Part A - Questions (answers.txt)

A1. A colleague writes `z = a + b + c + d;` with the operators of `eager.hpp`-style functions (each `+` returns a new vector), for vectors of length $n$. Count the **flops**, **memory accesses** (reads and writes of vector elements) and **memory allocations**. Then count the same three for the expression templates of `vector_expressions.hpp`. Which of the three explains the difference in run time for large $n$, and why?

A2. With the given `vector_expressions.hpp`, list **in order** the functions that run for the statement `z = a + 2.0 * b;` (with `a`, `b`, `z` of type `tws::vector<double>`). When is the first addition actually done?

A3. `auto e = a + 2.0 * b;` Is the type of `e` determined at compile time or at run time? What is that type? Is `tws::vector<double> f = e;` on the next line correct? Explain.

A4. Why does `vector_sum` store its operands as `V1 const&`, while `scalar_vector_multiply` stores the scalar by value (`S s_`)?

A5. `tws::vector` has a templated `operator=(const V&)` for every `Vector`. Could the library authors delete the ordinary `operator=(const vector&)`? Explain what would happen.

A6. In `lib/twsmatrix/include/vector_operations.hpp` (the eager library), scalar times vector is:

```cpp
template <Vector V1, Scalar T>
vector<T> operator*(const V1& v, T scalar)
{
    vector<T> result(v.size());
    for (int i = 0; i < v.size(); ++i) result[i] = v[i] * scalar;
    return result;
}
```

What goes wrong with `auto w = v * 2;` for `v = (0.3, 0.7)`? What does `w` contain, and how does the expression template version avoid it?

A7. (HW3) In your `lu_recursive`, the recursive call in step 1 gets the **whole left panel** (all $m$ rows), not only the top-left block $A_{00}$. Why? What would go wrong with an LU of $A_{00}$ alone?

A8. (HW3) Explain why your `lu_v2` is faster than `lu_v1`, already for $n = 64$, where the whole matrix fits in L1. Use your Figure 1 numbers.

A9. (HW3) `lu_v2` drops from $n = 1024$ on kortrijk, `lu_v3` does not. Explain with the cache sizes. Is this spatial or temporal locality?

A10. (HW3) In `lu_v4` for $n = 512$, about 10 % of the flops are in the base-case LUs. Why is their share of the run time much larger, and roughly how large is it?

A11. Could expression templates speed up your HW3 `lu_v2` or `lu_v4`? Argue with the three metrics.

---

## Part B - Code

### B1 - Two new expressions (15 min) - `vector_expressions.hpp`

1. **Unary minus** `-v`: a class `vector_negate<V>` and its `operator-`. 
2. **Element-wise product** `v1 * v2` (`z[i] = v1[i] * v2[i]`): a class `vector_product<V1, V2>` and its `operator*`.

Test: `mingw32-make test_expressions && ./test_expressions` must print four zeros.

Answer in `answers.txt`:

- B1.a Why is there no ambiguity between your new `operator*` and the two existing ones for `s * v`?
- B1.b What is `val_t` of `a * f` with `a` a `vector<double>` and `f` a `vector<float>`? Where is it computed?

### B2 - Timing: eager vs expression templates (40 min) - `time_sum.cpp`

1. Write a **reusable timing function**: it takes any piece of code (a lambda), does a warm-up, puts several calls in one timed block when a call is short, repeats, and returns the **minimum** time per call.
2. Time `z = a + b + c + d` in three versions: `eager::add` chained, expression templates, and one hand-written loop. Build with the Makefile (`-O3 -march=native -DNDEBUG`). Run: `./time_sum > sum.txt`.
3. Plot (log-log) with `plot.py`. **Add an asymptotic reference line** to `plot.py`.
4. Answer in `answers.txt`:
   - B2.a Which version is fastest for small $n$, for large $n$? By what factor (give numbers from your file)?
   - B2.b Explain the gap at small $n$ and at large $n$ with flops, memory accesses and allocations. At which $n$ do the vectors stop fitting in L1, L2, L3 (laptop: check your cache sizes; give the formula)?
   - B2.c Is the expression template version as fast as the hand-written loop? Why (or why not)?
   - B2.d Check your small-$n$ times: are they plausible (time per element)? If one is 0 or below 1 ns per element, what happened and how do you fix it?

### B3 - When lazy is wrong or slow (25 min) - `time_nested.cpp`

1. Time `y = A * (B * x)` fully lazy with `matvec_expression.hpp`, against `tmp = B * x; y = A * tmp;`. Check that both give the same `y`. Run for $n = 25 \dots 800$, output to `nested.txt`, plot with reference lines.
2. B3.a What experimental complexity do you see for each? Explain the difference **with a count**: a factor $n$ can't come from cache effects.
3. B3.b Which of the three metrics did the "temp" version increase, and why is that a good trade here?
4. On the 3×3 matrix of ES8, run `x = A * x` and print `x`. Fix it in one line. B3.c Why is `x = x + y` with expression templates *not* wrong?

### B4 - Matrix expressions on top of HW3 (25 min) - `matrix_expressions.hpp`, `lu_residual.cpp`

`lu_residual.cpp` factors random matrices with your `lu_v4`. Check the result with

$$\frac{\|PA_0 - LU\|_F}{\|A_0\|_F}$$

**without storing** $PA_0$, $L$, $U$ or $LU$:

1. `matrix_minus<M1, M2>` and `operator-` for two `Matrix` types.
2. `lu_product<M>`: element $(i, j)$ of $L U$ computed from the packed LU matrix (unit diagonal of $L$ not stored!).
3. `row_permuted<M>`: $P A_0$ from `ipiv` (HW3 convention: row $i$ swapped with row `ipiv[i]`, in order). Build a permutation vector once in the constructor.
4. `frobenius(M)`: the Frobenius norm of any `Matrix`.
5. The residual in one line. Expected: a few $\epsilon_{mach}$.

Answer in `answers.txt`:

- B4.a How many flops does evaluating the residual cost, to leading order? Compare with the LU itself.
- B4.b How many allocations does your version make, and how many $n \times n$ matrices would the eager way (form $PA_0$, $L$, $U$, $LU$, the difference) allocate?
- B4.c What happens if you write `A = lu_product(A);` to "multiply out" the factors in place?
- B4.d Why is a relative residual in a norm a good test here, and why not compare with LAPACK's L and U?

---

When you're done: `mingw32-make clean`, then open `solutions/ANSWERS.md` and correct your own answers, or ask Claude to grade them.
