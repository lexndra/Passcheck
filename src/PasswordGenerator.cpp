#include "PasswordGenerator.h"

#include <stdexcept>
#include <utility>

#include <windows.h>
#include <bcrypt.h>

std::string PasswordGenerator::Generate(
    const PasswordSettings& iSettings) const
{
    const std::vector<std::string> groups = BuildGroups(iSettings);
    const std::string alphabet = BuildAlphabet(groups);
    const std::size_t length =
        static_cast<std::size_t>(iSettings.GetLength());

    if (length < groups.size()) {
        throw std::invalid_argument(
            "Длина пароля меньше количества групп");
    }

    std::string password;
    password.reserve(length);

    for (const std::string& group : groups) {
        password += group[GenerateRandomIndex(group.size())];
    }

    while (password.size() < length) {
        password += alphabet[GenerateRandomIndex(alphabet.size())];
    }

    ShufflePassword(password);

    return password;
}

std::vector<std::string> PasswordGenerator::GenerateMultiple(
    const PasswordSettings& iSettings,
    const int iCount) const
{
    if (iCount <= 0 || iCount > _maxPasswordCount) {
        throw std::invalid_argument(
            "Количество паролей должно быть от 1 до 100");
    }

    std::vector<std::string> passwords;
    passwords.reserve(iCount);

    for (int i = 0; i < iCount; ++i) {
        passwords.push_back(Generate(iSettings));
    }

    return passwords;
}

std::vector<std::string> PasswordGenerator::BuildGroups(
    const PasswordSettings& iSettings)
{
    const std::string lowercase = "abcdefghijklmnopqrstuvwxyz";
    const std::string uppercase = "ABCDEFGHIJKLMNOPQRSTUVWXYZ";
    const std::string digits = "0123456789";
    const std::string symbols = "!@#$%&*?";

    std::vector<std::string> groups;

    if (iSettings.IsLowercaseEnabled()) {
        groups.push_back(lowercase);
    }

    if (iSettings.IsUppercaseEnabled()) {
        groups.push_back(uppercase);
    }

    if (iSettings.IsDigitsEnabled()) {
        groups.push_back(digits);
    }

    if (iSettings.IsSymbolsEnabled()) {
        groups.push_back(symbols);
    }

    if (groups.empty()) {
        throw std::invalid_argument(
            "Не выбраны группы символов");
    }

    for (std::string& group : groups) {
        group = FilterCharacters(group, iSettings);

        if (group.empty()) {
            throw std::invalid_argument(
                "Выбранная группа символов после фильтрации становится пустой");
        }
    }

    return groups;
}

std::string PasswordGenerator::BuildAlphabet(
    const std::vector<std::string>& iGroups)
{
    std::string alphabet;

    for (const std::string& group : iGroups) {
        alphabet += group;
    }

    return alphabet;
}

std::string PasswordGenerator::FilterCharacters(
    const std::string& iCharacters,
    const PasswordSettings& iSettings)
{
    std::string excludedCharacters =
        iSettings.GetExcludedCharacters();

    const std::string similarCharacters = "0O1lI";

    if (iSettings.IsExcludeSimilarEnabled()) {
        excludedCharacters += similarCharacters;
    }

    std::string filteredCharacters;

    for (const char character : iCharacters) {
        if (excludedCharacters.find(character) == std::string::npos) {
            filteredCharacters += character;
        }
    }

    return filteredCharacters;
}

std::size_t PasswordGenerator::GenerateRandomIndex(
    const std::size_t iUpperBound)
{
    constexpr std::size_t randomRange = 256;

    if (iUpperBound == 0 || iUpperBound > randomRange) {
        throw std::invalid_argument("Недопустимый диапазон случайных индексов");
    }

    const std::size_t limit =
        randomRange - randomRange % iUpperBound;

    unsigned char randomByte = 0;

    do {
        const NTSTATUS status = BCryptGenRandom(
            nullptr,
            &randomByte,
            sizeof(randomByte),
            BCRYPT_USE_SYSTEM_PREFERRED_RNG);

        if (status != 0) {
            throw std::runtime_error(
                "Не удалось сгенерировать случайное число");
        }

    } while (randomByte >= limit);

    return randomByte % iUpperBound;
}

void PasswordGenerator::ShufflePassword(
    std::string& ioPassword)
{
    for (std::size_t i = ioPassword.size(); i > 1; --i) {
        const std::size_t randomIndex = GenerateRandomIndex(i);

        std::swap(ioPassword[i - 1], ioPassword[randomIndex]);
    }
}