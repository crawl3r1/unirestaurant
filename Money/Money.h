#pragma once
#include <cstdint>
#include <iomanip>
#include <iostream>

class Money {
public:
    static void printPrice(uint64_t cents) {
        std::cout << cents / 100 << '.' << std::setw(2) << std::setfill('0') << cents % 100 << std::setfill(' ');
    }
};
