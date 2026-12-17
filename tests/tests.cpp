#include "PasswordSettings.h"
#include "PasswordGenerator.h"
#include "PasswordEvaluator.h"
#include "PasswordRules.h"
#include "PasswordDictionary.h"
#include "RecommendationGenerator.h"

#include <gtest/gtest.h>

#include <cmath>
#include <stdexcept>
#include <string>

TEST(PasswordSettingsTest, DefaultSettings)
{
    PasswordSettings settings;

    EXPECT_EQ(settings.GetLength(), 16);
    EXPECT_TRUE(settings.IsLowercaseEnabled());
    EXPECT_TRUE(settings.IsUppercaseEnabled());
    EXPECT_TRUE(settings.IsDigitsEnabled());
    EXPECT_TRUE(settings.IsSymbolsEnabled());
    EXPECT_FALSE(settings.IsExcludeSimilarEnabled());
    EXPECT_TRUE(settings.GetExcludedCharacters().empty());
}

TEST(PasswordSettingsTest, ChangeLength)
{
    PasswordSettings settings;

    settings.SetLength(32);

    EXPECT_EQ(settings.GetLength(), 32);
}

TEST(PasswordSettingsTest, BoundaryLength)
{
    PasswordSettings settings;

    EXPECT_NO_THROW(settings.SetLength(8));
    EXPECT_NO_THROW(settings.SetLength(128));
}

TEST(PasswordSettingsTest, InvalidLength)
{
    PasswordSettings settings;

    EXPECT_THROW(settings.SetLength(7), std::invalid_argument);
    EXPECT_THROW(settings.SetLength(129), std::invalid_argument);

    EXPECT_EQ(settings.GetLength(), 16);
}

TEST(PasswordSettingsTest, ChangeCategories)
{
    PasswordSettings settings;

    settings.SetUseLowercase(false);
    settings.SetUseUppercase(false);
    settings.SetUseDigits(false);
    settings.SetUseSymbols(false);

    EXPECT_FALSE(settings.IsLowercaseEnabled());
    EXPECT_FALSE(settings.IsUppercaseEnabled());
    EXPECT_FALSE(settings.IsDigitsEnabled());
    EXPECT_FALSE(settings.IsSymbolsEnabled());
}

TEST(PasswordGeneratorTest, CorrectLength)
{
    PasswordSettings settings;
    PasswordGenerator generator;

    settings.SetLength(24);

    const std::string password = generator.Generate(settings);

    EXPECT_EQ(password.size(), 24);
}

TEST(PasswordGeneratorTest, ContainsAllCategories)
{
    PasswordSettings settings;
    PasswordGenerator generator;

    const std::string password = generator.Generate(settings);

    EXPECT_NE(password.find_first_of(
        "abcdefghijklmnopqrstuvwxyz"), std::string::npos);

    EXPECT_NE(password.find_first_of(
        "ABCDEFGHIJKLMNOPQRSTUVWXYZ"), std::string::npos);

    EXPECT_NE(password.find_first_of(
        "0123456789"), std::string::npos);

    EXPECT_NE(password.find_first_of(
        "!@#$%&*?"), std::string::npos);
}

TEST(PasswordGeneratorTest, OnlyDigits)
{
    PasswordSettings settings;
    PasswordGenerator generator;

    settings.SetUseLowercase(false);
    settings.SetUseUppercase(false);
    settings.SetUseSymbols(false);

    const std::string password = generator.Generate(settings);

    EXPECT_EQ(password.find_first_not_of("0123456789"),
              std::string::npos);
}

TEST(PasswordGeneratorTest, ExcludeSimilarCharacters)
{
    PasswordSettings settings;
    PasswordGenerator generator;

    settings.SetExcludeSimilar(true);

    const std::string password = generator.Generate(settings);

    EXPECT_EQ(password.find_first_of("0O1lI"),
              std::string::npos);
}

TEST(PasswordGeneratorTest, ExcludeCustomCharacters)
{
    PasswordSettings settings;
    PasswordGenerator generator;

    settings.SetExcludedCharacters("abcABC123!@");

    const std::string password = generator.Generate(settings);

    EXPECT_EQ(password.find_first_of("abcABC123!@"),
              std::string::npos);
}

TEST(PasswordGeneratorTest, NoCategories)
{
    PasswordSettings settings;
    PasswordGenerator generator;

    settings.SetUseLowercase(false);
    settings.SetUseUppercase(false);
    settings.SetUseDigits(false);
    settings.SetUseSymbols(false);

    EXPECT_THROW(generator.Generate(settings),
                 std::invalid_argument);
}

TEST(PasswordGeneratorTest, EmptyGroupAfterFiltering)
{
    PasswordSettings settings;
    PasswordGenerator generator;

    settings.SetExcludedCharacters("0123456789");

    EXPECT_THROW(generator.Generate(settings),
                 std::invalid_argument);
}

TEST(PasswordGeneratorTest, GenerateMultiplePasswords)
{
    PasswordSettings settings;
    PasswordGenerator generator;

    const auto passwords =
        generator.GenerateMultiple(settings, 10);

    ASSERT_EQ(passwords.size(), 10);

    for (const std::string& password : passwords) {
        EXPECT_EQ(password.size(), settings.GetLength());
    }
}

TEST(PasswordGeneratorTest, InvalidPasswordCount)
{
    PasswordSettings settings;
    PasswordGenerator generator;

    EXPECT_THROW(generator.GenerateMultiple(settings, 0),
                 std::invalid_argument);

    EXPECT_THROW(generator.GenerateMultiple(settings, -1),
                 std::invalid_argument);

    EXPECT_THROW(generator.GenerateMultiple(settings, 101),
                 std::invalid_argument);
}

TEST(PasswordRulesTest, Length)
{
    LengthRule rule;
    PasswordAnalysis analysis;

    rule.Check("Abc123!!", analysis);

    EXPECT_EQ(analysis.length, 8);
}

TEST(PasswordRulesTest, Composition)
{
    CompositionRule rule;
    PasswordAnalysis analysis;

    rule.Check("Abc123!!", analysis);

    EXPECT_EQ(analysis.lowercaseCount, 2);
    EXPECT_EQ(analysis.uppercaseCount, 1);
    EXPECT_EQ(analysis.digitsCount, 3);
    EXPECT_EQ(analysis.specialCount, 2);
    EXPECT_EQ(analysis.otherCount, 0);
}

TEST(PasswordRulesTest, Diversity)
{
    DiversityRule rule;
    PasswordAnalysis analysis;

    rule.Check("abcdabcd", analysis);

    EXPECT_EQ(analysis.uniqueCount, 4);
    EXPECT_DOUBLE_EQ(analysis.diversity, 0.5);
}

TEST(PasswordRulesTest, EmptyDiversity)
{
    DiversityRule rule;
    PasswordAnalysis analysis;

    rule.Check("", analysis);

    EXPECT_EQ(analysis.uniqueCount, 0);
    EXPECT_DOUBLE_EQ(analysis.diversity, 0.0);
}

TEST(PasswordRulesTest, Repetitions)
{
    RepetitionRule rule;
    PasswordAnalysis analysis;

    rule.Check("Abc111!", analysis);

    EXPECT_TRUE(analysis.hasRepetitions);

    rule.Check("aB7!xQ2#", analysis);

    EXPECT_FALSE(analysis.hasRepetitions);
}

TEST(PasswordRulesTest, Sequences)
{
    SequenceRule rule;
    PasswordAnalysis analysis;

    rule.Check("abcXYZ", analysis);
    EXPECT_TRUE(analysis.hasSequences);

    rule.Check("X123Y", analysis);
    EXPECT_TRUE(analysis.hasSequences);

    rule.Check("X987Y", analysis);
    EXPECT_TRUE(analysis.hasSequences);

    rule.Check("aB7!xQ2#", analysis);
    EXPECT_FALSE(analysis.hasSequences);
}

TEST(PasswordRulesTest, Dates)
{
    DateRule rule;
    PasswordAnalysis analysis;

    rule.Check("12032005", analysis);
    EXPECT_TRUE(analysis.hasDate);

    rule.Check("2024", analysis);
    EXPECT_TRUE(analysis.hasDate);

    rule.Check("29022024", analysis);
    EXPECT_TRUE(analysis.hasDate);

    rule.Check("29022023", analysis);
    EXPECT_FALSE(analysis.hasDate);

    rule.Check("31022005", analysis);
    EXPECT_FALSE(analysis.hasDate);
}

TEST(PasswordDictionaryTest, FindCommonPassword)
{
    PasswordDictionary dictionary("common_passwords.txt");

    EXPECT_TRUE(dictionary.Contains("password123"));
    EXPECT_TRUE(dictionary.Contains("PASSWORD123"));
    EXPECT_FALSE(dictionary.IsEmpty());
    EXPECT_GT(dictionary.GetSize(), 0);
}

TEST(PasswordDictionaryTest, UnknownPassword)
{
    PasswordDictionary dictionary("common_passwords.txt");

    EXPECT_FALSE(dictionary.Contains("Q7!mR2@vL9#tX4$z"));
}

TEST(PasswordDictionaryTest, MissingFile)
{
    EXPECT_THROW(
        PasswordDictionary("nonexistent_test_dictionary.txt"),
        std::runtime_error);
}

TEST(PasswordEvaluatorTest, EmptyPassword)
{
    PasswordEvaluator evaluator;

    const PasswordAnalysis analysis = evaluator.Evaluate("");

    EXPECT_EQ(analysis.length, 0);
    EXPECT_EQ(analysis.score, 0);
    EXPECT_DOUBLE_EQ(analysis.entropy, 0.0);
    EXPECT_EQ(analysis.strength, PasswordStrength::VeryWeak);
}

TEST(PasswordEvaluatorTest, CalculateAlphabetSize)
{
    PasswordEvaluator evaluator;

    const PasswordAnalysis analysis =
        evaluator.Evaluate("Abc123!!");

    EXPECT_EQ(analysis.alphabetSize, 94);
}

TEST(PasswordEvaluatorTest, CalculateEntropy)
{
    PasswordEvaluator evaluator;

    const PasswordAnalysis analysis =
        evaluator.Evaluate("Abc123!!");

    constexpr double tolerance = 0.000001;

    EXPECT_NEAR(analysis.entropy,
                8.0 * std::log2(94.0),
                tolerance);
}

TEST(PasswordEvaluatorTest, VeryWeakPassword)
{
    PasswordEvaluator evaluator;

    const PasswordAnalysis analysis =
        evaluator.Evaluate("aaa");

    EXPECT_LE(analysis.score, 19);
    EXPECT_EQ(analysis.strength, PasswordStrength::VeryWeak);
}

TEST(PasswordEvaluatorTest, DictionaryPassword)
{
    PasswordEvaluator evaluator;

    const PasswordAnalysis analysis =
        evaluator.Evaluate("password123");

    EXPECT_TRUE(analysis.foundInDictionary);
    EXPECT_EQ(analysis.score, 0);
    EXPECT_EQ(analysis.strength, PasswordStrength::VeryWeak);
}

TEST(PasswordEvaluatorTest, VeryStrongPassword)
{
    PasswordEvaluator evaluator;

    const PasswordAnalysis analysis =
        evaluator.Evaluate("Q7!mR2@vL9#tX4$z");

    EXPECT_EQ(analysis.score, 100);
    EXPECT_EQ(analysis.strength, PasswordStrength::VeryStrong);
}

TEST(PasswordEvaluatorTest, CompareStrength)
{
    PasswordEvaluator evaluator;

    const PasswordAnalysis weakAnalysis =
        evaluator.Evaluate("123456");

    const PasswordAnalysis strongAnalysis =
        evaluator.Evaluate("Q7!mR2@vL9#tX4$z");

    EXPECT_GT(strongAnalysis.score, weakAnalysis.score);
}

TEST(PasswordEvaluatorTest, InvalidCharacters)
{
    PasswordEvaluator evaluator;

    EXPECT_THROW(evaluator.Evaluate("abc\n123"),
                 std::invalid_argument);
}

TEST(RecommendationGeneratorTest, EmptyPassword)
{
    RecommendationGenerator generator;
    PasswordAnalysis analysis;

    const auto recommendations = generator.Generate(analysis);

    ASSERT_EQ(recommendations.size(), 1);
    EXPECT_EQ(recommendations.front(),
              "Введите непустой пароль.");
}

TEST(RecommendationGeneratorTest, WeakPassword)
{
    PasswordEvaluator evaluator;
    RecommendationGenerator generator;

    const PasswordAnalysis analysis =
        evaluator.Evaluate("aaa");

    const auto recommendations = generator.Generate(analysis);

    EXPECT_GT(recommendations.size(), 1);
}

TEST(RecommendationGeneratorTest, StrongPassword)
{
    PasswordEvaluator evaluator;
    RecommendationGenerator generator;

    const PasswordAnalysis analysis =
        evaluator.Evaluate("Q7!mR2@vL9#tX4$z");

    const auto recommendations = generator.Generate(analysis);

    ASSERT_EQ(recommendations.size(), 1);

    EXPECT_EQ(recommendations.front(),
              "По используемым критериям недостатки не обнаружены.");
}