/**
- Grant Aubry
- Trivia Final
- 11/13/26
 */

#include "test_rounds.h"
#include "../questions/true_false.h"
#include "../rounds/base_round.h"
#include "../rounds/chaos_round.h"
#include "../rounds/classic_round.h"
#include <cassert>
#include <iostream>
#include <memory>
#include <random>
#include <sstream>
#include <string>
#include <vector>

namespace {

std::vector<std::unique_ptr<base_question>> buildSamplePool() {
    std::vector<std::unique_ptr<base_question>> pool;
    pool.push_back(std::make_unique<true_false>("Science", "Q1", "True"));
    pool.push_back(std::make_unique<true_false>("Science", "Q2", "False"));
    pool.push_back(std::make_unique<true_false>("Science", "Q3", "True"));
    return pool;
}

std::vector<base_question*> toRawPointers(const std::vector<std::unique_ptr<base_question>>& pool) {
    std::vector<base_question*> raw;
    for (const auto& q : pool) {
        raw.push_back(q.get());
    }
    return raw;
}

void testClassicRoundConstructorsAndScoring() {
    auto pool = buildSamplePool();
    classic_round defaultRound(toRawPointers(pool));
    assert(defaultRound.getCategory() == "Random");
    assert(defaultRound.getRoundTitle() == "Random");
    assert(defaultRound.getQuestionCount() == 3);

    classic_round sciRound("Science", toRawPointers(pool));
    assert(sciRound.getCategory() == "Science");

    // A=True (110 pts, streak 1), B=False (120 pts, streak 2), B=wrong (0 pts, streak 0)
    std::istringstream input("A\nB\nB\n");
    std::ostringstream output;
    sciRound.playRound(input, output);

    assert(sciRound.getQuestionsAttempted() == 3);
    assert(sciRound.getCorrectCount() == 2);
    assert(sciRound.getRoundScore() == 230);
    assert(sciRound.getCurrentStreak() == 0);
    assert(sciRound.getBestStreak() == 2);
}

void testInputValidationAndMultipliers() {
    auto pool = buildSamplePool();
    classic_round round("Science", toRawPointers(pool));

    // Rejects multi-char ("AB"), out-of-range ("C" for TF), and digits ("1") before accepting lowercase "a"
    // Starting streak = 2 -> first answer hits streak 3 -> (100 + 30) * 2x multiplier = 260 pts
    std::istringstream input("AB\nC\n1\na\nb\na\n");
    std::ostringstream output;
    round.playRound(input, output, 2, 2, nullptr);

    assert(round.getCorrectCount() == 3);
    assert(round.getBestStreak() == 5);
    assert(round.getRoundScore() == (130 * 2) + (140 * 2) + (150 * 2));
    assert(output.str().find("Invalid choice.") != std::string::npos);
}

void testLifeDepletionStopsRoundEarly() {
    auto pool = buildSamplePool();
    classic_round round("Science", toRawPointers(pool));

    int lives = 2;
    // Two wrong answers ("B" on Q1, "A" on Q2) exhaust 2 lives; Q3 should never be attempted
    std::istringstream input("B\nA\nA\n");
    std::ostringstream output;
    round.playRound(input, output, 0, 1, &lives);

    assert(lives == 0);
    assert(round.getQuestionsAttempted() == 2);
    assert(round.getCorrectCount() == 0);
    assert(round.getRoundScore() == 0);
}

void testChaosRoundPointBounds() {
    auto pool = buildSamplePool();
    std::mt19937 rng(42);
    chaos_round round(toRawPointers(pool), rng);

    assert(round.getRoundTitle() == "Chaos");

    // Q1 correct (streak 1 -> +60..+260), Q2 wrong (streak 0 -> -50..-150), Q3 correct (streak 1 -> +60..+260)
    std::istringstream input("A\nA\nA\n");
    std::ostringstream output;
    round.playRound(input, output);

    assert(round.getQuestionsAttempted() == 3);
    assert(round.getCorrectCount() == 2);
    assert(round.getBestStreak() == 1);
    // Net score must fall within theoretical min (60 - 150 + 60 = -30) and max (260 - 50 + 260 = 470)
    assert(round.getRoundScore() >= -30 && round.getRoundScore() <= 470);
}

} // namespace

void runRoundTests() {
    testClassicRoundConstructorsAndScoring();
    testInputValidationAndMultipliers();
    testLifeDepletionStopsRoundEarly();
    testChaosRoundPointBounds();
    std::cout << "[PASS] Round tests\n";
}