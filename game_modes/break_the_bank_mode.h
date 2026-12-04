/**
- Grant Aubry
- Trivia Final
- 11/18/26
 */

#ifndef BREAK_THE_BANK_MODE_H
#define BREAK_THE_BANK_MODE_H

#include "base_game_mode.h"
#include <iostream>
#include <random>
#include <string>

class break_the_bank_mode : public base_game_mode {
private:
    int startingLives;
    size_t questionCap;
    size_t lastTargetCount;
    int lastRemainingLives;

    void displayOutcomeBanner(std::ostream& out) const;
    static void storySetUp(std::ostream& out, int lives, size_t totalBank);

protected:
    void executeGame(std::istream& in, std::ostream& out) override;
    void displayModeBanner(std::ostream &out) const override;

public:
    break_the_bank_mode(const question_bank& qBank, std::mt19937& randomEngine, size_t maxQuestions = 0,
        int lives = 3, std::string title = "Break the Bank");
    ~break_the_bank_mode() override = default;
};

#endif // BREAK_THE_BANK_MODE_H
