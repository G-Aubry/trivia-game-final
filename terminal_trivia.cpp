/**
- Grant Aubry
- Trivia Final
- 11/19/26
 */

#include "terminal_trivia.h"

#include <array>

#include "game_modes/break_the_bank_mode.h"
#include "game_modes/chaos_mode.h"
#include "game_modes/classic_mode.h"
#include "game_modes/trial_mode.h"
#include <utility>

constexpr int MAIN_EXIT_CHOICE = 5;
constexpr int SUBMENU_BACK_CHOICE = 3;
constexpr int BANK_BACK_CHOICE = 5;
constexpr int CASUAL_ROUNDS = 3;
constexpr int CASUAL_QUESTIONS = 5;
constexpr size_t NUM_BANK_TIERS = 4;
constexpr int CHOICE_CLASSIC = 1;
constexpr int CHOICE_CHAOS = 2;
constexpr int CHOICE_BANK = 3;
constexpr int CHOICE_TRIAL = 4;


terminal_trivia::terminal_trivia(std::string mainFile, std::string bossFile)
    : rng(std::random_device{}()),
      mainBankPath(std::move(mainFile)),
      bossBankPath(std::move(bossFile)) {}

bool terminal_trivia::loadDatabases() {
    return bank.loadFromFile(mainBankPath, rng) && bossBank.loadFromFile(bossBankPath, rng);
}

int terminal_trivia::promptRangeChoice(const int minVal, const int maxVal,
                                       std::istream& in, std::ostream& out) {
    int choice = maxVal;
    std::string token;
    bool valid = false;
    while (!valid && (out << "Select an option (" << minVal << "-" << maxVal << "): ")
            && (in >> token)) {
        if (token.size() == 1 && token[0] >= ('0' + minVal) && token[0] <= ('0' + maxVal)) {
            choice = token[0] - '0';
            valid = true;
        } else {
            out << "Invalid selection. Enter a number from " << minVal<< " to " <<maxVal << ".\n";
        }
    }
    return choice;
}

void terminal_trivia::displayMainMenu(std::ostream& out) {
    out << "\n============================================\n";
    out << "              TERMINAL TRIVIA              \n";
    out << "============================================\n";
    out << "  1. Classic Mode\n";
    out << "  2. Chaos Mode\n";
    out << "  3. Break the Bank\n";
    out << "  4. Trial by Trivia\n";
    out << "  5. Exit\n";
}

std::unique_ptr<base_game_mode> terminal_trivia::selectClassicVariant(std::istream& in,
    std::ostream& out) {
    out << "\n--- Classic Mode ---\n";
    out << "  1. Standard (5 Rounds x 10 Questions)\n";
    out << "  2. Casual   (3 Rounds x 5 Questions)\n";
    out << "  3. Back to Main Menu\n";
    int sub = promptRangeChoice(1, SUBMENU_BACK_CHOICE, in, out);
    if (sub == 1) {
        return std::make_unique<classic_mode>(bank, rng);
    }
    if (sub == 2) {
        return std::make_unique<classic_mode>(bank, rng, CASUAL_ROUNDS, CASUAL_QUESTIONS, "Casual Classic");
    }
    return nullptr;
}

std::unique_ptr<base_game_mode> terminal_trivia::selectChaosVariant(std::istream& in, std::ostream& out) {
    out << "\n--- Chaos Mode ---\n";
    out << "  1. True Chaos (5 Rounds x 10 Questions)\n";
    out << "  2. Calm       (3 Rounds x 5 Questions)\n";
    out << "  3. Back to Main Menu\n";
    const int sub = promptRangeChoice(1, SUBMENU_BACK_CHOICE, in, out);
    if (sub == 1) {
        return std::make_unique<chaos_mode>(bank, rng);
    }
    if (sub == 2) {
        return std::make_unique<chaos_mode>(bank, rng, CASUAL_ROUNDS, CASUAL_QUESTIONS, "Calm Chaos");
    }
    return nullptr;
}

constexpr std::array<const char*, NUM_BANK_TIERS> BANK_TIER_LABELS = {
    "Trivial Thievery   (10 Questions | 1 Life)",
    "Steady Stealing    (25 Questions | 3 Lives)",
    "Lackluster Larceny (50 Questions | 3 Lives)",
    "Arduous Attainment (100 Questions | 5 Lives)"
};
constexpr std::array<const char*, NUM_BANK_TIERS> BANK_TIER_TITLES = {
    "Break the Bank: Trivial Thievery",
    "Break the Bank: Steady Stealing",
    "Break the Bank: Lackluster Larceny",
    "Break the Bank: Arduous Attainment"
};
constexpr std::array<size_t, NUM_BANK_TIERS> BANK_TIER_QUESTIONS = {10, 25, 50, 100};
constexpr std::array<int, NUM_BANK_TIERS> BANK_TIER_LIVES = {1, 3, 3, 5};

std::unique_ptr<base_game_mode> terminal_trivia::selectBankVariant(std::istream& in, std::ostream& out) {
    out << "\n--- Break the Bank ---\n";
    for (size_t i = 0; i < BANK_TIER_LABELS.size(); ++i) {
        out << "  " << (i + 1) << ". " << BANK_TIER_LABELS[i] << "\n";
    }
    out << "  5. Back to Main Menu\n";
    int sub = promptRangeChoice(1, BANK_BACK_CHOICE, in, out);
    if (sub >= 1 && sub <= NUM_BANK_TIERS) {
        const auto idx = static_cast<size_t>(sub - 1);
        return std::make_unique<break_the_bank_mode>(
            bank, rng, BANK_TIER_QUESTIONS[idx], BANK_TIER_LIVES[idx], BANK_TIER_TITLES[idx]);
    }
    return nullptr;
}

std::unique_ptr<base_game_mode> terminal_trivia::selectTrialVariant(std::istream& in, std::ostream& out) {
    out << "\n--- Trial by Trivia ---\n";
    out << "  1. Tranquil Trial (Lenient Lives)\n";
    out << "  2. Troubling Trial (1 Life)\n";
    out << "  3. Back to Main Menu\n";
    const int sub = promptRangeChoice(1, SUBMENU_BACK_CHOICE, in, out);
    if (sub == 1) {
        return std::make_unique<trial_mode>(bank, bossBank, rng, false, "Trial by Trivia: Tranquil Trial");
    }
    if (sub == 2) {
        return std::make_unique<trial_mode>(bank, bossBank, rng, true, "Trial by Trivia: Troubling Trial");
    }
    return nullptr;
}

std::unique_ptr<base_game_mode> terminal_trivia::createSelectedMode(const int choice,
                                                                    std::istream& in, std::ostream& out) {
    if (choice == CHOICE_CLASSIC) {
        return selectClassicVariant(in, out);
    }
    if (choice == CHOICE_CHAOS) {
        return selectChaosVariant(in, out);
    }
    if (choice == CHOICE_BANK) {
        return selectBankVariant(in, out);
    }
    if (choice == CHOICE_TRIAL) {
        return selectTrialVariant(in, out);
    }
    return nullptr;
}

void terminal_trivia::runGameLoop(std::istream& in, std::ostream& out) {
    int choice = 0;
    while (choice != MAIN_EXIT_CHOICE) {
        displayMainMenu(out);
        choice = promptRangeChoice(1, MAIN_EXIT_CHOICE, in, out);
        if (choice != MAIN_EXIT_CHOICE) {
            auto mode = createSelectedMode(choice, in, out);
            if (mode != nullptr) {
                mode->startGame(in, out);
            }
        }
    }
}

int terminal_trivia::run(std::istream& in, std::ostream& out) {
    if (!loadDatabases()) {
        out << "Error: Could not locate question bank files.\n";
        return 1;
    }
    runGameLoop(in, out);
    out << "\nTerminal Trivia Terminated!\n";
    return 0;
}
