#include "Dictionary.h"
#include "State.h"

#include <iostream>

using scrabble::Dictionary;
using scrabble::State;
using scrabble::Word;

int main() {

    const Dictionary dictionary{};
    const Database database{"application.db"};

    try {

        dictionary.load_words();
        database.run_migrations();

        // State application_state(dictionary, "alex", database);
        // auto next_word = dictionary.fetch_random_word();
        // // Word word{next_word.has_value() ? next_word.value() : Word::empty()};
    } catch (std::exception& e) {
        std::cerr << e.what() << std::endl;
        return EXIT_FAILURE;
    }

    return 0;
}