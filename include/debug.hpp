#ifdef __OPTIMIZE__
#define DEBUG_PRINTLN(...) ((void)0)
#define DEBUG_COUT(...) ((void)0)
#else
#include <iostream>
#include <print>
#define DEBUG_PRINTLN(...) std::println(__VA_ARGS__)
#define DEBUG_COUT(...) (std::cout << __VA_ARGS__ << '\n')
#endif
