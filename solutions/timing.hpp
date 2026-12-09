#ifndef TIMING_HPP
#define TIMING_HPP

#include <algorithm>
#include <chrono>

// Calls f once. noinline: every call is a real call, so the compiler cannot
// see that two calls in a row do the same work and merge them into one
// (without it, z = a + b + c + d for small n timed at 0 s).
template <typename F>
[[gnu::noinline]] void call_once(F& f)
{
    f();
}

// Minimum wall time (s) of one call of f().
//   1. warm-up: one call (CPU at full clock, data in cache: hot cache)
//   2. calls per block: doubled until one timed block lasts >= 1e-4 s,
//      far above the clock resolution
//   3. at least min_runs blocks, more while the budget (s) allows
//   4. minimum: noise can only make a run slower
template <typename F>
double time_min(F f, int min_runs = 5, double budget = 0.2)
{
    using clock = std::chrono::steady_clock;

    call_once(f);  // 1. warm-up

    int calls = 1;  // 2.
    double t_block = 0;
    while (true) {
        const auto start = clock::now();
        for (int c = 0; c < calls; ++c) {
            call_once(f);
        }
        t_block = std::chrono::duration<double>(clock::now() - start).count();
        if (t_block >= 1e-4) {
            break;
        }
        calls *= 2;
    }

    const int runs = std::max(min_runs, static_cast<int>(budget / t_block));  // 3.

    double best = t_block / calls;  // 4.
    for (int r = 0; r < runs; ++r) {
        const auto start = clock::now();
        for (int c = 0; c < calls; ++c) {
            call_once(f);
        }
        const double t = std::chrono::duration<double>(clock::now() - start).count();
        best = std::min(best, t / calls);
    }
    return best;
}

#endif
