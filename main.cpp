
#include <algorithm>
#include <chrono>
#include <cmath>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>

#include "GnomeSort_Zykov.h"
#include "Radix.h"
#include "CombSort_Sannikov.h"
#include "heap_sort_Romanovskiy.hpp"
#include "ShakerSort_Anisimov.h"

using Array = std::vector<double>;

Array runSort(Array arr, std::size_t number)
{
    switch (number)
    {
        case 0:
            std::sort(arr.begin(), arr.end());
            return arr;

        case 1:
            return radixSort(std::move(arr));

        case 2:
            return CombSort(std::move(arr));

        case 3:
            heap_sort(arr.data(), static_cast<int>(arr.size()));
            return arr;

        case 4:
            return gnomeSort(std::move(arr));

        case 5:
            return shakerSort(std::move(arr));

        default:
            throw std::out_of_range("Неизвестная сортировка");
    }
}

int main()
{
    const std::vector<std::string> methods = {
        "std::sort",
        "Radix",
        "Comb",
        "Heap",
        "Gnome",
        "Shaker"
    };

    std::ifstream list("files.txt");
    std::vector<std::string> files;
    std::string filename;

    int fileWidth = 24;

    while (list >> filename)
    {
        files.push_back(filename);

        fileWidth = std::max(
            fileWidth,
            static_cast<int>(filename.size()) + 2
        );
    }

    if (files.empty())
    {
        std::cerr << "Не удалось прочитать список files.txt.\n";
        return 1;
    }

    const int countWidth = 9;
    const int timeWidth = 13;
    const std::size_t methodCount = methods.size();

    const std::string line(
        fileWidth + countWidth + methodCount * timeWidth, '-'
    );

    std::cout << "Время сортировок в миллисекундах.\n"
              << std::left << std::setw(fileWidth) << "File"
              << std::right << std::setw(countWidth) << "Count";

    for (const std::string& method : methods)
    {
        std::cout << std::setw(timeWidth) << method;
    }

    std::cout << '\n' << line << '\n'
              << std::fixed << std::setprecision(6);

    std::size_t loaded = 0;
    std::size_t runs = 0;
    std::size_t errors = 0;

    for (const std::string& name : files)
    {
        std::ifstream file(name);

        Array original;
        double value;
        bool valid = file.is_open();

        while (valid && (file >> std::ws) && !file.eof())
        {
            if (!(file >> value) || !std::isfinite(value))
            {
                valid = false;
            }
            else
            {
                original.push_back(value);
            }
        }

        std::cout << std::left << std::setw(fileWidth) << name
                  << std::right;

        if (!valid || original.empty())
        {
            std::cout << std::setw(countWidth) << "-";

            for (std::size_t i = 0; i < methodCount; ++i)
            {
                std::cout << std::setw(timeWidth) << "FILE ERROR";
            }

            std::cout << '\n';
            continue;
        }

        ++loaded;

        std::cout << std::setw(countWidth) << original.size();

        Array expected = original;
        std::sort(expected.begin(), expected.end());

        for (std::size_t i = 0; i < methodCount; ++i)
        {
            Array arr = original;

            const auto start = std::chrono::steady_clock::now();

            arr = runSort(std::move(arr), i);

            const auto finish = std::chrono::steady_clock::now();

            ++runs;

            if (arr != expected)
            {
                std::cout << std::setw(timeWidth) << "ERROR";
                ++errors;
            }
            else
            {
                const double ms =
                    std::chrono::duration<double, std::milli>(
                        finish - start
                    ).count();

                std::cout << std::setw(timeWidth) << ms;
            }
        }

        std::cout << '\n';
    }

    std::cout << line << '\n'
              << "Прочитано файлов: " << loaded
              << '/' << files.size() << '\n'
              << "Выполнено сортировок: " << runs << '\n'
              << "Ошибок результатов: " << errors << '\n';

    return 0;
}
