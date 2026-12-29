#include "Dictionary.h"
#include "State.h"
#include "Utils.h"

#include <cstdlib>
#include <format>
#include <iostream>
#include <stdexcept>

using scrabble::Dictionary;
using scrabble::ScrabbledWord;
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

        scrabble::prompt("Enter player name: ");
        if (!std::getline(std::cin, player_name))
            throw std::runtime_error{"Failed to read player name"};

        player_name = scrabble::to_lower(scrabble::trim_whitespace(player_name));

        if (player_name.empty()) {
            throw std::runtime_error{"Player name cannot be empty"};
        }

        if (auto player = database.find_player(player_name); !player.has_value()) {
            player = database.create_player(player_name);
            std::cout << std::format("welcome, {}", player->name) << std::endl;
        } else {
            player = player.value();
            std::cout << std::format("welcome back, {}", player->name) << std::endl;
        }

        ScrabbledWord scrabbled_word{};
        if (auto word = dictionary.fetch_random_word(); !word.has_value()) {
            throw std::runtime_error{"Failed to find word in dictionary"};
        } else {
            scrabbled_word = word.value().load_scrambled();
            std::cout << scrabbled_word.definition << std::endl;
            std::cout << scrabbled_word.scrambled << std::endl;
        }

        short retries{3};
        while (!endgame && retries > 0) {
            scrabble::prompt("Enter the real word, you have three attempts");
            std::string answer;
            if (!std::getline(std::cin, answer)) {
                throw std::runtime_error{"Failed to read answer"};
            }

            answer = scrabble::to_lower(scrabble::trim_whitespace(answer));
            if (answer == scrabbled_word.word) {
                std::cout << "Correct" << std::endl;
                endgame = true;
                break;
            }

            --retries;
            if (retries > 0) {
                std::cout << std::format("Wrong answer, {} attempt(s) left", retries) << std::endl;
            }
        }

        if (retries == 0) {
            std::cout << std::format("Out of attempts! The word was {}", scrabbled_word.word)
                      << std::endl;
        }
    } catch (std::exception& e) {
        endgame = true;
        std::cerr << e.what() << std::endl;
        return EXIT_FAILURE;
    }
}