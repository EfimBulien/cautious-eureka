#!/bin/bash

SRC="main.cpp"
OS="$(uname -s)"

if [[ "$OS" == MINGW* || "$OS" == MSYS* || "$OS" == CYGWIN* ]]; then
    # Windows (Git Bash / MSYS2 / Cygwin) — кросс-компиляция в .exe
    BIN="./main.exe"
    if command -v x86_64-w64-mingw32-g++ >/dev/null 2>&1; then
        CXX="x86_64-w64-mingw32-g++"
        CXXFLAGS=(-std=c++17 -finput-charset=UTF-8 -fexec-charset=UTF-8)
    elif command -v clang++ >/dev/null 2>&1; then
        CXX="clang++"
        CXXFLAGS=(-std=c++17 -finput-charset=UTF-8 -fexec-charset=UTF-8 -target x86_64-w64-mingw32)
    else
        echo "Компилятор C++ для Windows не найден! Установите mingw-w64 (x86_64-w64-mingw32-g++) или используйте clang++."
        exit 1
    fi
elif command -v clang++ >/dev/null 2>&1; then
    CXX="clang++"
    if [ "$OS" = "Darwin" ]; then
        CXXFLAGS=(-std=c++17)
    else
        CXXFLAGS=(-std=c++17 -finput-charset=UTF-8 -fexec-charset=UTF-8)
    fi
    BIN="./main"
elif command -v g++ >/dev/null 2>&1; then
    CXX="g++"
    CXXFLAGS=(-std=c++17 -finput-charset=UTF-8 -fexec-charset=UTF-8)
    BIN="./main"
else
    echo "Компилятор C++ не найден!"
    exit 1
fi

echo "Компиляция $SRC (компилятор: $CXX, ОС: $OS)"

"$CXX" "${CXXFLAGS[@]}" "$SRC" -o "$BIN"
if [ $? -ne 0 ]; then
    echo "Ошибка компиляции!"
    exit 1
fi
echo "Компиляция успешна."
echo ""

PASS=0
TOTAL=0

run_test() {
    local num="$1"
    local type="$2"
    local desc="$3"
    local input="$4"
    local expected_exit="$5"
    local expected_substr="$6"

    TOTAL=$((TOTAL + 1))

    output=$(printf "%b" "$input" | "$BIN" 2>&1)
    exit_code=$?

    if [ "$exit_code" -eq "$expected_exit" ] && [[ "$output" == *"$expected_substr"* ]]; then
        status="ПРОЙДЕН"
        PASS=$((PASS + 1))
    else
        status="ПРОВАЛЕН (код: $exit_code)"
    fi

    echo "Тест №$num [$type] $desc - $status"
    if [[ "$status" == ПРОВАЛЕН* ]]; then
        echo "  Ожидалось (фрагмент): $expected_substr"
        echo "  Фактический вывод:"
        echo "$output" | sed 's/^/    /'
    fi
}

echo "Протокол тестирования программы:"

run_test 1 "Нормальная ситуация" "Заполнение тестовыми данными в список и вывод таблицы" \
    "3\n4\n0\n" \
    0 "Заполнено 11 поездов"

run_test 2 "Нормальная ситуация" "Фильтр Москва -> Санкт-Петербург (список)" \
    "3\n6\n0\n" \
    0 "Максимальное время в пути"

run_test 3 "Нормальная ситуация" "Переключение на очередь и фильтр" \
    "1\n3\n6\n0\n" \
    0 "Переключено на: Очередь"

run_test 4 "Граничная ситуация" "Удаление с пустого списка (позиция 0)" \
    "7\n0\n0\n" \
    0 "Удалено."

run_test 5 "Исключительная ситуация" "Неверный пункт меню" \
    "9\n0\n" \
    0 "Неверный выбор!"

run_test 6 "Исключительная ситуация" "Нечисловой ввод пункта меню" \
    "abc\n0\n" \
    0 "Ошибка ввода!"

echo ""
echo "Итог: пройдено $PASS тестов из $TOTAL"
