#pragma once

#include "PasswordAnalysis.h"

#include <memory> //умные указатели
#include <string> //хранение пароля
#include <vector> //хранение критериев проверки

class IPasswordRule; //позже в rules

class PasswordEvaluator
{
public:
    explicit PasswordEvaluator(
        const std::string& iDictionaryPath = "common_passwords.txt");

    ~PasswordEvaluator();

    PasswordAnalysis Evaluate(
        const std::string& iPassword) const;

private:
    static void ValidatePassword(
        const std::string& iPassword);

    static std::size_t CalculateAlphabetSize(
        const PasswordAnalysis& iAnalysis);

    static double CalculateEntropy(
        const PasswordAnalysis& iAnalysis);

    static int CalculateScore(
        const PasswordAnalysis& iAnalysis);

    static PasswordStrength DetermineStrength(
        int iScore);

    std::vector<std::unique_ptr<IPasswordRule>> _rules;
};