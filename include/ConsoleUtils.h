#pragma once
#ifndef PHARMACY_CONSOLE_UTILS_H
#define PHARMACY_CONSOLE_UTILS_H

#include <iostream>
#include <limits>
#include <string>
#include <vector>

namespace Utils {
    // Класс для консоли, безопасного ввода и обработки строк/дат
    class ConsoleUtils {
    public:
        static void initConsoleUTF8();

        static void clearScreen();
        static void pause(const std::string& message = "\nНажмите Enter для продолжения...");

        static void printHeader(const std::string& title, int width = 100);
        static void printSeparator(char ch = '-', int width = 100);

        static size_t utf8Length(const std::string& str);
        static std::string padRightUTF8(const std::string& str, size_t width);
        static std::string truncateUTF8(const std::string& str, size_t maxWidth);

        static std::string trim(const std::string& str);
        static std::string toLowerUTF8(const std::string& str);
        static std::vector<std::string> split(const std::string& str, char delimiter);
        static bool isValidDate(const std::string& dateStr);
        static bool isDateExpired(const std::string& expiryDateStr);
        static std::string getCurrentDate();
        static std::string getCurrentDateTime();

        static std::string readLine(const std::string& prompt, bool allowEmpty = false);
        static bool readConfirmation(const std::string& prompt);

        // Шаблон. метод для безопасного ввода чисел с проверкой диапазона
        template <typename T>
        static T readNumber(const std::string& prompt,
            T minVal = std::numeric_limits<T>::lowest(),
            T maxVal = std::numeric_limits<T>::max()) {
            T value{};
            while (true) {
                std::cout << prompt;
                if (!(std::cin >> value)) {
                    if (std::cin.eof()) {
                        std::cin.clear();
                        throw std::runtime_error("Поток ввода неожиданно прерван (EOF).");
                    }
                    std::cin.clear();
                    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                    std::cout << "  [Ошибка ввода] Пожалуйста, введите корректное число.\n";
                    continue;
                }

                char nextChar = static_cast<char>(std::cin.peek());
                if (nextChar != '\n' && nextChar != EOF && nextChar != ' ' && nextChar != '\t') {
                    std::cin.clear();
                    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                    std::cout << "  [Ошибка ввода] Обнаружены недопустимые символы после числа.\n";
                    continue;
                }

                std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

                if (value < minVal || value > maxVal) {
                    std::cout << "  [Ошибка диапазона] Значение должно быть в пределах от "
                        << minVal << " до " << maxVal << ".\n";
                    continue;
                }

                return value;
            }
        }
    };

} 

#endif