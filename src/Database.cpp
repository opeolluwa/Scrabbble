//
// Created by URANIUM on 07/12/2026.
//

#include "Database.h"

#include "Config.h"

#include <sqlite_orm/sqlite_orm.h>

namespace scrabble {

using namespace sqlite_orm;

void Database::run_migrations() {
    auto storage =
        make_storage(DATABASE_PATH,
                     make_table(PLAYERS_TABLE_NAME, make_column("identifier", &Player::identifier),
                                make_column("name", &Player::name)));
}

Database::Database(const std::string_view& path) : path(path) {}

} // namespace scrabble
