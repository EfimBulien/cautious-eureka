#include <iostream>
#include <vector>
#include <string>
#include <iomanip>
#include <algorithm>
#include <limits>
#include <sstream>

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
    Time depTime;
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

bool readTrain(Train& t) {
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
    t.depTime.hours = h;
    t.depTime.minutes = m;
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

std::vector<Train> testData() {
    return {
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

std::size_t utf8Length(const std::string& s) {
    std::size_t len = 0;
    for (unsigned char c : s) {
        if ((c & 0xC0) != 0x80) ++len;
    }
    return len;
}

std::string padRight(const std::string& s, std::size_t width) {
    std::size_t len = utf8Length(s);
    if (len >= width) return s;
    return s + std::string(width - len, ' ');
}

std::string padLeft(const std::string& s, std::size_t width) {
    std::size_t len = utf8Length(s);
    if (len >= width) return s;
    return std::string(width - len, ' ') + s;
}

std::string twoDigits(int v) {
    std::ostringstream os;
    os << std::setw(2) << std::setfill('0') << v;
    return os.str();
}

std::string formatTime(const Time& t) {
    return twoDigits(t.hours) + ":" + twoDigits(t.minutes);
}

constexpr std::size_t W_NUM  = 8;
constexpr std::size_t W_DEP  = 20;
constexpr std::size_t W_DST  = 20;
constexpr std::size_t W_TIME = 8;

void printTrainRow(const Train& t) {
    std::cout << padLeft(std::to_string(t.number), W_NUM)
              << ' ' << padRight(t.departure, W_DEP)
              << ' ' << padRight(t.destination, W_DST)
              << ' ' << padLeft(formatTime(t.depTime), W_TIME)
              << ' ' << padLeft(formatTime(t.travelTime), W_TIME)
              << '\n';
}

void printTableHeader() {
    std::cout << padLeft("Номер", W_NUM)
              << ' ' << padRight("Отправление", W_DEP)
              << ' ' << padRight("Назначение", W_DST)
              << ' ' << padLeft("Отправл.", W_TIME)
              << ' ' << padLeft("В пути", W_TIME)
              << '\n';
    std::size_t lineLen = W_NUM + W_DEP + W_DST + W_TIME * 2 + 4;
    std::cout << std::string(lineLen, '-') << '\n';
}

bool isMoscowSPb(const Train& t) {
    return t.departure == "Москва" && t.destination == "Санкт-Петербург";
}

struct DNode {
    Train data;
    DNode* prev;
    DNode* next;
    explicit DNode(const Train& t) : data(t), prev(nullptr), next(nullptr) {}
};

class DoublyLinkedList {
    DNode* head;
    DNode* tail;
    int cnt;
public:
    DoublyLinkedList() : head(nullptr), tail(nullptr), cnt(0) {}
    ~DoublyLinkedList() { clear(); }

    void addFront(const Train& t) {
        DNode* node = new DNode(t);
        if (!head) { head = tail = node; }
        else { node->next = head; head->prev = node; head = node; }
        cnt++;
    }

    void addBack(const Train& t) {
        DNode* node = new DNode(t);
        if (!tail) { head = tail = node; }
        else { tail->next = node; node->prev = tail; tail = node; }
        cnt++;
    }

    void addMiddle(const Train& t, int pos) {
        if (pos <= 0) { addFront(t); return; }
        if (pos >= cnt) { addBack(t); return; }
        DNode* cur = head;
        for (int i = 0; i < pos && cur; i++) cur = cur->next;
        if (!cur) { addBack(t); return; }
        DNode* node = new DNode(t);
        node->prev = cur;
        node->next = cur->next;
        if (cur->next) cur->next->prev = node;
        cur->next = node;
        cnt++;
    }

    void removeFront() {
        if (!head) return;
        DNode* tmp = head;
        head = head->next;
        if (head) head->prev = nullptr;
        else tail = nullptr;
        delete tmp;
        cnt--;
    }

    void removeBack() {
        if (!tail) return;
        DNode* tmp = tail;
        tail = tail->prev;
        if (tail) tail->next = nullptr;
        else head = nullptr;
        delete tmp;
        cnt--;
    }

    void removeMiddle(int pos) {
        if (cnt == 0) return;
        if (pos <= 0) { removeFront(); return; }
        if (pos >= cnt - 1) { removeBack(); return; }
        DNode* cur = head;
        for (int i = 0; i < pos && cur; i++) cur = cur->next;
        if (!cur) return;
        if (cur->prev) cur->prev->next = cur->next;
        if (cur->next) cur->next->prev = cur->prev;
        delete cur;
        cnt--;
    }

    void update(int pos, const Train& t) {
        if (cnt == 0) return;
        if (pos < 0) pos = 0;
        if (pos >= cnt) pos = cnt - 1;
        DNode* cur = head;
        for (int i = 0; i < pos && cur; i++) cur = cur->next;
        if (cur) cur->data = t;
    }

    int size() const { return cnt; }
    bool empty() const { return cnt == 0; }

    Train get(int pos) const {
        DNode* cur = head;
        for (int i = 0; i < pos && cur; i++) cur = cur->next;
        return cur ? cur->data : Train{};
    }

    void set(int pos, const Train& t) { update(pos, t); }

    void printTable() const {
        if (cnt == 0) { std::cout << "Список пуст.\n\n"; return; }
        printTableHeader();
        DNode* cur = head;
        while (cur) { printTrainRow(cur->data); cur = cur->next; }
        std::cout << '\n';
    }

    void sortByColumn(int col, bool ascending) {
        if (cnt <= 1) return;
        std::vector<Train> v;
        DNode* cur = head;
        while (cur) { v.push_back(cur->data); cur = cur->next; }
        std::sort(v.begin(), v.end(), [&](const Train& a, const Train& b) {
            bool less = false;
            switch (col) {
                case 1: less = a.number < b.number; break;
                case 2: less = a.departure < b.departure; break;
                case 3: less = a.destination < b.destination; break;
                case 4: less = timeToMinutes(a.depTime) < timeToMinutes(b.depTime); break;
                case 5: less = timeToMinutes(a.travelTime) < timeToMinutes(b.travelTime); break;
                default: less = a.number < b.number; break;
            }
            return ascending ? less : !less;
        });
        clear();
        for (const auto& t : v) addBack(t);
    }

    void filterMoscowSPb() const {
        std::cout << "Поезда, следующие из Москвы в Санкт-Петербург:\n";
        bool any = false;
        int maxMin = 0;
        DNode* cur = head;
        while (cur) {
            if (isMoscowSPb(cur->data)) {
                if (!any) { printTableHeader(); any = true; }
                printTrainRow(cur->data);
                maxMin = std::max(maxMin, timeToMinutes(cur->data.travelTime));
            }
            cur = cur->next;
        }
        if (!any) {
            std::cout << "Таких поездов нет.\n";
        } else {
            std::cout << "Максимальное время в пути: "
                      << maxMin / 60 << " ч " << maxMin % 60 << " мин\n";
        }
        std::cout << '\n';
    }

    void clear() {
        while (head) {
            DNode* tmp = head;
            head = head->next;
            delete tmp;
        }
        tail = nullptr;
        cnt = 0;
    }
};

struct QNode {
    Train data;
    QNode* next;
    explicit QNode(const Train& t) : data(t), next(nullptr) {}
};

class Queue {
    QNode* head;
    QNode* tail;
    int cnt;
public:
    Queue() : head(nullptr), tail(nullptr), cnt(0) {}
    ~Queue() { clear(); }

    void addBack(const Train& t) {
        QNode* node = new QNode(t);
        if (!tail) { head = tail = node; }
        else { tail->next = node; tail = node; }
        cnt++;
    }

    void addFront(const Train& t) {
        QNode* node = new QNode(t);
        if (!head) { head = tail = node; }
        else { node->next = head; head = node; }
        cnt++;
    }

    void addMiddle(const Train& t, int pos) {
        if (pos <= 0) { addFront(t); return; }
        if (pos >= cnt) { addBack(t); return; }
        QNode* cur = head;
        for (int i = 0; i < pos - 1 && cur; i++) cur = cur->next;
        if (!cur) { addBack(t); return; }
        QNode* node = new QNode(t);
        node->next = cur->next;
        cur->next = node;
        cnt++;
    }

    void removeFront() {
        if (!head) return;
        QNode* tmp = head;
        head = head->next;
        if (!head) tail = nullptr;
        delete tmp;
        cnt--;
    }

    void removeBack() {
        if (!tail) return;
        if (head == tail) { delete head; head = tail = nullptr; cnt = 0; return; }
        QNode* cur = head;
        while (cur->next != tail) cur = cur->next;
        delete tail;
        tail = cur;
        tail->next = nullptr;
        cnt--;
    }

    void removeMiddle(int pos) {
        if (cnt == 0) return;
        if (pos <= 0) { removeFront(); return; }
        if (pos >= cnt - 1) { removeBack(); return; }
        QNode* cur = head;
        for (int i = 0; i < pos - 1 && cur; i++) cur = cur->next;
        if (!cur || !cur->next) return;
        QNode* tmp = cur->next;
        cur->next = tmp->next;
        delete tmp;
        cnt--;
    }

    void update(int pos, const Train& t) {
        if (cnt == 0) return;
        if (pos < 0) pos = 0;
        if (pos >= cnt) pos = cnt - 1;
        QNode* cur = head;
        for (int i = 0; i < pos && cur; i++) cur = cur->next;
        if (cur) cur->data = t;
    }

    int size() const { return cnt; }
    bool empty() const { return cnt == 0; }

    Train get(int pos) const {
        QNode* cur = head;
        for (int i = 0; i < pos && cur; i++) cur = cur->next;
        return cur ? cur->data : Train{};
    }

    void printTable() const {
        if (cnt == 0) { std::cout << "Очередь пуста.\n\n"; return; }
        printTableHeader();
        QNode* cur = head;
        while (cur) { printTrainRow(cur->data); cur = cur->next; }
        std::cout << '\n';
    }

    void sortByColumn(int col, bool ascending) {
        if (cnt <= 1) return;
        std::vector<Train> v;
        QNode* cur = head;
        while (cur) { v.push_back(cur->data); cur = cur->next; }
        std::sort(v.begin(), v.end(), [&](const Train& a, const Train& b) {
            bool less = false;
            switch (col) {
                case 1: less = a.number < b.number; break;
                case 2: less = a.departure < b.departure; break;
                case 3: less = a.destination < b.destination; break;
                case 4: less = timeToMinutes(a.depTime) < timeToMinutes(b.depTime); break;
                case 5: less = timeToMinutes(a.travelTime) < timeToMinutes(b.travelTime); break;
                default: less = a.number < b.number; break;
            }
            return ascending ? less : !less;
        });
        clear();
        for (const auto& t : v) addBack(t);
    }

    void filterMoscowSPb() const {
        std::cout << "Поезда, следующие из Москвы в Санкт-Петербург:\n";
        bool any = false;
        int maxMin = 0;
        QNode* cur = head;
        while (cur) {
            if (isMoscowSPb(cur->data)) {
                if (!any) { printTableHeader(); any = true; }
                printTrainRow(cur->data);
                maxMin = std::max(maxMin, timeToMinutes(cur->data.travelTime));
            }
            cur = cur->next;
        }
        if (!any) {
            std::cout << "Таких поездов нет.\n";
        } else {
            std::cout << "Максимальное время в пути: "
                      << maxMin / 60 << " ч " << maxMin % 60 << " мин\n";
        }
        std::cout << '\n';
    }

    void clear() {
        while (head) {
            QNode* tmp = head;
            head = head->next;
            delete tmp;
        }
        tail = nullptr;
        cnt = 0;
    }
};

int main() {
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
#endif

    DoublyLinkedList list;
    Queue queue;
    bool useQueue = false;
    int choice = -1;

    while (choice != 0) {
        std::cout << "=== Расписание поездов (динамические структуры) ===\n";
        std::cout << "Структура: " << (useQueue ? "Очередь" : "Двусвязный список") << "\n";
        std::cout << "1 - Сменить структуру\n";
        std::cout << "2 - Добавить поезд вручную\n";
        std::cout << "3 - Заполнить тестовыми данными\n";
        std::cout << "4 - Вывести таблицу всех поездов\n";
        std::cout << "5 - Отсортировать по столбцу\n";
        std::cout << "6 - Поезда Москва -> Санкт-Петербург и	max время в пути\n";
        std::cout << "7 - Удалить по позиции\n";
        std::cout << "8 - Изменить по позицию\n";
        std::cout << "0 - Выход\n";
        std::cout << "Ваш выбор: ";

        if (!(std::cin >> choice)) {
            std::cerr << "Ошибка ввода!\n";
            break;
        }

        switch (choice) {
            case 1:
                useQueue = !useQueue;
                std::cout << "Переключено на: " << (useQueue ? "Очередь" : "Двусвязный список") << "\n\n";
                break;
            case 2: {
                Train t;
                if (readTrain(t)) {
                    if (useQueue) queue.addBack(t);
                    else list.addBack(t);
                }
                break;
            }
            case 3: {
                auto data = testData();
                if (useQueue) { queue.clear(); for (auto& t : data) queue.addBack(t); }
                else { list.clear(); for (auto& t : data) list.addBack(t); }
                std::cout << "Заполнено " << data.size() << " поездов.\n\n";
                break;
            }
            case 4:
                if (useQueue) queue.printTable();
                else list.printTable();
                break;
            case 5: {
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
                if (useQueue) queue.sortByColumn(col, dir == 1);
                else list.sortByColumn(col, dir == 1);
                std::cout << "Отсортировано.\n\n";
                break;
            }
            case 6:
                if (useQueue) queue.filterMoscowSPb();
                else list.filterMoscowSPb();
                break;
            case 7: {
                std::cout << "Позиция для удаления: ";
                int pos;
                if (!(std::cin >> pos)) {
                    std::cerr << "Ошибка ввода!\n";
                    clearBuffer();
                    break;
                }
                if (useQueue) queue.removeMiddle(pos);
                else list.removeMiddle(pos);
                std::cout << "Удалено.\n\n";
                break;
            }
            case 8: {
                std::cout << "Позиция для изменения: ";
                int pos;
                if (!(std::cin >> pos)) {
                    std::cerr << "Ошибка ввода!\n";
                    clearBuffer();
                    break;
                }
                Train t;
                if (readTrain(t)) {
                    if (useQueue) queue.update(pos, t);
                    else list.update(pos, t);
                }
                break;
            }
            case 0:
                std::cout << "Выход.\n";
                break;
            default:
                std::cerr << "Неверный выбор!\n";
        }
    }

    return 0;
}
