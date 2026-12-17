#include "PasswordRules.h"

#include <algorithm>
#include <cctype>
#include <regex>
#include <unordered_set>

void LengthRule::Check(
    const std::string& iPassword,
    PasswordAnalysis& ioAnalysis) const
{
    ioAnalysis.length = iPassword.size();
}

void CompositionRule::Check(
    const std::string& iPassword,
    PasswordAnalysis& ioAnalysis) const
{
    ioAnalysis.lowercaseCount = 0;
    ioAnalysis.uppercaseCount = 0;
    ioAnalysis.digitsCount = 0;
    ioAnalysis.specialCount = 0;
    ioAnalysis.otherCount = 0;

    for (const char character : iPassword) {
        if (character >= 'a' && character <= 'z') {
            ++ioAnalysis.lowercaseCount;
        } else if (character >= 'A' && character <= 'Z') {
            ++ioAnalysis.uppercaseCount;
        } else if (character >= '0' && character <= '9') {
            ++ioAnalysis.digitsCount;
        } else if (character > ' ' && character <= '~') {
            ++ioAnalysis.specialCount;
        } else {
            ++ioAnalysis.otherCount;
        }
    }
}

void DiversityRule::Check(
    const std::string& iPassword,
    PasswordAnalysis& ioAnalysis) const
{
    const std::unordered_set<char> uniqueCharacters(
        iPassword.begin(), iPassword.end());

    ioAnalysis.uniqueCount = uniqueCharacters.size();
    ioAnalysis.diversity = 0.0;

    if (!iPassword.empty()) {
        ioAnalysis.diversity =
            static_cast<double>(ioAnalysis.uniqueCount) /
            iPassword.size();
    }
}

void RepetitionRule::Check(
    const std::string& iPassword,
    PasswordAnalysis& ioAnalysis) const
{
    ioAnalysis.hasRepetitions = false;

    std::size_t repetitionCount = 1;

    for (std::size_t i = 1; i < iPassword.size(); ++i) {
        if (iPassword[i] == iPassword[i - 1]) {
            ++repetitionCount;
        } else {
            repetitionCount = 1;
        }

        if (repetitionCount >= _minRepetitionLength) {
            ioAnalysis.hasRepetitions = true;
            return;
        }
    }
}

void SequenceRule::Check(
    const std::string& iPassword,
    PasswordAnalysis& ioAnalysis) const
{
    const std::string letters = "abcdefghijklmnopqrstuvwxyz";
    const std::string digits = "0123456789";

    std::string normalizedPassword = iPassword;

    std::transform(
        normalizedPassword.begin(),
        normalizedPassword.end(),
        normalizedPassword.begin(),
        [](const unsigned char iCharacter) {
            return static_cast<char>(std::tolower(iCharacter));
        });

    ioAnalysis.hasSequences =
        HasSequence(normalizedPassword, letters) ||
        HasSequence(normalizedPassword, digits);
}

bool SequenceRule::HasSequence(
    const std::string& iPassword,
    const std::string& iAlphabet)
{
    if (iPassword.size() < _minSequenceLength) {
        return false;
    }

    const std::string reversedAlphabet(
        iAlphabet.rbegin(), iAlphabet.rend());

    for (std::size_t i = 0;
         i <= iPassword.size() - _minSequenceLength;
         ++i) {
        const std::string sequence =
            iPassword.substr(i, _minSequenceLength);

        if (iAlphabet.find(sequence) != std::string::npos ||
            reversedAlphabet.find(sequence) != std::string::npos) {
            return true;
        }
    }

    return false;
}

void DateRule::Check(
    const std::string& iPassword,
    PasswordAnalysis& ioAnalysis) const
{
    ioAnalysis.hasDate =
        ContainsYear(iPassword) || ContainsDate(iPassword);
}

bool DateRule::ContainsYear(
    const std::string& iPassword)
{
    static const std::regex yearPattern(
        R"((^|[^0-9])([0-9]{4})(?![0-9]))");

    const std::sregex_iterator end;

    for (std::sregex_iterator it(
             iPassword.begin(),
             iPassword.end(),
             yearPattern);
         it != end;
         ++it) {
        const int year = std::stoi((*it)[2].str());

        if (year >= _minYear && year <= _maxYear) {
            return true;
        }
    }

    return false;
}

bool DateRule::ContainsDate(
    const std::string& iPassword)
{
    // DDMMYYYY, DD.MM.YYYY, DD-MM-YYYY, DD/MM/YYYY.
    static const std::regex dayFirstPattern(
        R"((^|[^0-9])([0-9]{2})([./-]?)([0-9]{2})\3([0-9]{4})(?![0-9]))");

    // YYYYMMDD, YYYY.MM.DD, YYYY-MM-DD, YYYY/MM/DD.
    static const std::regex yearFirstPattern(
        R"((^|[^0-9])([0-9]{4})([./-]?)([0-9]{2})\3([0-9]{2})(?![0-9]))");

    const std::sregex_iterator end;

    for (std::sregex_iterator it(
             iPassword.begin(),
             iPassword.end(),
             dayFirstPattern);
         it != end;
         ++it) {
        const int day = std::stoi((*it)[2].str());
        const int month = std::stoi((*it)[4].str());
        const int year = std::stoi((*it)[5].str());

        if (IsValidDate(day, month, year)) {
            return true;
        }
    }

    for (std::sregex_iterator it(
             iPassword.begin(),
             iPassword.end(),
             yearFirstPattern);
         it != end;
         ++it) {
        const int year = std::stoi((*it)[2].str());
        const int month = std::stoi((*it)[4].str());
        const int day = std::stoi((*it)[5].str());

        if (IsValidDate(day, month, year)) {
            return true;
        }
    }

    return false;
}

bool DateRule::IsValidDate(
    const int iDay,
    const int iMonth,
    const int iYear)
{
    constexpr int monthsPerYear = 12;

    if (iYear < _minYear || iYear > _maxYear ||
        iMonth < 1 || iMonth > monthsPerYear ||
        iDay < 1) {
        return false;
    }

    const int daysInMonth[monthsPerYear] = {
        31, 28, 31, 30, 31, 30,
        31, 31, 30, 31, 30, 31
    };

    constexpr int february = 2;
    constexpr int leapYearDivisor = 4;
    constexpr int centuryDivisor = 100;
    constexpr int leapCenturyDivisor = 400;

    const bool isLeapYear =
        iYear % leapCenturyDivisor == 0 ||
        (iYear % leapYearDivisor == 0 &&
         iYear % centuryDivisor != 0);

    int maxDay = daysInMonth[iMonth - 1];

    if (iMonth == february && isLeapYear) {
        ++maxDay;
    }

    return iDay <= maxDay;
}

DictionaryRule::DictionaryRule(
    const std::string& iDictionaryPath)
    : _dictionary(iDictionaryPath)
{
}

void DictionaryRule::Check(
    const std::string& iPassword,
    PasswordAnalysis& ioAnalysis) const
{
    ioAnalysis.foundInDictionary =
        _dictionary.Contains(iPassword);
}