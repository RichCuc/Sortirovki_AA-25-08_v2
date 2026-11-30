#include "Radix.h"
#include <algorithm>
#include <cmath>
#include <format>
#include <string>



static void sortDigits(std::vector<int>& a)
{
    if (a.empty())
        return;

    int maximum = *std::max_element(a.begin(), a.end());
    int exp = 1;

    while (maximum / exp > 0)
    {
        std::vector<int> buckets[10];

        for (int number : a)
        {
            int digit = (number / exp) % 10;
            buckets[digit].push_back(number);
        }

        a.clear();

        for (int i = 0; i < 10; ++i)
            a.insert(a.end(), buckets[i].begin(), buckets[i].end());

        if (exp > maximum / 10)
            break;

        exp *= 10;
    }
}

std::vector<double> radixSort(std::vector<double> arr)
{
    int scale = 1;

    for (double value : arr)
    {
        while (std::round(value * scale) / scale != value)
        {
            scale *= 10;
        }
    }

    std::vector<int> positive;
    std::vector<int> negative;

    for (double value : arr)
    {
        int number = std::round(value * scale);
        
        if (number < 0)
            negative.push_back(-number);
        else
            positive.push_back(number);
    }

    sortDigits(positive);
    sortDigits(negative);
    arr.clear();

    for (int i = negative.size(); i > 0; --i)
        arr.push_back(-static_cast<double>(negative[i - 1]) / scale);

    for (int number : positive)
        arr.push_back(static_cast<double>(number) / scale);

    return arr;
}