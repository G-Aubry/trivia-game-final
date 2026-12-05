/**
- Grant Aubry
- Trivia Final
- 11/19/26
 */

#ifndef TRIAL_MODE_H
#define TRIAL_MODE_H

#include "base_game_mode.h"
#include <iostream>
#include <random>
#include <string>
#include <vector>

class trial_mode : public base_game_mode {
private:
    const question_bank& bossBank;
    bool hardcore;

    static void displayIntroStory(bool isHardcore, std::ostream& out);
    static void displayRoundTransition(size_t roundIdx, int& lives, bool isHardcore,
        std::ostream& out);
    static void displayLossVerdict(size_t failedRoundIdx, bool isHardcore, std::ostream& out);
    void playTrialSlice(const std::vector<base_question*>& pool, size_t startIdx,
                        size_t count, int& lives, std::istream& in, std::ostream& out);
    void playBossQuestion(std::istream& in, std::ostream& out);
    static void bossResult(std::ostream& out, int bossLives);
    static void hardcoreIntro(std::ostream& out);
    static void normalIntro(std::ostream& out);
    void roundLoop(int& lives, size_t& roundIdx, std::istream& in, std::ostream& out);

protected:
    void executeGame(std::istream& in, std::ostream& out) override;

public:
    trial_mode(const question_bank& qBank, const question_bank& bossQBank,
               std::mt19937& randomEngine, bool isHardcore = false,
               std::string title = "Trial by Trivia");
    ~trial_mode() override = default;
};

#endif // TRIAL_MODE_H
