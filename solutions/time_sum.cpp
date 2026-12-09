// B2 solution: time z = a + b + c + d in three ways.
// Output: "n t_eager t_et t_loop" (s per evaluation).   ./time_sum > sum.txt

#include <iostream>

#include "eager.hpp"
#include "timing.hpp"
#include "vector.hpp"
#include "vector_expressions.hpp"

using namespace tws;

int main()
{
    double check = 0;  // uses z, so the compiler can't drop the work

    for (int n = 10; n <= 3000000; n *= 2) {
        vector<double> a(n), b(n), c(n), d(n), z(n);
        randomize(a);
        randomize(b);
        randomize(c);
        randomize(d);

        // 3 temporaries per evaluation; the last one is moved into z.
        const double t_eager = time_min([&] {
            z = eager::add(eager::add(eager::add(a, b), c), d);
        });
        check += z[n / 2];

        // One loop, in the templated operator= of tws::vector.
        const double t_et = time_min([&] { z = a + b + c + d; });
        check += z[n / 2];

        // What the expression template should compile to.
        const double t_loop = time_min([&] {
            for (int i = 0; i < n; ++i) {
                z[i] = a[i] + b[i] + c[i] + d[i];
            }
        });
        check += z[n / 2];

        std::cout << n << " " << t_eager << " " << t_et << " " << t_loop
                  << std::endl;
    }
    std::cerr << "check " << check << std::endl;
    return 0;
}
