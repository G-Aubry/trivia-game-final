/**
- Grant Aubry
- Trivia Final
- 11/18/26
 */

#include "break_the_bank_mode.h"
#include "../rounds/chaos_round.h"
#include <utility>

break_the_bank_mode::break_the_bank_mode(const question_bank& qBank, std::mt19937& randomEngine,
                                         const size_t maxQuestions, const int lives, std::string title)
    : base_game_mode(std::move(title), qBank, randomEngine), questionCap(maxQuestions),
      startingLives(lives), lastRemainingLives(lives), lastTargetCount(0) {}

void break_the_bank_mode::displayOutcomeBanner(std::ostream& out) const {
    out << "\n--------------------------------------------\n";
    if (lastRemainingLives > 0 && lastTargetCount > 0) {
        out << "  BANK BROKEN! You cleared all " << lastTargetCount
            << " questions and claimed your $" << lastTargetCount << " million!\n";
    } else {
        out << "  VAULT LOCKED! Out of lives at question "
            << totalQuestionsAnswered << " of " << lastTargetCount << ".\n";
    }
    out << "--------------------------------------------\n";
}

void break_the_bank_mode::storySetUp(std::ostream& out, const int lives, const size_t totalBank) {
    out << "The only thing standing between you and $" << totalBank << " million are the bank's elaborate"
        << " trivia security questions. Each wrong answer costs a life and brings you one "
        << "step closer to setting off the alarms and losing your prize. If you make it through all the "
        << "questions before running out of lives, the money is all yours. Good Luck!\n";
    out << "Starting Lives: " << lives << "\n";
    out << "Goal: Survive all " << totalBank << " questions in the bank!\n";
}

void break_the_bank_mode::executeGame(std::istream& in, std::ostream& out) {
    size_t totalAvailable = bank.getTotalQuestionCount();
    lastTargetCount = (questionCap > 0) ? std::min(questionCap, totalAvailable) : totalAvailable;
    lastRemainingLives = startingLives;
    storySetUp(out, lastRemainingLives, lastTargetCount);
    std::vector<base_question*> vaultPool = bank.getRandomQuestions(lastTargetCount, rng);
    chaos_round vaultRound(std::move(vaultPool), rng);
    vaultRound.playRound(in, out, activeStreak, 1, &lastRemainingLives);
    recordRoundStats(vaultRound);
    displayOutcomeBanner(out);
}

void break_the_bank_mode::displayModeBanner(std::ostream& out) const {
    out << "\n============================================\n";
    out << "  " << modeTitle << "\n";
    out << "============================================\n";
}
