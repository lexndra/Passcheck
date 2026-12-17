#include "PasswordSettings.h"

#include <stdexcept>

int PasswordSettings::GetLength() const
{
    return _length;
}

bool PasswordSettings::IsLowercaseEnabled() const
{
    return _useLowercase;
}

bool PasswordSettings::IsUppercaseEnabled() const
{
    return _useUppercase;
}

bool PasswordSettings::IsDigitsEnabled() const
{
    return _useDigits;
}

bool PasswordSettings::IsSymbolsEnabled() const
{
    return _useSymbols;
}

bool PasswordSettings::IsExcludeSimilarEnabled() const
{
    return _excludeSimilar;
}

const std::string& PasswordSettings::GetExcludedCharacters() const
{
    return _excludedCharacters;
}

void PasswordSettings::SetLength(const int iLength)
{
    if (iLength < _minLength || iLength > _maxLength) {
        throw std::invalid_argument(
            "Длина пароля должна составлять от 8 до 128 символов");
    }

    _length = iLength;
}

void PasswordSettings::SetUseLowercase(const bool iValue)
{
    _useLowercase = iValue;
}

void PasswordSettings::SetUseUppercase(const bool iValue)
{
    _useUppercase = iValue;
}

void PasswordSettings::SetUseDigits(const bool iValue)
{
    _useDigits = iValue;
}

void PasswordSettings::SetUseSymbols(const bool iValue)
{
    _useSymbols = iValue;
}

void PasswordSettings::SetExcludeSimilar(const bool iValue)
{
    _excludeSimilar = iValue;
}

void PasswordSettings::SetExcludedCharacters(
    const std::string& iCharacters)
{
    _excludedCharacters = iCharacters;
}