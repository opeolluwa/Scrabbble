//
// Created by URANIUM on 30/12/2026.
//

#include "GameEngine.h"

#include "Utils.h"

#include <filesystem>
#include <iostream>
#include <memory>
#include <utility>

using namespace scrabble;

void GameEngine::init() const {
    prompt("Choose category");
    std::string topic;
    std::cin >> topic;

    topic = to_lower(trim_whitespace(topic));
    const bool exists = std::ranges::find(topics, topic) != topics.end();

    while (!exists) {
        std::cin.clear();
        std::cerr << std::format(R"(invalid topic "{}")", topic) << std::endl;
    }

    const std::string data_source{std::format("data/{}.json", topic)};
    state.load_words(data_source);
}

void GameEngine::preload() const {
    const std::filesystem::path data_dir{DATA_PATH};

    for (const auto iterator{std::filesystem::directory_iterator(data_dir)};
         auto const& entry : iterator) {
        topics.emplace_back(entry.path().stem().string());
    }
}

GameEngine::GameEngine(GameState state) : state(std::move(state)) {};

GameState GameEngine::get_state() const {
    return state;
}

void GameEngine::set_state(GameState state) const {
    std::destroy_at(&this->state);
    std::construct_at(&this->state, std::move(state));
}

ScrabbledWord GameEngine::load_word() const {
    if (const auto word = this->get_state().get_dictionary().fetch_random_word();
        !word.has_value()) {
        throw std::runtime_error{"Failed to find word in dictionary"};
    } else {
        auto scrabbled_word = word.value().load_scrambled();
        std::cout << scrabbled_word.definition << std::endl;
        std::cout << scrabbled_word.scrambled << std::endl;
        return scrabbled_word;
    }
}

void GameEngine::create() {
    // load player score
    const ScrabbledWord scrabbled_word = load_word();
    process_answer(scrabbled_word);
}

void GameEngine::process_answer(const ScrabbledWord& scrabbled_word) {
    if (game_ended)
        return;

    while (retries > 0) {
        prompt("Enter the real word, you have three attempts");
        std::string answer;
        if (!std::getline(std::cin, answer)) {
            throw std::runtime_error{"Failed to read answer"};
        }

        answer = to_lower(trim_whitespace(answer));
        if (answer == scrabbled_word.word) {
            std::cout << "Correct" << std::endl;
            endgame();
        }

        decrement_retries();
        if (retries > 0) {
            std::cout << std::format("Wrong answer, {} attempt(s) left", retries) << std::endl;
        }
    }

    if (retries == 0) {
        std::cout << std::format("Out of attempts! The word was {}", scrabbled_word.word)
                  << std::endl;
    }
}

void GameEngine::decrement_retries() {
    if (retries > 0) {
        --retries;
    }
}

void GameEngine::reset_retries() {
    retries = 3;
}

void GameEngine::endgame() {
    game_ended = true;
}

void GameEngine::update(){
   while (!game_ended) {
       const ScrabbledWord scrabbled_word = load_word();
       process_answer(scrabbled_word);
   }
}