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

run_test 1 "Нормальная ситуация" "Смешанный массив, порядок сохранён" \
    "8\n-5 3 0 -2 8 -1 0 6\n" \
    0 "Преобразованный массив: 3 0 8 0 6 -5 -2 -1"

run_test 2 "Нормальная ситуация" "Все отрицательные, порядок сохранён" \
    "3\n-3 -1 -7\n" \
    0 "Преобразованный массив: -3 -1 -7"

run_test 3 "Нормальная ситуация" "Устойчивость: ловит неустойчивое разделение" \
    "4\n-1 -2 3 4\n" \
    0 "Преобразованный массив: 3 4 -1 -2"

run_test 4 "Граничная ситуация" "Минимальный размер n=1, ноль" \
    "1\n0\n" \
    0 "Преобразованный массив: 0"

run_test 5 "Граничная ситуация" "Нули в положительной группе + границы int" \
    "5\n-2147483648 0 2147483647 -1 0\n" \
    0 "Преобразованный массив: 0 2147483647 0 -2147483648 -1"

run_test 6 "Исключительная ситуация" "Размер массива 0" \
    "0\n" \
    1 "Некорректный размер массива!"

run_test 7 "Исключительная ситуация" "Нечисловой размер" \
    "abc\n" \
    1 "Некорректный размер массива!"

run_test 8 "Исключительная ситуация" "Нечисловой элемент массива" \
    "3\n1 abc 3\n" \
    1 "Ошибка ввода!"

echo ""
echo "Итог: пройдено $PASS тестов из $TOTAL"