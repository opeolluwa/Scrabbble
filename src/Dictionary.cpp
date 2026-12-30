//
// Created by URANIUM on 06/12/2026.
//

#include "Dictionary.h"

#include "Config.h"
#include "Word.h"

#include <exception>
#include <fstream>
#include <nlohmann/json.hpp>

using nlohmann::json;
using scrabble::WordExtractError;

namespace scrabble {
void Dictionary::load_words(const std::string_view& src) const {
    std::ifstream data_source(src.data());
    if (!data_source)
        throw WordExtractError("Dictionary", "cannot open data source");

    try {
        auto data = json::parse(data_source);
        std::vector<Word> words;
        words.reserve(data.size());
        for (const auto& item : data) {
            auto title = item.at("word").get<std::string>();
            auto definition = item.at("definition").get<std::string>();
            words.emplace_back(title, definition);
        }
        this->dictionary = std::move(words);
    } catch (const std::exception& e) {
        throw WordExtractError("Dictionary", e.what());
    }
}

std::optional<Word> Dictionary::fetch_random_word() const {
    if (this->dictionary.empty())
        return std::nullopt;

    std::uniform_int_distribution<std::size_t> dist(0, this->dictionary.size() - 1);
    return this->dictionary[dist(this->engine)];
}
} // namespace scrabble
