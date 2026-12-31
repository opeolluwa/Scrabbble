//
// Created by URANIUM on 06/12/2026.
//

#ifndef SCRABBLE_STATE_H
#define SCRABBLE_STATE_H
#include "Database.h"
#include "Dictionary.h"

#include <string>
using scrabble::Database;

namespace scrabble {
class GameState {
    Dictionary dictionary;
    Database database;
    Player player;
    ScrabbledWord current_word;

public:
    GameState(Dictionary dictionary, Player player, const Database& database);
    void load_words(const std::string_view& src = DATA_SOURCE) const;

    Dictionary get_dictionary() const;
    void set_dictionary(Dictionary dictionary);

    const Database& get_database() const;
    void set_database(const Database& database);

    Player get_player() const;
    void set_player(Player player);

    ScrabbledWord get_current_word() const;
    void reset_current_word();
};
} // namespace scrabble

#endif // SCRABBLE_STATE_H
