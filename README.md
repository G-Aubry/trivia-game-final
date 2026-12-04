# Terminal Trivia

A C++17 command-line trivia game featuring several game modes, including category-based rounds, random rounds, a life-based mode, and a story mode. Each mode comes with difficulty options and tracks round-based and overall performance.

## Features

* **Multiple Game Modes & Variants:** Includes Classic, Chaos, Break the Bank, and Trial by Trivia, each with unique rule sets, scoring mechanics, and selectable variants.
* **Dynamic Question & Option Handling:** Supports Multiple Choice (`MC`) and True/False (`TF`) formats with randomized option ordering powered by Mersenne Twister (`std::mt19937`). Automatically combines the `Correct Answer` with the listed distractors and scales letter-based selection (`A`/`B` for True/False, `A`/`B`/`C`/`D`+ for Multiple Choice).
* **Built-in Input Validation:** All menus and question prompts validate user input to gracefully handle invalid selections or out-of-range entries.
* **Streak & Score Tracking:** Tracks active streaks, overall best streaks, accuracy, and mode-specific scoring mechanics.
* **Modular Object-Oriented Design:** Built using C++ inheritance and polymorphism across questions (`base_question`), rounds (`base_round`), and game modes (`base_game_mode`).
* **Custom Question Banks:** Easily load and expand trivia content using pipe-delimited (`|`) text files, configured via default paths in the `terminal_trivia` constructor.

## Game Modes

### 1. Classic Mode
Automatically selects a random set of categories from the question bank, dedicating each round to a distinct category. Scoring is based on answering questions correctly, amplified by a consecutive streak bonus.
* **Casual:** 3 rounds of 5 questions (15 questions total)
* **Standard:** 5 rounds of 10 questions (50 questions total)

### 2. Chaos Mode
Draws random questions across all available categories using **Chaos Rounds**, which feature randomized point values per question and point deductions for incorrect answers.
* **Calm:** 3 rounds of 5 questions (15 questions total)
* **True Chaos:** 5 rounds of 10 questions (50 questions total)

### 3. Break the Bank
A high-stakes survival mode powered by **Chaos Rounds**, where you must reach a target number of correct questions while managing randomized scoring and lives.
* **Trivial Thievery:** 10 Questions | 1 Life
* **Steady Stealing:** 25 Questions | 3 Lives
* **Lackluster Larceny:** 50 Questions | 3 Lives
* **Arduous Attainment:** 100 Questions | 5 Lives

### 4. Trial by Trivia
Progress through escalating **Chaos Rounds** culminating in a final boss question drawn from `boss_questions.txt`.
* **Tranquil:** Earn +1 additional life for every round survived after Round 2. However, the final boss question is an all-or-nothing sudden death—win or lose regardless of remaining lives.
* **Troubling Trivia:** Hardcore survival with no extra lives gained between rounds, culminating in the final boss encounter.

## Gameplay & Controls

* **Menu Navigation:** Enter the corresponding number for your desired mode or variant. All menu prompts enforce range and type validation.
* **Answering Questions:** Options are presented with letter labels (`A`, `B`, `C`, `D`, etc.) that dynamically adjust to the total number of selectable options for that question. Enter the letter corresponding to your chosen answer (case-insensitive).

## Project Structure & Architecture

```text
trivia-game-final/
├── game_modes/               # Game mode classes (classic, chaos, break_the_bank, trial)
├── question_contents/        # Default question bank data files
│   ├── boss_questions.txt    # Dedicated question pool for Trial boss encounters
│   └── questions.txt         # Main question pool across all categories
├── questions/                # Question hierarchy (base_question, multiple_choice, true_false, question_bank)
├── rounds/                   # Round execution classes (base_round, classic_round, chaos_round)
├── tests/                    # Custom unit test suite (test_runner, test_questions, test_rounds)
├── CMakeLists.txt            # CMake build configuration (C++17)
├── TerminalTrivia.png        # Class UML diagram
├── LICENSE                   # Apache License 2.0
├── main.cpp                  # Application entry point
├── terminal_trivia.cpp       # Main game controller implementation
└── terminal_trivia.h         # Main game controller header
```

For a full overview of class relationships and inheritance hierarchies, refer to the UML diagram in [`TerminalTrivia.png`](TerminalTrivia.png).

## Question File Format

Question banks (`question_contents/questions.txt` and `question_contents/boss_questions.txt`, loaded via default relative paths `../question_contents/...` in the `terminal_trivia` constructor) use a pipe-delimited (`|`) format with one question per line:

```text
Category | Type | Question | Correct Answer | Option 1 | Option 2 | Option 3 | ...
```

### Field Definitions
* **Category:** The subject or topic of the question (e.g., `Science`, `History`, `Pop Culture`).
* **Type:**
    * `MC` — Multiple Choice (automatically pools the `Correct Answer` together with all listed options and shuffles them; typically 4 total options, though the engine scales dynamically if more or fewer options are listed).
    * `TF` — True/False (automatically pairs the `Correct Answer` with the first distractor option; extra placeholder options in the file are ignored).
* **Question:** The prompt text displayed to the player.
* **Correct Answer:** The winning answer string. It is automatically included as one of the selectable choices and **does not** need to be repeated in the `Option` columns.
* **Options:** The incorrect choices (distractors). Together with `Correct Answer`, all selectable options are randomized when displayed.

### Example File Content

```text
Science | MC | What is the chemical symbol for gold? | Au | Ag | Fe | Pb
History | TF | The Great Wall of China is visible from the Moon with the naked eye. | False 
Geography | MC | Which river is the longest in the world? | Nile | Amazon | Yangtze | Mississippi
```

## Getting Started

### Prerequisites
* **CMake** (version 3.16 or higher)
* A **C++ compiler** supporting C++17 (e.g., `g++`, `clang++`, MSVC)

### Building and Running

1. **Clone the repository:**
   ```bash
   git clone [https://github.com/G-Aubry/trivia-game-final.git](https://github.com/G-Aubry/trivia-game-final.git)
   cd trivia-game-final
   ```

2. **Configure and build with CMake:**
   ```bash
   cmake -B build
   cmake --build build
   ```

3. **Run the game:**
   Because the default question bank paths resolve relative to a build subdirectory (`../question_contents/`), run the `trivia` executable from inside the `build/` folder:
   ```bash
   cd build
   ./trivia
   ```

### Running Tests

Building the project also compiles the `trivia_tests` executable. From inside the `build/` directory, run:
```bash
./trivia_tests
```

## Future Work
- Break the Bank: Vexatious Vault (500 Q's with 10 Lives)
- Leaderboard tracking
- Option in menu to select a new file for questions
- Option to play a single round with a selectable category

## License

This project is licensed under the Apache License 2.0 - see the [LICENSE](LICENSE) file for details.