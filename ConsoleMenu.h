#pragma once

#include "PasswordSettings.h"
#include "PasswordGenerator.h"
#include "PasswordEvaluator.h"
#include "RecommendationGenerator.h"

#include <string>

class ConsoleMenu
{
public:
    ConsoleMenu() = default;

    void Run();

private:
    void ShowMainMenu() const; 
    void ShowSettingsMenu() const;

    void GeneratePassword() const;
    void GenerateMultiplePasswords() const;
    void EvaluatePassword() const;
    void ComparePasswords() const;
    void ChangeSettings();
    void ResetSettings();
    void ShowHelp() const;

    void PrintSettings() const;

    void PrintAnalysis(
        const PasswordAnalysis& iAnalysis) const;

    void PrintRecommendations(
        const PasswordAnalysis& iAnalysis) const;

    static std::string GetStrengthName(
        PasswordStrength iStrength);

    static std::string GetStateName(
        bool iValue);

    static int ReadInteger(
        const std::string& iMessage);

    static std::string ReadString(
        const std::string& iMessage);

    static void PrintSeparator();

    PasswordSettings _settings;
    PasswordGenerator _generator;
    PasswordEvaluator _evaluator;
    RecommendationGenerator _recommendationGenerator;
};