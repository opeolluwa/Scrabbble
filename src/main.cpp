#include "Dictionary.h"
#include "State.h"
#include "Utils.h"

#include <cstdlib>
#include <format>
#include <iostream>
#include <stdexcept>

using scrabble::Dictionary;
using scrabble::State;
using scrabble::Word;

int main() {

    const Dictionary dictionary{};
    const Database database{"application.db"};
    bool endgame{false};

    try {
        dictionary.load_words();
        database.run_migrations();

        std::string player_name;

        while (!endgame) {

            scrabble::prompt("Enter player name: ");
            if (!(std::cin >> player_name))
                throw std::runtime_error{"Failed to read player name"};

            if (player_name.empty()) {
                std::cout << player_name << " is not a valid player name." << std::endl;
                continue;
            }

            player_name = scrabble::to_lower(player_name);
            auto player = database.find_player(player_name);

            if (!player.has_value()) {
                player = database.create_player(player_name);
                std::cout << std::format("welcome, {}", player->name) << std::endl;
            }
            else
                std::cout << std::format("welcome back, {}", player->name) << std::endl;
            break;
        }
    } catch (std::exception& e) {
        endgame = true;
        std::cerr << e.what() << std::endl;
        return EXIT_FAILURE;
    }
}