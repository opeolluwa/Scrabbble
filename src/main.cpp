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
        if (!(std::cin >> player_name))
            throw std::runtime_error{"Failed to read player name"};

        if (player_name.empty()) {
            std::cout << player_name << " is not a valid player name." << std::endl;
            return EXIT_FAILURE;
        }

        player_name = scrabble::to_lower(player_name);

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
            std::cout << scrabbled_word.word << std::endl;
        }

        while (!endgame) {
            std::string answer;

            scrabble::prompt("Enter the real word, you have three attempts");
            std::cin >> answer;

            while (!answer.empty()|| scrabble::to_lower(scrabble::trim_whitespace(answer)) != scrabbled_word.word) {
                short retries{3};
                scrabble::prompt("invalid answer, retry");
                std::cin >> answer;

                if (retries-- <0) {
                    throw std::runtime_error{"Invalid answer"};
                    break;
                }

                retries--;
            }

        }
    } catch (std::exception& e) {
        endgame = true;
        std::cerr << e.what() << std::endl;
        return EXIT_FAILURE;
    }
}