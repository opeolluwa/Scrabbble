//
// Created by URANIUM on 29/12/2026.
//

#ifndef SCRABBLE_UTILS_H
#define SCRABBLE_UTILS_H

#include <string>
#include <string_view>

namespace scrabble {
std::string to_lower(std::string_view str);

void prompt(const std::string_view& msg);

std::string trim_whitespace(const std::string_view& value);

} // namespace scrabble

#endif // SCRABBLE_UTILS_H
