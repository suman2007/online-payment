#include "Utils.h"

bool isDigits(const std::string& text, std::size_t length) {
    return text.size() == length &&
           text.find_first_not_of("0123456789") == std::string::npos;
}

std::string mask(const std::string& text) {
    if (text.size() <= 4) return std::string(text.size(), '*');
    return std::string(text.size() - 4, '*') + text.substr(text.size() - 4);
}

std::string csvQuote(const std::string& text) {
    std::string result = "\"";
    for (char c : text) {
        if (c == '"') result += '"'; // a quote is written twice
        result += c;
    }
    return result + "\"";
}
