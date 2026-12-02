#include <iostream>
#include <vector>
#include <string>
#include <iomanip>
#include <algorithm>
#include <limits>

#ifdef _WIN32
#include <windows.h>
#endif

struct Time {
    int hours;
    int minutes;
};

struct Train {
    int number;
    std::string departure;
    std::string destination;
    Time departureTime;
    Time travelTime;
};

int timeToMinutes(const Time& t) {
    return t.hours * 60 + t.minutes;
}

bool validateTime(int h, int m) {
    return h >= 0 && h <= 23 && m >= 0 && m <= 59;
}

bool validateTravelTime(int h, int m) {
    return h >= 0 && m >= 0 && m <= 59 && (h > 0 || m > 0);
}

void clearBuffer() {
    std::cin.clear();
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
}

bool inputTrain(Train& t) {
    std::cout << "Номер поезда: ";
    if (!(std::cin >> t.number) || t.number <= 0) {
        std::cerr << "Ошибка: номер поезда должен быть положительным числом.\n";
        clearBuffer();
        return false;
    }

    clearBuffer();
    std::cout << "Пункт отправления: ";
    if (!std::getline(std::cin, t.departure) || t.departure.empty()) {
        std::cerr << "Ошибка: пункт отправления не может быть пустым.\n";
        return false;
    }

    std::cout << "Пункт назначения: ";
    if (!std::getline(std::cin, t.destination) || t.destination.empty()) {
        std::cerr << "Ошибка: пункт назначения не может быть пустым.\n";
        return false;
    }

    std::cout << "Время отправления (часы минуты): ";
    int h, m;
    if (!(std::cin >> h >> m) || !validateTime(h, m)) {
        std::cerr << "Ошибка: некорректное время отправления.\n";
        clearBuffer();
        return false;
    }
    t.departureTime.hours = h;
    t.departureTime.minutes = m;

    std::cout << "Время в пути (часы минуты): ";
    if (!(std::cin >> h >> m) || !validateTravelTime(h, m)) {
        std::cerr << "Ошибка: некорректное время в пути.\n";
        clearBuffer();
        return false;
    }
    t.travelTime.hours = h;
    t.travelTime.minutes = m;

    return true;
}

void fillTestData(std::vector<Train>& trains) {
    trains = {
        {101, "Москва", "Санкт-Петербург", {10, 0}, {7, 30}},
        {102, "Санкт-Петербург", "Москва", {12, 0}, {7, 45}},
        {103, "Москва", "Киев", {8, 0}, {10, 15}},
        {104, "Киев", "Москва", {14, 0}, {10, 0}},
        {105, "Москва", "Санкт-Петербург", {22, 0}, {8, 0}},
        {106, "Санкт-Петербург", "Ростов", {9, 0}, {14, 30}},
        {107, "Ростов", "Москва", {16, 0}, {15, 0}},
        {108, "Москва", "Санкт-Петербург", {6, 30}, {6, 45}},
        {109, "Казань", "Москва", {11, 0}, {12, 30}},
        {110, "Москва", "Нижний Новгород", {7, 0}, {5, 30}},
        {111, "Нижний Новгород", "Москва", {13, 0}, {5, 15}},
    };
}

void printTrain(const Train& t) {
    std::cout << std::setw(8) << t.number
              << std::setw(18) << t.departure
              << std::setw(18) << t.destination
              << std::setw(2) << std::setfill('0') << t.departureTime.hours << ":"
              << std::setw(2) << std::setfill('0') << t.departureTime.minutes << std::setfill(' ')
              << std::setw(9) << std::setfill('0') << t.travelTime.hours << ":"
              << std::setw(2) << std::setfill('0') << t.travelTime.minutes << std::setfill(' ')
              << '\n';
}

void printTable(const std::vector<Train>& trains) {
    if (trains.empty()) {
        std::cout << "Список поездов пуст.\n";
        return;
    }
    std::cout << std::setw(8) << "Номер"
              << std::setw(18) << "Отправление"
              << std::setw(18) << "Назначение"
              << std::setw(12) << "Время отправл."
              << std::setw(12) << "Время в пути"
              << '\n';
    std::cout << std::string(68, '-') << '\n';
    for (const auto& t : trains) printTrain(t);
    std::cout << '\n';
}

void sortByColumn(std::vector<Train>& trains, int col, bool ascending) {
    if (trains.empty()) return;
    std::sort(trains.begin(), trains.end(), [&](const Train& a, const Train& b) {
        bool less = false;
        switch (col) {
            case 1: less = a.number < b.number; break;
            case 2: less = a.departure < b.departure; break;
            case 3: less = a.destination < b.destination; break;
            case 4: less = timeToMinutes(a.departureTime) < timeToMinutes(b.departureTime); break;
            case 5: less = timeToMinutes(a.travelTime) < timeToMinutes(b.travelTime); break;
            default: less = a.number < b.number; break;
        }
        return ascending ? less : !less;
    });
}

void filterMoscowSPb(const std::vector<Train>& trains) {
    std::vector<Train> filtered;
    for (const auto& t : trains) {
        if (t.departure == "Москва" && t.destination == "Санкт-Петербург") {
            filtered.push_back(t);
        }
    }

    std::cout << "Поезда, следующие из Москвы в Санкт-Петербург:\n";
    if (filtered.empty()) {
        std::cout << "Таких поездов нет.\n";
    } else {
        printTable(filtered);
        int maxMinutes = 0;
        for (const auto& t : filtered) {
            maxMinutes = std::max(maxMinutes, timeToMinutes(t.travelTime));
        }
        std::cout << "Максимальное время в пути: "
                  << maxMinutes / 60 << " ч " << maxMinutes % 60 << " мин\n";
    }
    std::cout << '\n';
}

int main() {
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
#endif

    std::vector<Train> trains;
    int choice = -1;

    while (choice != 0) {
        std::cout << "=== Расписание поездов ===\n";
        std::cout << "1 - Добавить поезд вручную\n";
        std::cout << "2 - Заполнить тестовыми данными\n";
        std::cout << "3 - Вывести таблицу всех поездов\n";
        std::cout << "4 - Отсортировать по столбцу\n";
        std::cout << "5 - Поезда Москва -> Санкт-Петербург и максимальное время в пути\n";
        std::cout << "0 - Выход\n";
        std::cout << "Ваш выбор: ";

        if (!(std::cin >> choice)) {
            std::cerr << "Ошибка ввода!\n";
            clearBuffer();
            continue;
        }

        switch (choice) {
            case 1: {
                Train t;
                if (inputTrain(t)) trains.push_back(t);
                break;
            }
            case 2:
                fillTestData(trains);
                std::cout << "Заполнено " << trains.size() << " поездов.\n\n";
                break;
            case 3:
                printTable(trains);
                break;
            case 4: {
                std::cout << "Столбец (1-номер, 2-отправление, 3-назначение, 4-время отправл., 5-время пути): ";
                int col;
                if (!(std::cin >> col) || col < 1 || col > 5) {
                    std::cerr << "Ошибка: некорректный столбец.\n";
                    clearBuffer();
                    break;
                }
                std::cout << "Направление (1-возрастание, 2-убывание): ";
                int dir;
                if (!(std::cin >> dir) || (dir != 1 && dir != 2)) {
                    std::cerr << "Ошибка: некорректное направление.\n";
                    clearBuffer();
                    break;
                }
                sortByColumn(trains, col, dir == 1);
                std::cout << "Отсортировано.\n\n";
                break;
            }
            case 5:
                filterMoscowSPb(trains);
                break;
            case 0:
                std::cout << "Выход.\n";
                break;
            default:
                std::cerr << "Неверный выбор!\n";
        }
    }

    return 0;
}
