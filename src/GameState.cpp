//
// Created by URANIUM on 06/12/2026.
//

#include "GameState.h"

#include "Database.h"
#include "Dictionary.h"

#include <memory>
#include <utility>

using scrabble::Database;
using scrabble::Dictionary;
using scrabble::GameState;
using scrabble::Player;

GameState::GameState(Dictionary dictionary, Player player, const Database& database)
    : dictionary(std::move(dictionary)), database(database), player(std::move(player)) {}

void GameState::load_words(const std::string_view& src) const {
    dictionary.load_words(src);
}

Dictionary GameState::get_dictionary() const {
    return dictionary;
}

void GameState::set_dictionary(Dictionary dictionary) {
    this->dictionary = std::move(dictionary);
}

const Database& GameState::get_database() const {
    return database;
}

void GameState::set_database(const Database& database) {
    std::destroy_at(&this->database);
    std::construct_at(&this->database, database);
}

Player GameState::get_player() const {
    return player;
}

void GameState::set_player(Player player) {
    this->player = std::move(player);
}

scrabble::ScrabbledWord GameState::get_current_word() const {
    auto const word = dictionary.fetch_random_word();
    if (!word.has_value()) {
        throw std::runtime_error("No random word found");
    }
    return word.value().load_scrambled();
}