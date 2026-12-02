#!/bin/bash

SRC="main.cpp"
BIN="./main.exe"

echo "Компиляция $SRC"
g++ -std=c++17 "$SRC" -o "$BIN" -finput-charset=UTF-8 -fexec-charset=UTF-8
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

run_test 1 "Нормальная ситуация" "Диагональ без нулей, сортировка первой строки по убыванию" \
    "3 3\n1 2 3\n4 5 6\n7 8 9\n" \
    0 "3 2 1"

run_test 2 "Нормальная ситуация" "Диагональ с нулём, сортировка второго столбца по убыванию" \
    "3 3\n0 2 3\n4 5 6\n7 8 9\n" \
    0 "0 8 3"

run_test 3 "Граничная ситуация" "Матрица 1x1, диагональ без нуля" \
    "1 1\n5\n" \
    0 "5"

run_test 4 "Граничная ситуация" "Матрица 2x2, диагональ без нулей" \
    "2 2\n3 1\n4 2\n" \
    0 "3 1"

run_test 5 "Исключительная ситуация" "Некорректное количество строк n=0" \
    "0\n" \
    1 "некорректное количество строк"

run_test 6 "Исключительная ситуация" "Нечисловой ввод размера" \
    "abc\n" \
    1 "некорректное количество строк"

echo ""
echo "Итог: пройдено $PASS тестов из $TOTAL"
