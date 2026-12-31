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

struct PlayerScore {
    int identifier;
    int player_id;
    int points;
};

namespace detail {
inline auto make_database_storage(const std::string& path) {
    return sqlite_orm::make_storage(
        path,
        sqlite_orm::make_table(PLAYERS_TABLE_NAME,
                               sqlite_orm::make_column("identifier", &Player::identifier,
                                                       sqlite_orm::primary_key().autoincrement()),
                               sqlite_orm::make_column("name", &Player::name)),
        sqlite_orm::make_table(SCORES_TABLE_NAME,
                               sqlite_orm::make_column("identifier", &PlayerScore::identifier,
                                                       sqlite_orm::primary_key().autoincrement()),
                               sqlite_orm::make_column("player_id", &PlayerScore::player_id),
                               sqlite_orm::make_column("points", &PlayerScore::points)));
}

using DatabaseStorage = decltype(make_database_storage(std::string{}));
} // namespace detail

class Database {
    std::string path;
    mutable detail::DatabaseStorage storage;

public:
    void run_migrations() const;

    [[nodiscard]] std::optional<Player> find_player(std::string_view name) const;

    Player create_player(std::string_view name) const;

    [[nodiscard]] PlayerScore get_or_create_score(int player_id) const;

    void add_points(int player_id, int delta) const;

    explicit Database(const std::string_view& path = DATABASE_PATH);
};
} // namespace scrabble

#endif // SCRABBLE_DATABASE_H
