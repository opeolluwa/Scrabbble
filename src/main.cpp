#include "Dictionary.h"
#include "GameEngine.h"
#include "GameState.h"
#include "Utils.h"

#include <cstdlib>
#include <format>
#include <iostream>
#include <stdexcept>

using scrabble::Dictionary;
using scrabble::GameState;
using scrabble::ScrabbledWord;
using scrabble::Word;

int main() {

    const Dictionary dictionary{};
    const Database database{"application.db"};

    try {
        dictionary.load_words();
        database.run_migrations();

        std::string player_name;

        scrabble::prompt("Enter player name: ");
        if (!std::getline(std::cin, player_name))
            throw std::runtime_error{"Failed to read player name"};

        player_name = scrabble::to_lower(scrabble::trim_whitespace(player_name));

        if (player_name.empty()) {
            throw std::runtime_error{"Player name cannot be empty"};
        }

        auto player = database.find_player(player_name);
        if (!player.has_value()) {
            player = database.create_player(player_name);
            std::cout << std::format("welcome, {}", player->name) << std::endl;
        } else {
            player = player.value();
            std::cout << std::format("welcome back, {}", player->name) << std::endl;
        }

        GameState state{dictionary, (player.value()), database};
        GameEngine game{state};
        game.preload();
        game.init();
        game.create();
        game.update();

    } catch (std::exception& e) {
        std::cerr << e.what() << std::endl;
        return EXIT_FAILURE;
    }
}