//
// Created by URANIUM on 29/12/2026.
//

#include "Utils.h"

#include "Config.h"

#include <algorithm>
#include <cctype>
#include <iostream>
#include <ostream>
#include <string>
#include <termcolor/termcolor.hpp>

namespace scrabble {
std::string to_lower(const std::string_view str) {
    std::string result(str);
    std::transform(result.begin(), result.end(), result.begin(), [](const unsigned char character) {
        return static_cast<char>(std::tolower(character));
    });
    return result;
}

void prompt(const std::string_view& msg) {
    std::cout <<termcolor::green << APP_REPL_PROMPT << " " << msg << termcolor::reset<< std::endl;
}

std::string trim_whitespace(const std::string_view& value) {
    auto is_space = [](unsigned char character) { return std::isspace(character); };

    std::string result(value);
    result.erase(result.begin(), std::find_if_not(result.begin(), result.end(), is_space));

    result.erase(std::find_if_not(result.rbegin(), result.rend(), is_space).base(), result.end());

    return result;
}
} // namespace scrabble
