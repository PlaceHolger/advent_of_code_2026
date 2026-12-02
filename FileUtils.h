#pragma once

#include <cerrno>
#include <cctype>
#include <cinttypes>
#include <fstream>
#include <iostream>
#include <limits>
#include <string>
#include <type_traits>
#include <utility>
#include <vector>

class FileUtils
{
public:
    template <typename T>
    static bool ReadWholeFile(const std::string& path, std::vector<T>& values)
    {
        static_assert(std::is_integral<T>::value && !std::is_same<T, bool>::value,
            "FileUtils supports integer types other than bool, or std::string");

        return ReadLines(path, values, [](std::string& line, T& value) -> bool
        {
            const char* begin = line.c_str();
            const char* const limit = begin + line.size();
            while (begin != limit && std::isspace(static_cast<unsigned char>(*begin)))
            {
                ++begin;
            }

            char* end = nullptr;
            errno = 0;
            bool outOfRange = false;
            if (std::is_signed<T>::value)
            {
                const std::intmax_t parsed = std::strtoimax(begin, &end, 10);
                outOfRange = errno == ERANGE ||
                    parsed < static_cast<std::intmax_t>((std::numeric_limits<T>::min)()) ||
                    parsed > static_cast<std::intmax_t>((std::numeric_limits<T>::max)());
                if (!outOfRange)
                {
                    value = static_cast<T>(parsed);
                }
            }
            else
            {
                const std::uintmax_t parsed = std::strtoumax(begin, &end, 10);
                outOfRange = *begin == '-' || errno == ERANGE ||
                    parsed > static_cast<std::uintmax_t>((std::numeric_limits<T>::max)());
                if (!outOfRange)
                {
                    value = static_cast<T>(parsed);
                }
            }

            if (end != begin)
            {
                while (end != limit && std::isspace(static_cast<unsigned char>(*end)))
                {
                    ++end;
                }
            }
            if (end == begin || end != limit || outOfRange)
            {
                return false;
            }
            return true;
        });
    }

    static bool ReadWholeFile(const std::string& path, std::vector<std::string>& lines)
    {
        return ReadLines(path, lines, [](std::string& line, std::string& value) -> bool
        {
            value = std::move(line);
            return true;
        });
    }

private:
    template <typename T, typename Convert>
    static bool ReadLines(const std::string& path, std::vector<T>& values, Convert convert)
    {
        std::ifstream file(path);
        if (!file.is_open())
        {
            std::cerr << "Could not open file: " << path << '\n';
            return false;
        }

        std::vector<T> result;
        std::string line;
        std::size_t lineNumber = 0;
        while (std::getline(file, line))
        {
            ++lineNumber;
            T value{};
            if (!convert(line, value))
            {
                std::cerr << "Invalid integer in " << path << " at line " << lineNumber << '\n';
                return false;
            }
            result.push_back(std::move(value));
        }

        if (file.bad() || !file.eof())
        {
            std::cerr << "Could not read file: " << path << '\n';
            return false;
        }
        values.swap(result);
        return true;
    }
};
