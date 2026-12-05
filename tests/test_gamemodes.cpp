/**
* Grant Aubry
 * Trivia Final
 * 12/3/26
 */

#include "test_gamemodes.h"
#include "../game_modes/break_the_bank_mode.h"
#include "../game_modes/chaos_mode.h"
#include "../game_modes/classic_mode.h"
#include "../game_modes/trial_mode.h"
#include "../questions/question_bank.h"
#include <cassert>
#include <cstdio>
#include <fstream>
#include <iostream>
#include <random>
#include <sstream>
#include <string>

namespace {

void populateBank(question_bank& bank, const std::string& content, std::mt19937& rng) {
    const std::string tempFile = "temp_gamemode_questions.txt";
    std::ofstream out(tempFile);
    assert(out.is_open());
    out << content;
    out.close();

    assert(bank.loadFromFile(tempFile, rng));
    std::remove(tempFile.c_str());
}

std::string repeatInputs(const std::string& choice, const size_t count) {
    std::string result;
    for (size_t i = 0; i < count; ++i) {
        result += choice + "\n";
    }
    return result;
}

void testClassicModeFinaleMultiplierAndStreakCarryover() {
    std::mt19937 rng(42);
    question_bank bank;
    populateBank(bank,
                 "History | TF | H1 | True\n"
                 "History | TF | H2 | True\n"
                 "Science | TF | S1 | True\n"
                 "Science | TF | S2 | True\n",
                 rng);

    // 2 rounds of 2 questions; Round 2 triggers 2x finale multiplier; streak carries across rounds
    classic_mode mode(bank, rng, 2, 2, "Classic Test");
    std::istringstream input(repeatInputs("A", 4));
    std::ostringstream output;
    mode.startGame(input, output);

    // R1: 110 + 120 = 230 | R2 (2x): (130 * 2) + (140 * 2) = 540 -> Total: 770
    assert(mode.getModeTitle() == "Classic Test");
    assert(mode.getTotalQuestionsAnswered() == 4);
    assert(mode.getTotalCorrect() == 4);
    assert(mode.getActiveStreak() == 4);
    assert(mode.getOverallBestStreak() == 4);
    assert(mode.getTotalScore() == 770);
    assert(output.str().find("FINAL ROUND: DOUBLE POINTS ACTIVE!") != std::string::npos);
}

void testChaosModeScalingMultipliers() {
    std::mt19937 rng(7);
    question_bank bank;
    populateBank(bank,
                 "Cat | TF | Q1 | True\n"
                 "Cat | TF | Q2 | True\n"
                 "Cat | TF | Q3 | True\n",
                 rng);

    // 3 rounds of 1 question -> multipliers: 1x, 1x, 2x
    chaos_mode mode(bank, rng, 3, 1);
    std::istringstream input(repeatInputs("A", 3));
    std::ostringstream output;
    mode.startGame(input, output);

    assert(mode.getTotalQuestionsAnswered() == 3);
    assert(mode.getTotalCorrect() == 3);
    assert(mode.getOverallBestStreak() == 3);
    assert(output.str().find("(2x SCORE MULTIPLIER)") != std::string::npos);
}

void testBreakTheBankWinAndLoss() {
    std::mt19937 rng(11);
    question_bank bank;
    populateBank(bank,
                 "Cat | TF | Q1 | True\n"
                 "Cat | TF | Q2 | True\n"
                 "Cat | TF | Q3 | True\n",
                 rng);

    // Scenario 1: Survive all 3 questions with 1 life
    break_the_bank_mode winMode(bank, rng, 3, 1);
    std::istringstream winIn(repeatInputs("A", 3));
    std::ostringstream winOut;
    winMode.startGame(winIn, winOut);

    assert(winMode.getTotalQuestionsAnswered() == 3);
    assert(winMode.getTotalCorrect() == 3);
    assert(winOut.str().find("BANK BROKEN!") != std::string::npos);

    // Scenario 2: Fail immediately on Q1 with 1 life
    break_the_bank_mode loseMode(bank, rng, 3, 1);
    std::istringstream loseIn("B\nA\nA\n");
    std::ostringstream loseOut;
    loseMode.startGame(loseIn, loseOut);

    assert(loseMode.getTotalQuestionsAnswered() == 1);
    assert(loseMode.getTotalCorrect() == 0);
    assert(loseOut.str().find("VAULT LOCKED!") != std::string::npos);
}

void testTrialModeNormalLifeGainAndBoss() {
    std::mt19937 rng(21);
    question_bank mainBank;
    question_bank bossBank;

    // 29 trial questions (1 + 3 + 5 + 8 + 12) + 1 boss question
    std::string mainData;
    for (int i = 0; i < 29; ++i) {
        mainData += "Cat | TF | TrialQ" + std::to_string(i) + " | True\n";
    }
    populateBank(mainBank, mainData, rng);
    populateBank(bossBank, "Boss | TF | FinalBoss | True\n", rng);

    // Normal mode starts with 1 life, gains +1 life at Round 3 (idx 2) and Round 4 (idx 3) -> 3 lives total
    // Miss twice in Round 4 (idx 3), still survive with 1 life, then beat the boss
    trial_mode normalTrial(mainBank, bossBank, rng, false);
    std::string inputs = repeatInputs("A", 9);   // Rounds 1-3 (1 + 3 + 5 = 9 correct)
    inputs += "B\nB\n" + repeatInputs("A", 6);   // Round 4 (2 wrong, 6 right -> 1 life left)
    inputs += repeatInputs("A", 12);             // Round 5 (12 right)
    inputs += "A\n";                             // Boss question (right)

    std::istringstream in(inputs);
    std::ostringstream out;
    normalTrial.startGame(in, out);

    assert(normalTrial.getTotalQuestionsAnswered() == 30);
    assert(normalTrial.getTotalCorrect() == 28);
    assert(out.str().find("VERDICT: Survived!") != std::string::npos);
}

void testTrialModeHardcoreInstantTermination() {
    std::mt19937 rng(99);
    question_bank mainBank;
    question_bank bossBank;

    populateBank(mainBank,
                 "Cat | TF | Q1 | True\n"
                 "Cat | TF | Q2 | True\n"
                 "Cat | TF | Q3 | True\n",
                 rng);
    populateBank(bossBank, "Boss | TF | BossQ | True\n", rng);

    // Hardcore: 1 life, no extra lives, 1 miss on Q1 ends the run immediately without reaching boss
    trial_mode hardcoreTrial(mainBank, bossBank, rng, true);
    std::istringstream in("B\nA\nA\n");
    std::ostringstream out;
    hardcoreTrial.startGame(in, out);

    assert(hardcoreTrial.getTotalQuestionsAnswered() == 1);
    assert(hardcoreTrial.getTotalCorrect() == 0);
    assert(out.str().find("VERDICT: TERMINATED!") != std::string::npos);
}

} // namespace

void runGamemodeTests() {
    testClassicModeFinaleMultiplierAndStreakCarryover();
    testChaosModeScalingMultipliers();
    testBreakTheBankWinAndLoss();
    testTrialModeNormalLifeGainAndBoss();
    testTrialModeHardcoreInstantTermination();
    std::cout << "[PASS] GameMode tests\n";
}
