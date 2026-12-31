//
// Created by URANIUM on 07/12/2026.
//

#include "Database.h"

#include "Error.h"

#include <sqlite_orm/sqlite_orm.h>
#include <string>
#include <tuple>

namespace scrabble {

using namespace sqlite_orm;

void Database::run_migrations() const {
    try {
        storage.sync_schema();
    } catch (const std::exception& e) {
        throw DatabaseError(e.what());
    }
}

std::optional<Player> Database::find_player(const std::string_view name) const {
    try {
        const auto players = storage.get_all<Player>(where(c(&Player::name) == std::string(name)));
        if (players.empty())
            return std::nullopt;
        return players.front();
    } catch (const std::exception& e) {
        throw DatabaseError(e.what());
    }
}

Player Database::create_player(const std::string_view name) const {
    Player player{0, std::string(name)};
    try {
        player.identifier = storage.insert(player);
    } catch (const std::exception& e) {
        throw DatabaseError(e.what());
    }
    return player;
}

PlayerScore Database::get_or_create_score(const int player_id) const {
    try {
        const auto scores =
            storage.get_all<PlayerScore>(where(c(&PlayerScore::player_id) == player_id));
        if (!scores.empty())
            return scores.front();

        PlayerScore score{0, player_id, 0};
        score.identifier = storage.insert(score);
        return score;
    } catch (const std::exception& e) {
        throw DatabaseError(e.what());
    }
}

void Database::add_points(const int player_id, const int delta) const {
    try {
        auto score = get_or_create_score(player_id);
        score.points += delta;
        storage.update(score);
    } catch (const DatabaseError&) {
        throw;
    } catch (const std::exception& e) {
        throw DatabaseError(e.what());
    }
}

Database::Database(const std::string_view& path)
    : path(path), storage(detail::make_database_storage(std::string(path))) {}

} // namespace scrabble
