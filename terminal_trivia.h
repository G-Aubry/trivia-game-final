/**
 * Grant Aubry
 * Terminal Trivia
 * 11/19/26
 */

#ifndef TERMINAL_TRIVIA_H
#define TERMINAL_TRIVIA_H

#include "game_modes/base_game_mode.h"
#include "questions/question_bank.h"
#include <iostream>
#include <memory>
#include <random>
#include <string>

class terminal_trivia {
private:
    std::mt19937 rng;
    question_bank bank;
    question_bank bossBank;
    std::string mainBankPath;
    std::string bossBankPath;

    bool loadDatabases();
    static int promptRangeChoice(int minVal, int maxVal, std::istream& in, std::ostream& out);
    static void displayMainMenu(std::ostream& out);
    std::unique_ptr<base_game_mode> selectClassicVariant(std::istream& in, std::ostream& out);
    std::unique_ptr<base_game_mode> selectChaosVariant(std::istream& in, std::ostream& out);
    std::unique_ptr<base_game_mode> selectBankVariant(std::istream& in, std::ostream& out);
    std::unique_ptr<base_game_mode> selectTrialVariant(std::istream& in, std::ostream& out);
    std::unique_ptr<base_game_mode> createSelectedMode(int choice, std::istream& in, std::ostream& out);
    void runGameLoop(std::istream& in, std::ostream& out);

public:
    explicit terminal_trivia(std::string mainFile = "../question_contents/questions.txt",
                             std::string bossFile = "../question_contents/boss_questions.txt");
    int run(std::istream& in = std::cin, std::ostream& out = std::cout);
};

#endif // TERMINAL_TRIVIA_H
