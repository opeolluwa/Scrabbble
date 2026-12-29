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
    std::string identifier;
    std::string name;
};

namespace detail {
inline auto make_database_storage(const std::string& path) {
    return sqlite_orm::make_storage(
        path, sqlite_orm::make_table(PLAYERS_TABLE_NAME,
                                     sqlite_orm::make_column("identifier", &Player::identifier,
                                                             sqlite_orm::primary_key()),
                                     sqlite_orm::make_column("name", &Player::name)));
}

using DatabaseStorage = decltype(make_database_storage(std::string{}));
} // namespace detail

class Database {
    std::string path;
    mutable detail::DatabaseStorage storage;

public:
    void run_migrations() const;

    [[nodiscard]] std::optional<Player> find_player(std::string_view identifier) const;

    Player create_player(std::string_view identifier, std::string_view name);

    explicit Database(const std::string_view& path = DATABASE_PATH);
};
} // namespace scrabble

#endif // SCRABBLE_DATABASE_H
