/**
- Grant Aubry
- Trivia Final
- 11/11/26
 */

#include "test_questions.h"
#include "../questions/base_question.h"
#include "../questions/multiple_choice.h"
#include "../questions/true_false.h"
#include "../questions/question_bank.h"
#include <iostream>
#include <cassert>
#include <vector>
#include <cstdio>
#include <fstream>
#include <random>
#include <string>

namespace {

size_t findCorrectIndex(const base_question& question) {
    const auto& opts = question.getOptions();
    for (size_t i = 0; i < opts.size(); ++i) {
        if (opts[i] == question.getAnswer()) {
            return i;
        }
    }
    return opts.size();
}

void writeTempFile(const std::string& filename, const std::string& content) {
    std::ofstream out(filename);
    assert(out.is_open());
    out << content;
}

void testTrueFalseBasics() {
    true_false tf("Science", "Water boils at 100C at sea level.", "True");

    assert(tf.getCategory() == "Science");
    assert(tf.getQuestion() == "Water boils at 100C at sea level.");
    assert(tf.getAnswer() == "True");
    assert(tf.getType() == "TF");
    assert(tf.getOptionCount() == 2);
    assert(tf.getOptions()[0] == "True");
    assert(tf.getOptions()[1] == "False");
    assert(tf.isCorrect(0));
    assert(!tf.isCorrect(1));
    assert(!tf.isCorrect(2));
}

void testMultipleChoiceShuffleAndAnswer() {
    std::mt19937 rng(42);
    std::vector<std::string> rawOpts = {"Bears", "Packers", "Lions", "Vikings"};
    multiple_choice mc("Sports", "Which team is based in Chicago?", rawOpts, "Bears", rng);

    assert(mc.getCategory() == "Sports");
    assert(mc.getType() == "MC");
    assert(mc.getOptionCount() == 4);

    size_t correctIdx = findCorrectIndex(mc);
    assert(correctIdx < mc.getOptionCount());
    assert(mc.isCorrect(correctIdx));

    size_t wrongIdx = (correctIdx + 1) % mc.getOptionCount();
    assert(!mc.isCorrect(wrongIdx));
    assert(!mc.isCorrect(99));
}

void testQuestionBankMissingFile() {
    std::mt19937 rng(42);
    question_bank bank;

    assert(!bank.loadFromFile("non_existent_questions_file.txt", rng));
    assert(bank.getTotalQuestionCount() == 0);
    assert(bank.getCategories().empty());
}

void testQuestionBankParsingAndFiltering() {
    const std::string tempFile = "temp_test_questions.txt";
    const std::string sampleData =
        "# Comment line should be ignored\n"
        "\n"
        "  History | MC | Who was the 1st US President? | George Washington | John Adams | Thomas Jefferson | James Madison \n"
        "History | TF | The Declaration of Independence was signed in 1776. | True\n"
        "Science | TF | The Earth is flat. | False\n"
        "Invalid | MC | Too few tokens | OnlyOneOption\n"
        "Unknown | XX | Invalid question type | Ans1 | Ans2\n";

    writeTempFile(tempFile, sampleData);

    std::mt19937 rng(123);
    question_bank bank;
    assert(bank.loadFromFile(tempFile, rng));

    assert(bank.getTotalQuestionCount() == 3);
    assert(bank.getCategoryQuestionCount("History") == 2);
    assert(bank.getCategoryQuestionCount("Science") == 1);
    assert(bank.getCategoryQuestionCount("NonExistent") == 0);

    std::remove(tempFile.c_str());
}

void testQuestionBankRetrieval() {
    const std::string tempFile = "temp_test_retrieval.txt";
    const std::string sampleData =
        "Sports | TF | Q1 | True\n"
        "Sports | TF | Q2 | False\n"
        "Sports | TF | Q3 | True\n"
        "Music  | TF | Q4 | True\n";

    writeTempFile(tempFile, sampleData);

    std::mt19937 rng(99);
    question_bank bank;
    assert(bank.loadFromFile(tempFile, rng));

    auto sportsQs = bank.getQuestionsByCategory("Sports", 10, rng);
    assert(sportsQs.size() == 3);

    auto twoSportsQs = bank.getQuestionsByCategory("Sports", 2, rng);
    assert(twoSportsQs.size() == 2);

    assert(bank.getQuestionsByCategory("Art", 5, rng).empty());

    auto randomQs = bank.getRandomQuestions(2, rng);
    assert(randomQs.size() == 2);

    std::remove(tempFile.c_str());
}

} // namespace

void runQuestionTests() {
    testTrueFalseBasics();
    testMultipleChoiceShuffleAndAnswer();
    testQuestionBankMissingFile();
    testQuestionBankParsingAndFiltering();
    testQuestionBankRetrieval();
    std::cout << "[PASS] Question & QuestionBank tests\n";
}
