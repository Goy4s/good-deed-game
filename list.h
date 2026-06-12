#ifndef LIST_H
#define LIST_H

#include <string>
#include <vector>

// Класс узла двусвязного списка (один ученик)
class Node {
public:
    std::string name;   // фамилия ученика
    int rating;         // количество добрых дел (рейтинг)
    Node* prev;         // указатель на предыдущего в круге
    Node* next;         // указатель на следующего в круге

    Node(const std::string& n, int r);
};

// Класс циклического двусвязного списка
class CircularList {
private:
    Node* head;         // первый ученик (начало обхода)
    Node* tail;         // последний ученик (его next указывает на head)
    Node* current;      // текущий ученик, с которого начинается отсчёт в следующем раунде
    int size;           // общее количество учеников

public:
    CircularList();
    ~CircularList();

    // Запрещаем копирование, чтобы избежать двойного удаления памяти
    CircularList(const CircularList&) = delete;
    CircularList& operator=(const CircularList&) = delete;

    void add(const std::string& name);                // добавить ученика в конец круга
    Node* moveRelative(Node* start, int steps, int direction); // перемещение по кругу
    Node* getCurrent() const;
    void setCurrent(Node* node);
    std::vector<Node*> getAllNodes() const;          // собрать все узлы в вектор (для сортировки)
    int getSize() const;
};

// Главная функция игры (вся логика)
void runGame();

#endif