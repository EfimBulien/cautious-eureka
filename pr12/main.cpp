#include <iostream>
#include <vector>
#include <algorithm>

#ifdef _WIN32
#include <windows.h>
#endif

void printMatrix(const std::vector<std::vector<int>>& mat) {
    for (const auto& row : mat) {
        for (int val : row) {
            std::cout << val << ' ';
        }
        std::cout << '\n';
    }
}

bool hasZeroOnMainDiagonal(const std::vector<std::vector<int>>& mat) {
    int rows = static_cast<int>(mat.size());
    int cols = static_cast<int>(mat[0].size());
    int limit = std::min(rows, cols);
    for (int i = 0; i < limit; i++) {
        if (mat[i][i] == 0) return true;
    }
    return false;
}

void insertionSortRowDesc(std::vector<int>& row) {
    int m = static_cast<int>(row.size());
    for (int i = 1; i < m; i++) {
        int key = row[i];
        int j = i - 1;
        while (j >= 0 && row[j] < key) {
            row[j + 1] = row[j];
            j--;
        }
        row[j + 1] = key;
    }
}

void insertionSortColDesc(std::vector<std::vector<int>>& mat, int col) {
    int n = static_cast<int>(mat.size());
    for (int i = 1; i < n; i++) {
        int key = mat[i][col];
        int j = i - 1;
        while (j >= 0 && mat[j][col] < key) {
            mat[j + 1][col] = mat[j][col];
            j--;
        }
        mat[j + 1][col] = key;
    }
}

int main() {
    #ifdef _WIN32
        SetConsoleOutputCP(CP_UTF8);
        SetConsoleCP(CP_UTF8);
    #endif

    int n, m;
    std::cout << "Введите количество строк n: ";
    if (!(std::cin >> n) || n <= 0) {
        std::cerr << "Ошибка: некорректное количество строк!\n";
        return 1;
    }
    std::cout << "Введите количество столбцов m: ";
    if (!(std::cin >> m) || m <= 0) {
        std::cerr << "Ошибка: некорректное количество столбцов!\n";
        return 1;
    }

    std::vector<std::vector<int>> mat(n, std::vector<int>(m));
    std::cout << "Введите элементы матрицы (" << n << "x" << m << "):\n";
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) {
            if (!(std::cin >> mat[i][j])) {
                std::cerr << "Ошибка ввода элемента!\n";
                return 1;
            }
        }
    }

    std::cout << "\nИсходная матрица:\n";
    printMatrix(mat);

    bool zeroDiag = hasZeroOnMainDiagonal(mat);

    if (!zeroDiag) {
        std::cout << "Главная диагональ не содержит нулей. Сортируем первую строку по убыванию (вставками).\n";
        insertionSortRowDesc(mat[0]);
    } else {
        std::cout << "Главная диагональ содержит ноль. Сортируем второй столбец по убыванию (вставками).\n";
        if (m < 2) {
            std::cerr << "Ошибка: во втором столбце нет элементов (m < 2)!\n";
            return 1;
        }
        insertionSortColDesc(mat, 1);
    }

    std::cout << "\nРезультат:\n";
    printMatrix(mat);

    return 0;
}
