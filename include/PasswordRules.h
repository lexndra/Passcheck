#pragma once

#include "PasswordAnalysis.h"
#include "PasswordDictionary.h"

#include <cstddef>
#include <string>

class IPasswordRule
{
public:
    virtual ~IPasswordRule() = default;
    //чисто виртуальный метод
    virtual void Check(
        const std::string& iPassword,
        PasswordAnalysis& ioAnalysis) const = 0;
};

class LengthRule : public IPasswordRule
{
public:
    void Check(
        const std::string& iPassword,
        PasswordAnalysis& ioAnalysis) const override;
};

class CompositionRule : public IPasswordRule
{
public:
    void Check(
        const std::string& iPassword,
        PasswordAnalysis& ioAnalysis) const override;
};

class DiversityRule : public IPasswordRule
{
public:
    void Check(
        const std::string& iPassword,
        PasswordAnalysis& ioAnalysis) const override;
};

class RepetitionRule : public IPasswordRule
{
public:
    void Check(
        const std::string& iPassword,
        PasswordAnalysis& ioAnalysis) const override;

private:
    static constexpr std::size_t _minRepetitionLength = 3;
};

class SequenceRule : public IPasswordRule
{
public:
    void Check(
        const std::string& iPassword,
        PasswordAnalysis& ioAnalysis) const override;

private:
    static bool HasSequence(
        const std::string& iPassword,
        const std::string& iAlphabet);

    static constexpr std::size_t _minSequenceLength = 3;
};

class DateRule : public IPasswordRule
{
public:
    void Check(
        const std::string& iPassword,
        PasswordAnalysis& ioAnalysis) const override;

private:
    static bool ContainsYear(
        const std::string& iPassword);

    static bool ContainsDate(
        const std::string& iPassword);

    static bool IsValidDate(
        int iDay,
        int iMonth,
        int iYear);

    static constexpr int _minYear = 1900;
    static constexpr int _maxYear = 2099;
};

class DictionaryRule : public IPasswordRule
{
public:
    explicit DictionaryRule(
        const std::string& iDictionaryPath);

    void Check(
        const std::string& iPassword,
        PasswordAnalysis& ioAnalysis) const override;

private:
    PasswordDictionary _dictionary;
};