#include "list.h"
#include <iostream>
#include <stdexcept>
#include <cctype>
#include <string>

int main() {
    int choice = 0;
    while (true) {
        try {
            std::cout << "\n===== МЕНЮ =====" << std::endl;
            std::cout << "1. Начать игру" << std::endl;
            std::cout << "2. Выйти" << std::endl;
            std::cout << "Ваш выбор: ";

            // Убрали std::cin.ignore() – он не нужен, так как мы везде используем getline
            std::string input;
            std::getline(std::cin, input);

            if (input.empty()) {
                throw std::runtime_error("Некорректный ввод (пустая строка)");
            }
            // Проверяем, что все символы – цифры
            for (char c : input) {
                if (!std::isdigit(static_cast<unsigned char>(c))) {
                    throw std::runtime_error("Некорректный ввод (нужно число 1 или 2)");
                }
            }
            choice = std::stoi(input);
            if (choice == 1) {
                runGame();
            } else if (choice == 2) {
                std::cout << "До свидания!" << std::endl;
                break;
            } else {
                throw std::runtime_error("Нет такого пункта. Введите 1 или 2.");
            }
        }
        catch (const std::exception& e) {
            std::cerr << "Ошибка: " << e.what() << std::endl;
            // Буфер очищать не нужно – getline уже считал строку целиком
        }
    }
    return 0;
}