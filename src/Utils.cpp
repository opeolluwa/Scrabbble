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
#include <string_view>

namespace scrabble {
std::string to_lower(const std::string_view str) {
    std::string result(str);
    std::transform(result.begin(), result.end(), result.begin(), [](const unsigned char character) {
        return static_cast<char>(std::tolower(character));
    });
    return result;
}

void prompt(const std::string_view& msg) {
    std::cout << APP_REPL_PROMPT << " " << msg << std::endl;
}
} // namespace scrabble
