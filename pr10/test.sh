#!/bin/bash

SRC="ip_finder.cpp"
OS="$(uname -s)"

if [[ "$OS" == MINGW* || "$OS" == MSYS* || "$OS" == CYGWIN* ]]; then
    # Windows (Git Bash / MSYS2 / Cygwin) — кросс-компиляция в .exe
    BIN="./ip_finder.exe"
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
elif [ "$OS" = "Darwin" ]; then
    CXX="clang++"
    CXXFLAGS=(-std=c++17)
    BIN="./ip_finder"
else
    CXX="g++"
    CXXFLAGS=(-std=c++17 -finput-charset=UTF-8 -fexec-charset=UTF-8)
    BIN="./ip_finder"
fi

echo "Компиляция $SRC (компилятор: $CXX, ОС: $OS)"

"$CXX" "${CXXFLAGS[@]}" "$SRC" -o "$BIN"
if [ $? -ne 0 ]; then
    echo "Ошибка компиляции!"
    exit 1
fi
echo "Компиляция успешна."
echo ""

TEST_FILE="temp_ips.txt"
printf "Server 1: 10.0.0.1\nGateway: 192.168.0.1\n" > "$TEST_FILE"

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

run_test 1 "Нормальная ситуация" "Два валидных IP в тексте" \
    "1\nХост 192.168.1.1 и DNS 8.8.8.8 доступны\n\n" \
    0 "Всего найдено: 2 IP-адрес(ов)"

run_test 2 "Нормальная ситуация" "Один валидный IP" \
    "1\n172.16.254.1\n\n" \
    0 "Всего найдено: 1 IP-адрес(ов)"

run_test 3 "Нормальная ситуация" "Чтение IP из файла" \
    "2\n$TEST_FILE\n" \
    0 "Всего найдено: 2 IP-адрес(ов)"

run_test 4 "Граничная ситуация" "Граничные октеты 0.0.0.0 и 255.255.255.255" \
    "1\n0.0.0.0 и 255.255.255.255\n\n" \
    0 "Всего найдено: 2 IP-адрес(ов)"

run_test 5 "Граничная ситуация" "Текст без валидных IP (256.1.1.1, 192.168.1.999)" \
    "1\nНеверные адреса: 256.1.1.1 и 192.168.1.999, просто текст\n\n" \
    0 "IP-адреса не найдены."

run_test 6 "Исключительная ситуация" "Пустой ввод с клавиатуры" \
    "1\n\n" \
    0 "IP-адреса не найдены."

run_test 7 "Исключительная ситуация" "Неверный пункт меню (9)" \
    "9\n" \
    1 "Неверный выбор!"

run_test 8 "Исключительная ситуация" "Несуществующий файл" \
    "2\nno_such_file_12345.txt\n" \
    1 "Ошибка: Не удалось открыть файл: no_such_file_12345.txt"

rm -f "$TEST_FILE"

echo ""
echo "Итог: пройдено $PASS тестов из $TOTAL"
