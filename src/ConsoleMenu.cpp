#include "ConsoleMenu.h"

#include <exception>
#include <iomanip>
#include <iostream>
#include <sstream>

namespace
{
    class InputClosed : public std::exception
    {
    };
}

void ConsoleMenu::Run()
{
    while (true) {
        ShowMainMenu();

        try {
            const int choice = ReadInteger("Выберите действие: ");

            switch (choice) {
                case 1:
                    GeneratePassword();
                    break;
                case 2:
                    GenerateMultiplePasswords();
                    break;
                case 3:
                    EvaluatePassword();
                    break;
                case 4:
                    ComparePasswords();
                    break;
                case 5:
                    ChangeSettings();
                    break;
                case 6:
                    ShowHelp();
                    break;
                case 0:
                    std::cout << "Работа программы завершена.\n";
                    return;
                default:
                    std::cout << "Неверный пункт меню.\n";
            }
        } catch (const InputClosed&) {
            std::cout << "\nРабота программы завершена.\n";
            return;
        } catch (const std::exception& iException) {
            std::cout << "Ошибка: " << iException.what() << '\n';
        }
    }
}

void ConsoleMenu::ShowMainMenu() const
{
    PrintSeparator();

    std::cout
        << "СИСТЕМА ГЕНЕРАЦИИ И ОЦЕНКИ НАДЁЖНОСТИ ПАРОЛЕЙ\n";

    PrintSeparator();

    std::cout
        << "1. Сгенерировать пароль\n"
        << "2. Сгенерировать несколько паролей\n"
        << "3. Оценить надёжность пароля\n"
        << "4. Сравнить два пароля\n"
        << "5. Настройки генерации\n"
        << "6. Справка\n"
        << "0. Выход\n";

    PrintSeparator();
}

void ConsoleMenu::GeneratePassword() const
{
    const std::string password = _generator.Generate(_settings);

    PrintSeparator();

    std::cout << "Сгенерированный пароль: "
              << password << '\n';

    const PasswordAnalysis analysis = _evaluator.Evaluate(password);

    PrintAnalysis(analysis);
    PrintRecommendations(analysis);
}

void ConsoleMenu::GenerateMultiplePasswords() const
{
    const int count = ReadInteger(
        "Введите количество паролей (от 1 до 100): ");

    const auto passwords =
        _generator.GenerateMultiple(_settings, count);

    PrintSeparator();

    std::cout << "Сгенерированные пароли:\n";

    std::size_t number = 1;

    for (const std::string& password : passwords) {
        const PasswordAnalysis analysis =
            _evaluator.Evaluate(password);

        std::cout << number++ << ". " << password
                  << " | " << analysis.score << "/100"
                  << " | " << GetStrengthName(analysis.strength)
                  << '\n';
    }
}

void ConsoleMenu::EvaluatePassword() const
{
    const std::string password =
        ReadString("Введите пароль для проверки: ");

    const PasswordAnalysis analysis =
        _evaluator.Evaluate(password);

    PrintAnalysis(analysis);
    PrintRecommendations(analysis);
}

void ConsoleMenu::ComparePasswords() const
{
    const std::string firstPassword =
        ReadString("Введите первый пароль: ");

    const std::string secondPassword =
        ReadString("Введите второй пароль: ");

    const PasswordAnalysis firstAnalysis =
        _evaluator.Evaluate(firstPassword);

    const PasswordAnalysis secondAnalysis =
        _evaluator.Evaluate(secondPassword);

    PrintSeparator();

    std::cout << "Результаты первого пароля:\n";
    PrintAnalysis(firstAnalysis);
    PrintRecommendations(firstAnalysis);

    PrintSeparator();

    std::cout << "Результаты второго пароля:\n";
    PrintAnalysis(secondAnalysis);
    PrintRecommendations(secondAnalysis);

    PrintSeparator();

    if (firstAnalysis.score > secondAnalysis.score) {
        std::cout << "Первый пароль получил более высокую оценку.\n";
    } else if (firstAnalysis.score < secondAnalysis.score) {
        std::cout << "Второй пароль получил более высокую оценку.\n";
    } else {
        std::cout << "Пароли получили одинаковую оценку.\n";
    }
}

void ConsoleMenu::ShowSettingsMenu() const
{
    PrintSeparator();

    std::cout << "НАСТРОЙКИ ГЕНЕРАЦИИ\n";

    PrintSettings();
    PrintSeparator();

    std::cout
        << "1. Изменить длину пароля\n"
        << "2. Переключить строчные буквы\n"
        << "3. Переключить заглавные буквы\n"
        << "4. Переключить цифры\n"
        << "5. Переключить специальные символы\n"
        << "6. Переключить исключение похожих символов\n"
        << "7. Указать запрещённые символы\n"
        << "8. Сбросить настройки\n"
        << "0. Вернуться в главное меню\n";
}

void ConsoleMenu::ChangeSettings()
{
    while (true) {
        ShowSettingsMenu();

        const int choice = ReadInteger("Выберите действие: ");

        switch (choice) {
            case 1:
                _settings.SetLength(
                    ReadInteger("Введите длину от 8 до 128: "));
                break;

            case 2:
                _settings.SetUseLowercase(
                    !_settings.IsLowercaseEnabled());
                break;

            case 3:
                _settings.SetUseUppercase(
                    !_settings.IsUppercaseEnabled());
                break;

            case 4:
                _settings.SetUseDigits(
                    !_settings.IsDigitsEnabled());
                break;

            case 5:
                _settings.SetUseSymbols(
                    !_settings.IsSymbolsEnabled());
                break;

            case 6:
                _settings.SetExcludeSimilar(
                    !_settings.IsExcludeSimilarEnabled());
                break;

            case 7:
                _settings.SetExcludedCharacters(
                    ReadString(
                        "Введите запрещённые символы "
                        "(пустая строка — очистить список): "));
                break;

            case 8:
                ResetSettings();
                break;

            case 0:
                return;

            default:
                std::cout << "Неверный пункт меню.\n";
                continue;
        }

        std::cout << "Настройки сохранены.\n";
    }
}

void ConsoleMenu::ResetSettings()
{
    _settings = PasswordSettings();
}

void ConsoleMenu::PrintSettings() const
{
    std::cout
        << "Длина пароля: "
        << _settings.GetLength() << '\n'

        << "Строчные буквы: "
        << GetStateName(_settings.IsLowercaseEnabled()) << '\n'

        << "Заглавные буквы: "
        << GetStateName(_settings.IsUppercaseEnabled()) << '\n'

        << "Цифры: "
        << GetStateName(_settings.IsDigitsEnabled()) << '\n'

        << "Специальные символы: "
        << GetStateName(_settings.IsSymbolsEnabled()) << '\n'

        << "Исключение похожих символов: "
        << GetStateName(_settings.IsExcludeSimilarEnabled()) << '\n'

        << "Запрещённые символы: ";

    if (_settings.GetExcludedCharacters().empty()) {
        std::cout << "Нет\n";
    } else {
        std::cout << _settings.GetExcludedCharacters() << '\n';
    }
}

void ConsoleMenu::PrintAnalysis(
    const PasswordAnalysis& iAnalysis) const
{
    constexpr double percentMultiplier = 100.0;
    constexpr int decimalPrecision = 2;

    std::ostringstream output;

    output << std::fixed << std::setprecision(decimalPrecision);

    PrintSeparator();

    output
        << "РЕЗУЛЬТАТЫ АНАЛИЗА\n"
        << "Длина пароля: " << iAnalysis.length << '\n'
        << "Строчные буквы: " << iAnalysis.lowercaseCount << '\n'
        << "Заглавные буквы: " << iAnalysis.uppercaseCount << '\n'
        << "Цифры: " << iAnalysis.digitsCount << '\n'
        << "Спецсимволы: " << iAnalysis.specialCount << '\n'
        << "Другие символы: " << iAnalysis.otherCount << '\n'
        << "Уникальные символы: " << iAnalysis.uniqueCount << '\n'
        << "Мощность алфавита: " << iAnalysis.alphabetSize << '\n'
        << "Разнообразие: "
        << iAnalysis.diversity * percentMultiplier << "%\n"
        << "Расчётная энтропия: " << iAnalysis.entropy << " бит\n"
        << "Повторения: "
        << GetStateName(iAnalysis.hasRepetitions) << '\n'
        << "Последовательности: "
        << GetStateName(iAnalysis.hasSequences) << '\n'
        << "Даты и годы: "
        << GetStateName(iAnalysis.hasDate) << '\n'
        << "Найден в словаре: "
        << GetStateName(iAnalysis.foundInDictionary) << '\n';

    std::cout << output.str();

    PrintSeparator();

    std::cout
        << "Итоговая оценка: " << iAnalysis.score << "/100\n"
        << "Уровень надёжности: "
        << GetStrengthName(iAnalysis.strength) << '\n';
}

void ConsoleMenu::PrintRecommendations(
    const PasswordAnalysis& iAnalysis) const
{
    const auto recommendations =
        _recommendationGenerator.Generate(iAnalysis);

    PrintSeparator();

    std::cout << "РЕКОМЕНДАЦИИ\n";

    std::size_t number = 1;

    for (const std::string& recommendation : recommendations) {
        std::cout << number++ << ". "
                  << recommendation << '\n';
    }
}

std::string ConsoleMenu::GetStrengthName(
    const PasswordStrength iStrength)
{
    switch (iStrength) {
        case PasswordStrength::VeryWeak:
            return "Очень слабый";

        case PasswordStrength::Weak:
            return "Слабый";

        case PasswordStrength::Medium:
            return "Средний";

        case PasswordStrength::Strong:
            return "Надёжный";

        case PasswordStrength::VeryStrong:
            return "Очень надёжный";
    }

    return "Неизвестный уровень";
}

std::string ConsoleMenu::GetStateName(const bool iValue)
{
    return iValue ? "Да" : "Нет";
}

int ConsoleMenu::ReadInteger(
    const std::string& iMessage)
{
    while (true) {
        const std::string input = ReadString(iMessage);

        std::istringstream stream(input);

        int value = 0;
        char extraCharacter = '\0';

        if (stream >> value && !(stream >> extraCharacter)) {
            return value;
        }

        std::cout << "Ошибка ввода. Введите целое число.\n";
    }
}

std::string ConsoleMenu::ReadString(
    const std::string& iMessage)
{
    std::cout << iMessage;

    std::string input;

    if (!std::getline(std::cin, input)) {
        throw InputClosed();
    }

    return input;
}

void ConsoleMenu::ShowHelp() const
{
    PrintSeparator();

    std::cout
        << "СПРАВКА ПО ПРОГРАММЕ\n\n"

        << "1. Генерация пароля выполняется согласно настройкам.\n"

        << "2. Массовая генерация позволяет получить "
        << "до 100 паролей за один раз.\n"

        << "3. Оценка учитывает длину, состав, разнообразие, "
        << "энтропию и предсказуемые шаблоны.\n"

        << "4. Сравнение выполняется по итоговым баллам.\n"

        << "5. Настройки позволяют изменить длину "
        << "и доступные категории символов.\n"

        << "6. Допустимая длина генерации — от 8 до 128 символов.\n"

        << "7. Поддерживаются печатные символы ASCII.\n"

        << "8. Итоговая оценка находится в диапазоне от 0 до 100.\n"

        << "9. Оценка носит рекомендательный характер "
        << "и не гарантирует безопасность пароля.\n"

        << "10. Вводимые пароли отображаются в консоли. "
        << "Не используйте действующие пароли при тестировании.\n";

    PrintSeparator();
}

void ConsoleMenu::PrintSeparator()
{
    std::cout
        << "==================================================\n";
}