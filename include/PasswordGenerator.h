#pragma once

#include "PasswordSettings.h"

#include <cstddef>
#include <string>
#include <vector>

class PasswordGenerator
{
public:
    PasswordGenerator() = default;

    std::string Generate(
        const PasswordSettings& iSettings) const;

    std::vector<std::string> GenerateMultiple(
        const PasswordSettings& iSettings,
        int iCount) const;

private:
    static std::vector<std::string> BuildGroups(const PasswordSettings& iSettings);

    static std::string BuildAlphabet(
        const std::vector<std::string>& iGroups);

    static std::string FilterCharacters(
        const std::string& iCharacters,
        const PasswordSettings& iSettings);

    static std::size_t GenerateRandomIndex(
        std::size_t iUpperBound);

    static void ShufflePassword(
        std::string& ioPassword);

    static constexpr int _maxPasswordCount= 100;
};