#pragma once

#include "PasswordAnalysis.h"

#include <string>
#include <vector>

class RecommendationGenerator
{
public:
    RecommendationGenerator() = default;

    std::vector<std::string> Generate(
        const PasswordAnalysis& iAnalysis) const;

private:
    static void AddLengthRecommendations(
        const PasswordAnalysis& iAnalysis,
        std::vector<std::string>& ioRecommendations);

    static void AddCompositionRecommendations(
        const PasswordAnalysis& iAnalysis,
        std::vector<std::string>& ioRecommendations);

    static void AddDiversityRecommendations(
        const PasswordAnalysis& iAnalysis,
        std::vector<std::string>& ioRecommendations);

    static void AddPatternRecommendations(
        const PasswordAnalysis& iAnalysis,
        std::vector<std::string>& ioRecommendations);

    static void AddEntropyRecommendations(
        const PasswordAnalysis& iAnalysis,
        std::vector<std::string>& ioRecommendations);

    static constexpr std::size_t _recommendedLength = 16;
    static constexpr std::size_t _lowUniqueCount = 4;
    static constexpr double _minDiversity = 0.5;
    static constexpr double _targetEntropy = 80.0;
};