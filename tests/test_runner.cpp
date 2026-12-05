/**
- Grant Aubry
- Trivia Final
- 11/11/26
 */

#include "test_questions.h"
#include <iostream>
#include "test_rounds.h"
#include "test_gamemodes.h"

int main() {
    runQuestionTests();
    runRoundTests();
    runGamemodeTests();

    std::cout << "\nAll test suites passed!\n";
    return 0;
}