#pragma once

#include <cstddef>

enum class PasswordStrength
{
    VeryWeak,
    Weak,
    Medium,
    Strong,
    VeryStrong
};

struct PasswordAnalysis
{
    std::size_t length = 0;

    std::size_t lowercaseCount = 0;
    std::size_t uppercaseCount = 0;
    std::size_t digitsCount = 0;
    std::size_t specialCount = 0;
    std::size_t otherCount = 0;

    std::size_t uniqueCount = 0;
    std::size_t alphabetSize = 0;

    double diversity = 0.0;  // D = U / L
    double entropy = 0.0;    // H = L log2 N; N - мощность алфавита
    //недостатки пароля
    bool hasRepetitions = false; //повторы
    bool hasSequences = false;   //последовательности
    bool hasDate = false;        //шаблоны дат и годов
    bool foundInDictionary = false; //наличие в словаре распространённых паролей

    int score = 0;//итоговая оценка

    PasswordStrength strength = PasswordStrength::VeryWeak; 
};