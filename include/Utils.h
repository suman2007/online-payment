#pragma once

#include <cstddef>
#include <iostream>
#include <limits>
#include <string>

// True if text is exactly `length` digits.
bool isDigits(const std::string& text, std::size_t length);

// Hides all but the last 4 characters, e.g. ************5678.
std::string mask(const std::string& text);

// Puts text in quotes so commas or quotes in it do not break the CSV row.
std::string csvQuote(const std::string& text);

// Templates must be written in full in the header.
// Reads a number; asks again on bad input. Returns false at end of input.
template <typename T>
bool readNumber(const std::string& prompt, T& value) {
    while (true) {
        std::cout << prompt;
        if (std::cin >> value) return true;
        if (std::cin.eof()) return false;
        std::cout << "Please enter a number.\n";
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    }
}
