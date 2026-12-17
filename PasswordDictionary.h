#pragma once

#include <cstddef>
#include <string>
#include <unordered_set>

class PasswordDictionary
{
public:
    explicit PasswordDictionary(
        const std::string& iFilePath);

    bool Contains(
        const std::string& iPassword) const;

    std::size_t GetSize() const;

    bool IsEmpty() const;

private:
    void LoadFile(
        const std::string& iFilePath);

    static std::string Normalize(
        const std::string& iPassword);

    std::unordered_set<std::string> _passwords;
};