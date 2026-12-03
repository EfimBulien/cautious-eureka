#ifdef _WIN32
    #include <windows.h>
#endif
#include <iostream>
#include <vector>
#include <algorithm>
#include <iterator>

void print(const std::vector<int> &v, const char *title)
{
    std::cout << title;
    std::copy(v.begin(), v.end(), std::ostream_iterator<int>(std::cout, " "));
    std::cout << '\n';
}

void partitionBySign(std::vector<int> &arr)
{
    std::vector<int> temp;
    temp.reserve(arr.size());

    for (int x : arr)
        if (x >= 0)
            temp.push_back(x);

    for (int x : arr)
        if (x < 0)
            temp.push_back(x);

    arr = std::move(temp);
}

int main()
{
    #ifdef _WIN32
        SetConsoleOutputCP(CP_UTF8);
        SetConsoleCP(CP_UTF8);
    #endif

    int n = 0;
    std::cout << "Введите размер массива: ";
    if (!(std::cin >> n) || n <= 0)
    {
        std::cout << "Некорректный размер массива!\n";
        return 1;
    }

    std::vector<int> arr(n);

    std::cout << "Введите " << n << " целых чисел: ";
    for (int &x : arr)
    {
        if (!(std::cin >> x))
        {
            std::cout << "Ошибка ввода!\n";
            return 1;
        }
    }

    print(arr, "Исходный массив:        ");

    partitionBySign(arr);

    print(arr, "Преобразованный массив: ");

    return 0;
}