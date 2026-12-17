#include "PasswordEvaluator.h"
#include "PasswordRules.h"

#include <algorithm>
#include <cmath>
#include <stdexcept>

PasswordEvaluator::PasswordEvaluator(
    const std::string& iDictionaryPath)
{
    _rules.push_back(std::make_unique<LengthRule>());
    _rules.push_back(std::make_unique<CompositionRule>());
    _rules.push_back(std::make_unique<DiversityRule>());
    _rules.push_back(std::make_unique<RepetitionRule>());
    _rules.push_back(std::make_unique<SequenceRule>());
    _rules.push_back(std::make_unique<DateRule>());
    _rules.push_back(
        std::make_unique<DictionaryRule>(iDictionaryPath));
}

PasswordEvaluator::~PasswordEvaluator() = default;

PasswordAnalysis PasswordEvaluator::Evaluate(
    const std::string& iPassword) const
{
    ValidatePassword(iPassword);

    PasswordAnalysis analysis;

    if (iPassword.empty()) {
        return analysis;
    }

    for (const auto& pRule : _rules) {
        pRule->Check(iPassword, analysis);
    }

    analysis.alphabetSize = CalculateAlphabetSize(analysis);
    analysis.entropy = CalculateEntropy(analysis);
    analysis.score = CalculateScore(analysis);
    analysis.strength = DetermineStrength(analysis.score);

    return analysis;
}

void PasswordEvaluator::ValidatePassword(
    const std::string& iPassword)
{
    constexpr char minCharacter = ' ';
    constexpr char maxCharacter = '~';

    for (const char character : iPassword) {
        if (character < minCharacter || character > maxCharacter) {
            throw std::invalid_argument(
                "Password must contain printable ASCII characters");
        }
    }
}

std::size_t PasswordEvaluator::CalculateAlphabetSize(
    const PasswordAnalysis& iAnalysis)
{
    constexpr std::size_t lowercaseSize = 26;
    constexpr std::size_t uppercaseSize = 26;
    constexpr std::size_t digitsSize = 10;
    constexpr std::size_t specialSize = 32;
    constexpr std::size_t spaceSize = 1;

    std::size_t alphabetSize = 0;

    if (iAnalysis.lowercaseCount > 0) {
        alphabetSize += lowercaseSize;
    }

    if (iAnalysis.uppercaseCount > 0) {
        alphabetSize += uppercaseSize;
    }

    if (iAnalysis.digitsCount > 0) {
        alphabetSize += digitsSize;
    }

    if (iAnalysis.specialCount > 0) {
        alphabetSize += specialSize;
    }

    if (iAnalysis.otherCount > 0) {
        alphabetSize += spaceSize;
    }

    return alphabetSize;
}

double PasswordEvaluator::CalculateEntropy(
    const PasswordAnalysis& iAnalysis)
{
    if (iAnalysis.length == 0 || iAnalysis.alphabetSize == 0) {
        return 0.0;
    }

    return static_cast<double>(iAnalysis.length) *
        std::log2(static_cast<double>(iAnalysis.alphabetSize));
}

int PasswordEvaluator::CalculateScore(
    const PasswordAnalysis& iAnalysis)
{
    constexpr int minScore = 0;
    constexpr int maxScore = 100;

    constexpr double targetEntropy = 80.0;
    constexpr double entropyWeight = 80.0;
    constexpr double lengthWeight = 20.0;

    constexpr std::size_t targetLength = 16;
    constexpr std::size_t minLength = 8;
    constexpr std::size_t strongLength = 12;

    constexpr std::size_t lowUniqueCount = 4;
    constexpr double minDiversity = 0.5;

    constexpr int diversityPenalty = 15;
    constexpr int repetitionPenalty = 20;
    constexpr int sequencePenalty = 20;
    constexpr int datePenalty = 15;

    constexpr int shortPasswordLimit = 19;
    constexpr int mediumPasswordLimit = 59;

    if (iAnalysis.length == 0 || iAnalysis.foundInDictionary) {
        return minScore;
    }

    const double entropyRatio =
        std::min(iAnalysis.entropy / targetEntropy, 1.0);

    const double lengthRatio = std::min(
        static_cast<double>(iAnalysis.length) / targetLength,
        1.0);

    int score = static_cast<int>(
        entropyRatio * entropyWeight +
        lengthRatio * lengthWeight);

    if (iAnalysis.diversity < minDiversity &&
        iAnalysis.uniqueCount <= lowUniqueCount) {
        score -= diversityPenalty;
    }

    if (iAnalysis.hasRepetitions) {
        score -= repetitionPenalty;
    }

    if (iAnalysis.hasSequences) {
        score -= sequencePenalty;
    }

    if (iAnalysis.hasDate) {
        score -= datePenalty;
    }

    if (iAnalysis.length < minLength) {
        score = std::min(score, shortPasswordLimit);
    } else if (iAnalysis.length < strongLength) {
        score = std::min(score, mediumPasswordLimit);
    }

    return std::clamp(score, minScore, maxScore);
}

PasswordStrength PasswordEvaluator::DetermineStrength(
    const int iScore)
{
    constexpr int weakThreshold = 20;
    constexpr int mediumThreshold = 40;
    constexpr int strongThreshold = 60;
    constexpr int veryStrongThreshold = 80;

    if (iScore < weakThreshold) {
        return PasswordStrength::VeryWeak;
    }

    if (iScore < mediumThreshold) {
        return PasswordStrength::Weak;
    }

    if (iScore < strongThreshold) {
        return PasswordStrength::Medium;
    }

    if (iScore < veryStrongThreshold) {
        return PasswordStrength::Strong;
    }

    return PasswordStrength::VeryStrong;
}