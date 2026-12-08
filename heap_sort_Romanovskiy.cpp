#include "heap_sort_Romanovskiy.hpp"

#include <algorithm>
#include <vector>

using namespace std;

int left(int i)
{
    return 2 * i + 1;
}

int right(int i)
{
    return 2 * i + 2;
}

template <typename T>
void heapify(vector<T>& a, int size, int i)
{
    if (i >= size / 2)
    {
        return;
    }

    int l = left(i);
    int r = right(i);
    int largest = i;

    if (a[l] > a[largest])
    {
        largest = l;
    }

    if (r < size && a[r] > a[largest])
    {
        largest = r;
    }

    if (largest != i)
    {
        swap(a[i], a[largest]);
        heapify(a, size, largest);
    }
}

template <typename T>
void build_heap(vector<T>& a)
{
    int size = static_cast<int>(a.size());
    for (int i = size / 2 - 1; i >= 0; i--)
    {
        heapify(a, size, i);
    }
}


template <typename T>
vector<T> heap_sort(vector<T> a)
{
    int size = static_cast<int>(a.size());

    build_heap(a);

    for (int i = size - 1; i > 0; i--)
    {
        swap(a[i], a[0]);
        heapify(a, i, 0);
    }

    return a;
}


template vector<int> heap_sort<int>(vector<int> a);
template vector<double> heap_sort<double>(vector<double> a);