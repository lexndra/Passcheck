#include "PasswordDictionary.h"

#include <algorithm>
#include <cctype>
#include <fstream>
#include <stdexcept>

PasswordDictionary::PasswordDictionary(
    const std::string& iFilePath)
{
    LoadFile(iFilePath);
}

bool PasswordDictionary::Contains(
    const std::string& iPassword) const
{
    const std::string normalizedPassword = Normalize(iPassword);

    return _passwords.find(normalizedPassword) != _passwords.end();
}

std::size_t PasswordDictionary::GetSize() const
{
    return _passwords.size();
}

bool PasswordDictionary::IsEmpty() const
{
    return _passwords.empty();
}

void PasswordDictionary::LoadFile(
    const std::string& iFilePath)
{
    std::ifstream file(iFilePath);

    if (!file.is_open()) {
        throw std::runtime_error(
            "Не удалось открыть словарь паролей: " + iFilePath);
    }

    std::string password;

    while (std::getline(file, password)) {
        if (!password.empty() && password.back() == '\r') {
            password.pop_back();
        }

        if (!password.empty()) {
            _passwords.insert(Normalize(password));
        }
    }

    if (file.bad() || !file.eof()) {
        throw std::runtime_error(
            "Не удалось прочитать словарь паролей: " + iFilePath);
    }

    if (_passwords.empty()) {
        throw std::runtime_error(
            "Словарь паролей пуст");
    }
}

std::string PasswordDictionary::Normalize(
    const std::string& iPassword)
{
    std::string normalizedPassword = iPassword;

    std::transform(
        normalizedPassword.begin(),
        normalizedPassword.end(),
        normalizedPassword.begin(),
        [](const unsigned char iCharacter) {
            return static_cast<char>(std::tolower(iCharacter));
        });

    return normalizedPassword;
}