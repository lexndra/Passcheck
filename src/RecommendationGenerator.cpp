#include "RecommendationGenerator.h"

std::vector<std::string> RecommendationGenerator::Generate(
    const PasswordAnalysis& iAnalysis) const
{
    std::vector<std::string> recommendations;

    if (iAnalysis.length == 0) {
        recommendations.push_back(
            "Введите непустой пароль.");
        return recommendations;
    }

    AddLengthRecommendations(iAnalysis, recommendations);
    AddCompositionRecommendations(iAnalysis, recommendations);
    AddDiversityRecommendations(iAnalysis, recommendations);
    AddPatternRecommendations(iAnalysis, recommendations);
    AddEntropyRecommendations(iAnalysis, recommendations);

    if (recommendations.empty()) {
        recommendations.push_back(
            "По используемым критериям недостатки не обнаружены.");
    }

    return recommendations;
}

void RecommendationGenerator::AddLengthRecommendations(
    const PasswordAnalysis& iAnalysis,
    std::vector<std::string>& ioRecommendations)
{
    if (iAnalysis.length < _recommendedLength) {
        ioRecommendations.push_back(
            "Увеличьте длину пароля до 16 символов или более.");
    }
}

void RecommendationGenerator::AddCompositionRecommendations(
    const PasswordAnalysis& iAnalysis,
    std::vector<std::string>& ioRecommendations)
{
    if (iAnalysis.entropy >= _targetEntropy) {
        return;
    }

    if (iAnalysis.lowercaseCount == 0) {
        ioRecommendations.push_back(
            "Рассмотрите использование строчных букв.");
    }

    if (iAnalysis.uppercaseCount == 0) {
        ioRecommendations.push_back(
            "Рассмотрите использование заглавных букв.");
    }

    if (iAnalysis.digitsCount == 0) {
        ioRecommendations.push_back(
            "Рассмотрите использование цифр.");
    }

    if (iAnalysis.specialCount == 0) {
        ioRecommendations.push_back(
            "Рассмотрите использование специальных символов.");
    }
}

void RecommendationGenerator::AddDiversityRecommendations(
    const PasswordAnalysis& iAnalysis,
    std::vector<std::string>& ioRecommendations)
{
    if (iAnalysis.diversity < _minDiversity &&
        iAnalysis.uniqueCount <= _lowUniqueCount) {
        ioRecommendations.push_back(
            "Увеличьте количество различных символов в пароле.");
    }
}

void RecommendationGenerator::AddPatternRecommendations(
    const PasswordAnalysis& iAnalysis,
    std::vector<std::string>& ioRecommendations)
{
    if (iAnalysis.hasRepetitions) {
        ioRecommendations.push_back(
            "Избегайте повторяющихся символов.");
    }

    if (iAnalysis.hasSequences) {
        ioRecommendations.push_back(
            "Избегайте буквенных и числовых последовательностей.");
    }

    if (iAnalysis.hasDate) {
        ioRecommendations.push_back(
            "Избегайте использования дат и годов.");
    }

    if (iAnalysis.foundInDictionary) {
        ioRecommendations.push_back(
            "Пароль найден в словаре распространённых паролей. "
            "Замените его новым случайным паролем.");
    }
}

void RecommendationGenerator::AddEntropyRecommendations(
    const PasswordAnalysis& iAnalysis,
    std::vector<std::string>& ioRecommendations)
{
    if (iAnalysis.entropy < _targetEntropy) {
        ioRecommendations.push_back(
            "Можете повысить расчётную энтропию пароля за счёт "
            "увеличения длины и расширения алфавита.");
    }
}