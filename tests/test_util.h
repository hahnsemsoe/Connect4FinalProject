#ifndef CONNECT4FINALPROJECT_TEST_UTIL_H
#define CONNECT4FINALPROJECT_TEST_UTIL_H

// Tiny test helper (no external framework needed).
// CHECK(cond) records a failure and keeps going; finishTests() reports the result.
#include <iostream>

namespace testutil {
    inline int& failures() { static int f = 0; return f; }
    inline int& checks()   { static int c = 0; return c; }
}

#define CHECK(cond)                                                          \
    do {                                                                     \
        ++testutil::checks();                                                \
        if (!(cond)) {                                                       \
            ++testutil::failures();                                          \
            std::cout << "  FAIL: " #cond "  (" << __FILE__ << ":"           \
                      << __LINE__ << ")\n";                                  \
        }                                                                    \
    } while (0)

#define RUN(testFn)                                                          \
    do { std::cout << "[ RUN  ] " #testFn "\n"; testFn(); } while (0)

// Returns the process exit code: 0 = all passed, 1 = something failed.
inline int finishTests(const char* suite) {
    std::cout << suite << ": " << testutil::checks() - testutil::failures()
              << "/" << testutil::checks() << " checks passed\n";
    return testutil::failures() == 0 ? 0 : 1;
}

#endif
