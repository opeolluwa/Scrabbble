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
class State {
    Dictionary dictionary;
    std::string player;
    Database database;

public:
    State(Dictionary dictionary, std::string_view player, const Database& database);
};
} // namespace scrabble

#endif // SCRABBLE_STATE_H
