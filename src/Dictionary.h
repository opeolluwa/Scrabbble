//
// Created by URANIUM on 06/12/2026.
//

#ifndef SCRABBLE_DICTIONARY_H
#define SCRABBLE_DICTIONARY_H

#include "Config.h"
#include "Error.h"
#include "Word.h"

#include <optional>
#include <random>
#include <vector>

namespace scrabble {
class Dictionary {
    mutable std::vector<Word> dictionary;
    mutable std::mt19937 engine{std::random_device{}()};

public:
    std::optional<Word> fetch_random_word() const;

    void load_words(const std::string_view& src = DATA_SOURCE) const;
};
} // namespace scrabble

#endif // SCRABBLE_DICTIONARY_H
