#include "list.h"
#include <iostream>
#include <fstream>
#include <cstdlib>
#include <ctime>
#include <stdexcept>
#include <cctype>
#include <string>

// ---------------------- Node ----------------------
Node::Node(const std::string& n, int r)
    : name(n), rating(r), prev(nullptr), next(nullptr) {}

// ---------------------- CircularList ----------------------
CircularList::CircularList()
    : head(nullptr), tail(nullptr), current(nullptr), size(0) {}

CircularList::~CircularList() {
    if (head == nullptr) return;
    Node* cur = head;
    do {
        Node* nextNode = cur->next;
        delete cur;
        cur = nextNode;
    } while (cur != head);
    head = tail = current = nullptr;
    size = 0;
}

void CircularList::add(const std::string& name) {
    Node* newNode = new Node(name, 0);
    if (head == nullptr) {
        head = tail = newNode;
        head->next = head;
        head->prev = head;
        current = head;
    } else {
        tail->next = newNode;
        newNode->prev = tail;
        newNode->next = head;
        head->prev = newNode;
        tail = newNode;
    }
    ++size;
}

Node* CircularList::moveRelative(Node* start, int steps, int direction) {
    if (steps == 0) return start;
    Node* cur = start;
    for (int i = 0; i < steps; ++i) {
        cur = (direction == 1) ? cur->next : cur->prev;
    }
    return cur;
}

Node* CircularList::getCurrent() const { return current; }
void CircularList::setCurrent(Node* node) { current = node; }

std::vector<Node*> CircularList::getAllNodes() const {
    std::vector<Node*> result;
    if (head == nullptr) return result;
    Node* cur = head;
    do {
        result.push_back(cur);
        cur = cur->next;
    } while (cur != head);
    return result;
}

int CircularList::getSize() const { return size; }

// ---------------------- Игровая логика ----------------------
void runGame() {
    try {
        std::srand(static_cast<unsigned>(std::time(nullptr)));

        // ---------- 1. Загрузка учеников из файла ----------
        std::ifstream infile("students.txt");
        if (!infile.is_open()) {
            throw std::runtime_error("Не удалось открыть файл students.txt");
        }

        CircularList list;
        std::string line;
        while (std::getline(infile, line)) {
            size_t start = line.find_first_not_of(" \t\r\n");
            if (start == std::string::npos) continue;
            size_t end = line.find_last_not_of(" \t\r\n");
            line = line.substr(start, end - start + 1);
            if (!line.empty()) {
                list.add(line);
            }
        }
        infile.close();

        if (list.getSize() == 0) {
            throw std::runtime_error("Файл не содержит учеников (после удаления пустых строк)");
        }

        // ---------- 2. Ввод количества раундов с повторными попытками ----------
        int rounds = 0;
        while (true) {
            try {
                std::string input;
                std::cout << "Введите количество раундов (целое положительное число): ";
                std::getline(std::cin, input);

                bool valid = !input.empty();
                for (char c : input) {
                    if (!std::isdigit(static_cast<unsigned char>(c))) {
                        valid = false;
                        break;
                    }
                }
                if (!valid) {
                    throw std::runtime_error("Некорректный ввод. Попробуйте снова.");
                }
                rounds = std::stoi(input);
                if (rounds <= 0) {
                    throw std::runtime_error("Некорректный ввод. Попробуйте снова.");
                }
                break; // успешный ввод, выходим из цикла
            }
            catch (const std::exception& e) {
                std::cerr << "Ошибка: " << e.what() << std::endl;
                // продолжаем цикл – запрашиваем снова
            }
        }

        // ---------- 3. Игровой цикл ----------
        std::cout << "\n=== ПРОТОКОЛ ИГРЫ ===\n";
        for (int i = 0; i < rounds; ++i) {
            int N;
            do {
                N = std::rand() % 21 - 10;
            } while (N == 0);

            int direction = (N > 0) ? 1 : -1;
            int steps = (N > 0 ? N : -N) - 1;

            Node* target = list.moveRelative(list.getCurrent(), steps, direction);
            target->rating++;

            std::cout << "Раунд " << i+1 << ": число = " << N
                      << ", ученик = " << target->name
                      << ", рейтинг = " << target->rating << std::endl;

            if (N > 0)
                list.setCurrent(target->next);
            else
                list.setCurrent(target->prev);
        }

        // ---------- 4. Сортировка и вывод ----------
        std::vector<Node*> nodes = list.getAllNodes();
        bool swapped;
        do {
            swapped = false;
            for (std::size_t i = 0; i < nodes.size() - 1; ++i) {
                if (nodes[i]->rating < nodes[i+1]->rating) {
                    std::swap(nodes[i], nodes[i+1]);
                    swapped = true;
                }
            }
        } while (swapped);

        std::cout << "\n=== РЕЙТИНГ УЧЕНИКОВ ===\n";
        for (std::size_t i = 0; i < nodes.size(); ++i) {
            std::cout << nodes[i]->name << " (" << nodes[i]->rating << ")" << std::endl;
        }
    }
    catch (const std::exception& e) {
        std::cerr << "Ошибка: " << e.what() << std::endl;
        if (std::cin.fail()) {
            std::cin.clear();
            std::cin.ignore(10000, '\n');
        }
    }
}