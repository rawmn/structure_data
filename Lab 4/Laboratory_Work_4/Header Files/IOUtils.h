#pragma once
#include <iostream>
#include <string>
#include <cstdlib>
#include <cerrno>
#include <climits>

//! \brief Очищает консоль.
inline void ClearScreen()
{
#ifdef _WIN32
    std::system("cls");
#else
    std::system("clear");
#endif
}

//! \brief Читает строку из консоли. При закрытии ввода (EOF) завершает программу.
inline std::string ReadLine()
{
    std::string line;
    if (!std::getline(std::cin, line))
    {
        std::cout << std::endl;
        std::exit(0);
    }
    return line;
}

//! \brief Убирает пробельные символы в начале и в конце строки.
inline std::string Trim(const std::string& source)
{
    const char* whitespace = " \t\r\n";
    size_t begin = source.find_first_not_of(whitespace);
    if (begin == std::string::npos)
    {
        return "";
    }
    size_t end = source.find_last_not_of(whitespace);
    return source.substr(begin, end - begin + 1);
}

//! \brief Преобразует строку в целое число. Возвращает false, если это не число.
inline bool ParseInt(const std::string& source, int& result)
{
    std::string text = Trim(source);
    if (text.empty())
    {
        return false;
    }

    char* parsedEnd = nullptr;
    errno = 0;
    long value = std::strtol(text.c_str(), &parsedEnd, 10);
    if (errno == ERANGE || *parsedEnd != '\0')
    {
        return false;
    }
    if (value < INT_MIN || value > INT_MAX)
    {
        return false;
    }
    result = static_cast<int>(value);
    return true;
}

//! \brief Запрашивает целое число, пока не будет введено корректное.
inline int ReadInt(const char* prompt)
{
    int value;
    while (true)
    {
        std::cout << prompt;
        if (ParseInt(ReadLine(), value))
        {
            return value;
        }
        std::cout << "Invalid input: enter a whole number.\n";
    }
}

//! \brief Запрашивает целое число из диапазона [min, max].
inline int ReadIntInRange(const char* prompt, int min, int max)
{
    int value;
    while (true)
    {
        std::cout << prompt;
        if (ParseInt(ReadLine(), value) && value >= min && value <= max)
        {
            return value;
        }
        std::cout << "Invalid input: enter a whole number from " << min << " to " << max << ".\n";
    }
}

//! \brief Запрашивает непустую строку (пробелы по краям убираются).
inline std::string ReadString(const char* prompt)
{
    while (true)
    {
        std::cout << prompt;
        std::string text = Trim(ReadLine());
        if (!text.empty())
        {
            return text;
        }
        std::cout << "Invalid input: value must not be empty.\n";
    }
}

//! \brief Читает пункт меню. При ошибке возвращает -1 и записывает текст в message.
inline int ReadChoice(int min, int max, std::string& message)
{
    std::cout << "Choice: ";
    int value;
    if (!ParseInt(ReadLine(), value) || value < min || value > max)
    {
        message = "Invalid choice. Enter a number from " + std::to_string(min) +
                  " to " + std::to_string(max) + ".";
        return -1;
    }
    return value;
}

//! \brief Печатает сообщение о результате предыдущего действия и очищает его.
inline void PrintMessage(std::string& message)
{
    if (!message.empty())
    {
        std::cout << ">> " << message << "\n\n";
        message.clear();
    }
}
