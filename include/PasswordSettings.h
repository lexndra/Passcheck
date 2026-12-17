#pragma once

#include <string>

class PasswordSettings
{
public:
    PasswordSettings() = default; // конструктор, который создаёт объект со стандартными настройками
    //геттер
    int GetLength() const;
    bool IsLowercaseEnabled() const;
    bool IsUppercaseEnabled() const;
    bool IsDigitsEnabled() const;
    bool IsSymbolsEnabled() const;
    bool IsExcludeSimilarEnabled() const;

    const std::string& GetExcludedCharacters() const;
    //сеттеры
    void SetLength(int iLength);
    void SetUseLowercase(bool iValue);
    void SetUseUppercase(bool iValue);
    void SetUseDigits(bool iValue);
    void SetUseSymbols(bool iValue);
    void SetExcludeSimilar(bool iValue);

    void SetExcludedCharacters(
        const std::string& iCharacters);

private:
    static constexpr int _minLength = 8;
    static constexpr int _maxLength = 128;
    static constexpr int _defaultLength = 16;

    int _length = _defaultLength;

    bool _useLowercase = true;
    bool _useUppercase = true;
    bool _useDigits = true;
    bool _useSymbols = true;

    bool _excludeSimilar = false;

    std::string _excludedCharacters;
};