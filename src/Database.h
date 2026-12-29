//
// Created by URANIUM on 07/12/2026.
//

#ifndef SCRABBLE_DATABASE_H
#define SCRABBLE_DATABASE_H

#include "Config.h"

#include <optional>
#include <sqlite_orm/sqlite_orm.h>
#include <string>
#include <string_view>

namespace scrabble {

struct Player {
    int identifier;
    std::string name;
};

class Database {
    std::string path = DATABASE_PATH;

public:
    void run_migrations();

    [[nodiscard]] std::optional<Player> find_player(std::string_view identifier) const;

    Player create_player(std::string_view identifier, std::string_view name);

    explicit Database(const std::string_view& path = DATABASE_PATH);
};
} // namespace scrabble

#endif // SCRABBLE_DATABASE_H
