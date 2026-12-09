// Task B2: time z = a + b + c + d in three ways.
//   1. eager:   eager::add, every + returns a new vector
//   2. et:      the expression templates of vector_expressions.hpp
//   3. loop:    one hand-written loop
// Output: one line per n, "n t_eager t_et t_loop" (seconds per evaluation),
// to the screen; redirect it to sum.txt:   ./time_sum > sum.txt

#include <algorithm>
#include <chrono>
#include <iostream>

#include "eager.hpp"
#include "vector.hpp"
#include "vector_expressions.hpp"

using namespace tws;

// One real call of f: noinline stops the compiler from merging repeated calls.
template <typename F>
[[gnu::noinline]] void call_once(F& f)
{
    f();
}

// Timing function from HW3 (time_lu_method), made generic: f is any code.
// Returns the time (s) of one call: warm-up, several calls per timed block,
// minimum over the blocks.
template <typename F>
double time_it(F f)
{
    const double warmup_time = 0.5;   // s: the CPU reaches full clock speed
    const double block_time  = 1e-5;  // s: one timed block lasts at least this
    const double budget      = 1.0;   // s: total timed time
    const int    min_runs    = 3;     // always at least this many timed blocks

    // 1. Warm-up; also gives the rough time of one call.
    int n_warmup = 0;
    double warm_elapsed = 0.;
    const auto warm_start = std::chrono::steady_clock::now();
    do {
        call_once(f);
        ++n_warmup;
        warm_elapsed = std::chrono::duration<double>(
                           std::chrono::steady_clock::now() - warm_start).count();
    } while (warm_elapsed < warmup_time);
    const double t_call = warm_elapsed / n_warmup;

    // 2. Calls per timed block: enough to fill block_time (1 for large n).
    const int calls_per_block = std::max(1, static_cast<int>(block_time / t_call));

    // 3. Number of timed blocks: fill the budget, at least min_runs.
    const int n_runs = std::max(min_runs,
                                static_cast<int>(budget / (calls_per_block * t_call)));

    // 4. Timed blocks.
    double best = 1e300;
    for (int r = 0; r < n_runs; ++r) {
        const auto start = std::chrono::steady_clock::now();
        for (int c = 0; c < calls_per_block; ++c) {
            call_once(f);
        }
        const auto end = std::chrono::steady_clock::now();
        const double t = std::chrono::duration<double>(end - start).count()
                         / calls_per_block;  // seconds per call
        best = std::min(best, t);
    }
    return best;
}

int main()
{
    for (int n = 10; n <= 3000000; n *= 2) {
        vector<double> a(n), b(n), c(n), d(n), z(n);
        randomize(a);
        randomize(b);
        randomize(c);
        randomize(d);

        double t_eager = time_it([&]() {
            z = eager::add(eager::add(eager::add(a, b), c), d);
        });
        double t_et = time_it([&]() { z = a + b + c + d; });
        double t_loop = time_it([&]() {
            for (int i = 0; i < n; ++i) z[i] = a[i] + b[i] + c[i] + d[i];
        });

        // Use z, so the compiler can't drop the work.
        if (z[0] != a[0] + b[0] + c[0] + d[0]) std::cerr << "wrong result\n";

        std::cout << n << " " << t_eager << " " << t_et << " " << t_loop
                  << std::endl;
    }
    return 0;
}
