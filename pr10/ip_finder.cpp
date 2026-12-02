#include <iostream>
#include <fstream>
#include <string>
#include <regex>
#include <vector>
#ifdef _WIN32
    #include <windows.h>
#endif

std::vector<std::string> findIPAddresses(const std::string& text) {
    std::regex ipPattern(R"(\b(?:(?:25[0-5]|2[0-4]\d|[01]?\d\d?)\.){3}(?:25[0-5]|2[0-4]\d|[01]?\d\d?)\b)");

    std::vector<std::string> ipAddresses;
    std::sregex_iterator iter(text.begin(), text.end(), ipPattern);
    std::sregex_iterator end;
    
    while (iter != end) {
        ipAddresses.push_back((*iter)[0].str());
        ++iter;
    }
    
    return ipAddresses;
}

std::string inputFromKeyboard() {
    std::cout << "Введите текст (для завершения введите пустую строку):" << std::endl;
    std::string text, line;
    
    while (std::getline(std::cin, line)) {
        if (line.empty()) {
            break;
        }
        text += line + "\n";
    }
    
    return text;
}

std::string inputFromFile(const std::string& filename) {
    std::ifstream file(filename);
    if (!file.is_open()) {
        throw std::runtime_error("Не удалось открыть файл: " + filename);
    }
    
    std::string text, line;
    while (std::getline(file, line)) {
        text += line + "\n";
    }
    
    file.close();
    return text;
}

int main() {
    #ifdef _WIN32
        SetConsoleOutputCP(CP_UTF8);
        SetConsoleCP(CP_UTF8);  
    #endif  

    try {
        int choice;
        std::string text;
        
        std::cout << "Выберите способ ввода текста:" << std::endl;
        std::cout << "1 - С клавиатуры" << std::endl;
        std::cout << "2 - Из файла" << std::endl;
        std::cout << "Ваш выбор: ";
        std::cin >> choice;
        std::cin.ignore(); // очистка буфера ввода
        
        switch (choice) {
            case 1:
                text = inputFromKeyboard();
                break;
            case 2: {
                std::string filename;
                std::cout << "Введите имя файла: ";
                std::getline(std::cin, filename);
                text = inputFromFile(filename);
                break;
            }
            default:
                std::cerr << "Неверный выбор!" << std::endl;
                return 1;
        }
        
        std::cout << "\nВведенный текст" << std::endl;
        std::cout << text << std::endl;
        std::vector<std::string> ipAddresses = findIPAddresses(text);
        
        std::cout << "\nНайденные IP-адреса" << std::endl;
        if (ipAddresses.empty()) {
            std::cout << "IP-адреса не найдены." << std::endl;
        } else {
            for (const auto& ip : ipAddresses) {
                std::cout << ip << std::endl;
            }
            std::cout << "\nВсего найдено: " << ipAddresses.size() << " IP-адрес(ов)" << std::endl;
        }
        
    } catch (const std::exception& e) {
        std::cerr << "Ошибка: " << e.what() << std::endl;
        return 1;
    }
    
    return 0;
}
