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

std::optional<Player> Database::find_player(const std::string_view identifier) const {
    try {
        const auto player = storage.get_pointer<Player>(std::string(identifier));
        if (!player)
            return std::nullopt;
        return *player;
    } catch (const std::exception& e) {
        throw DatabaseError(e.what());
    }
}

Player Database::create_player(const std::string_view identifier, const std::string_view name) {
    Player player{std::string(identifier), std::string(name)};
    try {
        storage.insert(into<Player>(), columns(&Player::identifier, &Player::name),
                       values(std::make_tuple(player.identifier, player.name)),
                       on_conflict(&Player::identifier)
                           .do_update(set(c(&Player::name) = excluded(&Player::name))));
    } catch (const std::exception& e) {
        throw DatabaseError(e.what());
    }
    return player;
}

Database::Database(const std::string_view& path)
    : path(path), storage(detail::make_database_storage(std::string(path))) {}

} // namespace scrabble
