/**
- Grant Aubry
- Trivia Final
- 11/19/26
 */

#include "trial_mode.h"
#include "../rounds/chaos_round.h"
#include <array>
#include <utility>

constexpr size_t TRIAL_LENGTH = 5;
constexpr int BOSS_MULTIPLIER = 5;
constexpr std::array<size_t, TRIAL_LENGTH> TRIAL_ROUND_SIZES = {1, 3, 5, 8, 12};
constexpr size_t TOTAL_TRIAL_QUESTIONS = 29;

constexpr std::array<const char*, TRIAL_LENGTH> NORMAL_ROUND_DIALOGUE = {
    "Let the Trial Commence. May the odds be ever in your favor.",
    "Congratulations, 1 down, but quite a bit more to go before earning your slot in society.",
    "Maybe there is a brain left in there after all. Take an extra life as payment "
            "for doubting you.",
    "OK... I see you. Take an extra life, you might need it.",
    "You're approaching the Final Verdict. I'm rooting for you."
};

constexpr std::array<const char*, TRIAL_LENGTH> HARDCORE_ROUND_DIALOGUE = {
    "You have 1 life. Fail and there will be no mercy. I'll be waiting.",
    "Congratulations, 1 down, yet so much more to go.",
    "Don't get too excited. Still 3 rounds left and not even halfway through the questions.",
    "You're still here? Vegas must be pulling strings.",
    "Entering the home stretch. Remember, all it takes is one mishap, no pressure."
};

constexpr std::array<const char*, TRIAL_LENGTH> NORMAL_LOSS_LINES = {
    "Out on the very first question? Was that intentional?",
    "Wasn't the first question, still a shameful showing.",
    "Right after getting the extra life? Really?",
    "Just as I was starting to like you...",
    "You were so close. Truly a valiant effort."
};

constexpr std::array<const char*, TRIAL_LENGTH> HARD_LOSS_LINES = {
    "Waste of my time. Couldn't even get 1?",
    "Round 2, 1 further than I thought you'd make it.",
    "You couldn't even make it halfway through the rounds? You stood no chance.",
    "I knew you wouldn't make it. Never a doubt in my mind.",
    "Made it farther than I expected, just not far enough."
};

trial_mode::trial_mode(const question_bank& qBank, const question_bank& bossQBank,
                       std::mt19937& randomEngine, const bool isHardcore, std::string title)
    : base_game_mode(std::move(title), qBank, randomEngine),
      bossBank(bossQBank),
      hardcore(isHardcore) {}

void trial_mode::normalIntro(std::ostream& out) {
    out << "The AI is harsh, but fair. If you impress them with your answering abilities, "
        << "they will provide more leniency as you go. Just don't provide them enough "
        << "evidence to exterminate you. Good Luck!\n";
}

void trial_mode::hardcoreIntro(std::ostream& out) {
    out << "The AI have had you on the radar for a while and are looking for any reason to "
        << "justify ridding society of you. So much as 1 incorrect answer is all they need,"
        << " so you better be on your game. Good Luck!\n";
}

void trial_mode::displayIntroStory(const bool isHardcore, std::ostream& out) {
    out << "The year is 2036 and you are about to be the next victim of the Great "
        << "Knowledge Purge.\nYou have been placed on trial and the only way you "
        << "can make it out alive is by surviving " << TRIAL_LENGTH
        << " rounds of questions with each testing you more than the last.\n";
    if (isHardcore) {
        hardcoreIntro(out);
    } else {
        normalIntro(out);
    }
}

void trial_mode::displayRoundTransition(const size_t roundIdx, int& lives,
                                        const bool isHardcore, std::ostream& out) {
    out << "\n>>> TRIAL " << (roundIdx + 1) << " of " << TRIAL_LENGTH << " <<<\n";
    if (!isHardcore && roundIdx >= 2) {
        ++lives;
    }
    const char* line = isHardcore ? HARDCORE_ROUND_DIALOGUE[roundIdx] :
    NORMAL_ROUND_DIALOGUE[roundIdx];
    out << line << " (Lives: " << lives << ")\n";
}

void trial_mode::displayLossVerdict(const size_t failedRoundIdx, const bool isHardcore,
    std::ostream& out) {
    if (isHardcore) {
        const size_t safeIdx = std::min(failedRoundIdx, HARD_LOSS_LINES.size() - 1);
        out << "\nVERDICT: TERMINATED! \"" << HARD_LOSS_LINES[safeIdx] << "\"\n";
    } else {
        const size_t safeIdx = std::min(failedRoundIdx, NORMAL_LOSS_LINES.size() - 1);
        out << "\nVERDICT: TERMINATED! \"" << NORMAL_LOSS_LINES[safeIdx] << "\"\n";
    }
}

void trial_mode::playTrialSlice(const std::vector<base_question*>& pool, const size_t startIdx,
            const size_t count, int& lives, std::istream& in, std::ostream& out) {
    auto first = pool.begin() + static_cast<std::ptrdiff_t>(startIdx);
    auto last = first + static_cast<std::ptrdiff_t>(count);
    std::vector<base_question*> slice(first, last);
    chaos_round round(std::move(slice), rng);
    round.playRound(in, out, activeStreak, 1, &lives);
    recordRoundStats(round);
}

void trial_mode::bossResult(std::ostream& out, int bossLives) {
    out << (bossLives > 0 ? "\nVERDICT: Survived! You did not fall victim to the Great"
                            " Knowledge Purge and are allowed to rejoin society!\n"
                          : "\nVERDICT: Guilty! You failed to survive the trials and are the "
                            "newest victim of the Great Knowledge Purge.\n");
}

void trial_mode::playBossQuestion(std::istream& in, std::ostream& out) {
    out << "\n============================================\n";
    out << (hardcore
        ? "  \"Still 1 final question to test worthiness of surviving the knowledge purge.\"\n"
        : "  \"I know we've started developing a bond, but legally, you must answer "
          "this right to secure your favorable verdict.\"\n");
    out << "============================================\n";
    int bossLives = 1;
    std::vector<base_question*> bossQ = bossBank.getRandomQuestions(1, rng);
    chaos_round bossRound(std::move(bossQ), rng);
    bossRound.playRound(in, out, activeStreak, BOSS_MULTIPLIER, &bossLives);
    recordRoundStats(bossRound);
    bossResult(out, bossLives);
}

void trial_mode::roundLoop(int& lives, size_t& roundIdx, std::istream& in, std::ostream& out) {
    std::vector<base_question*> pool = bank.getRandomQuestions(TOTAL_TRIAL_QUESTIONS, rng);
    size_t offset = 0;
    for (; roundIdx < TRIAL_ROUND_SIZES.size() && lives > 0 && offset < pool.size(); ++roundIdx) {
        displayRoundTransition(roundIdx, lives, hardcore, out);
        size_t count = std::min(TRIAL_ROUND_SIZES[roundIdx], pool.size() - offset);
        playTrialSlice(pool, offset, count, lives, in, out);
        offset += count;
    }
}

void trial_mode::executeGame(std::istream& in, std::ostream& out) {
    displayIntroStory(hardcore, out);
    int lives = 1;
    size_t roundIdx = 0;
    roundLoop(lives, roundIdx, in, out);
    if (lives > 0) {
        playBossQuestion(in, out);
    } else {
        displayLossVerdict(roundIdx > 0 ? roundIdx - 1 : 0, hardcore, out);
    }
}
