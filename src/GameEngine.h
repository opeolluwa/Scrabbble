//
// Created by URANIUM on 30/12/2026.
//

#ifndef SCRABBLE_GAME_ENGINE_H
#define SCRABBLE_GAME_ENGINE_H
#include "GameState.h"

using namespace scrabble;

class GameEngine {
    mutable GameState state;
    mutable std::vector<std::string> topics;
    bool game_ended{false};
    short retries{3};
    int score{0};

    ScrabbledWord load_word() const;

public:
    void init() const;
    void preload() const;
    void create();
    void update();

    void process_answer(const ScrabbledWord& scrabbled_word);
    void reset_retries();
    void decrement_retries();
    void endgame();

    GameEngine(GameState state);
    GameState get_state() const;
    void set_state(GameState state) const;
};

#endif // SCRABBLE_GAME_ENGINE_H
