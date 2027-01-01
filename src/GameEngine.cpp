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
    const auto scrabbled_word = state.get_current_word();
    std::cout << scrabbled_word.definition << "\n" << scrabbled_word.scrambled << std::endl;
    return scrabbled_word;
}

void GameEngine::create() {
    const auto& database = state.get_database();
    const auto player = state.get_player();
    const auto player_score = database.get_or_create_score(player.identifier);
    score = player_score.points;
    std::cout << std::format("Current score: {}", score) << std::endl;

    const ScrabbledWord scrabbled_word = load_word();
    process_answer(scrabbled_word);
}

void GameEngine::process_answer(const ScrabbledWord& scrabbled_word) {
    if (game_ended)
        return;

    while (retries > 0) {
        prompt("Enter the real word, you have three attempts");
        std::string answer;
        std::cin >> answer;

        answer = to_lower(trim_whitespace(answer));
        if (answer == scrabbled_word.word) {
            const auto& database = state.get_database();
            const auto [identifier, name] = state.get_player();
            database.add_points(identifier, 1);
            score += 1;
            std::cout << std::format("Correct! Score: {}", score) << std::endl;
            return;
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

void GameEngine::update() {
    while (!game_ended) {
        reset_retries();
        const ScrabbledWord scrabbled_word = load_word();
        process_answer(scrabbled_word);
    }
}