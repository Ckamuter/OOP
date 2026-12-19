#pragma once
#include <iostream>
#include <stdexcept>

#define CHECK(expr) do { \
    if (!(expr)) { \
        std::cerr << __FILE__ << " line " << __LINE__ << " failed: " #expr << '\n'; \
        throw std::runtime_error("check failed"); \
    } \
} while (false)
