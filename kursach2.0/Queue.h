#pragma once

#include <iostream>
#include <functional>
#include <stdexcept>
#include <string>
#include <memory>

using namespace std;

enum class SortMode { TITLE, YEAR, DIRECTOR, DURATION, RATING, GENRE };

// ==================== Шаблон односвязной очереди ====================
template <typename T>
class Queue {
private:
    struct Node {
        T data;
        Node* next;
        Node(T value) : data(value), next(nullptr) {}
    };

    Node* head;
    Node* tail;

public:
    Queue();
    ~Queue();
    Queue(const Queue& other);
    Queue& operator=(const Queue& other);

    void enqueue(T value);
    bool dequeue();
    void print() const;
    bool isEmpty() const;
    int size() const;
    T front() const;

    // Итератор
    class Iterator {
    private:
        Node* current;
    public:
        Iterator(Node* node);
        bool operator!=(const Iterator& other) const;
        Iterator& operator++();
        T& operator*() const;
    };

    Iterator begin() const;
    Iterator end() const;

    bool removeAt(int index);
    T get(int index) const;

    template<typename Func>
    Queue<T> find(Func predicate) const;

    void sort(SortMode mode, bool ascending = true);
    void clear();
};

// Реализация шаблонного класса (в заголовочном файле)
template <typename T>
Queue<T>::Queue() : head(nullptr), tail(nullptr) {}

template <typename T>
Queue<T>::~Queue() {
    clear();
}

template <typename T>
Queue<T>::Queue(const Queue& other) : head(nullptr), tail(nullptr) {
    Node* cur = other.head;
    while (cur) {
        enqueue(cur->data);
        cur = cur->next;
    }
}

template <typename T>
Queue<T>& Queue<T>::operator=(const Queue& other) {
    if (this != &other) {
        clear();
        Node* cur = other.head;
        while (cur) {
            enqueue(cur->data);
            cur = cur->next;
        }
    }
    return *this;
}

template <typename T>
void Queue<T>::enqueue(T value) {
    Node* node = new Node(value);
    if (!tail) {
        head = tail = node;
    }
    else {
        tail->next = node;
        tail = node;
    }
}

template <typename T>
bool Queue<T>::dequeue() {
    if (!head) return false;
    Node* tmp = head;
    head = head->next;
    if (!head) tail = nullptr;
    delete tmp;
    return true;
}

template <typename T>
void Queue<T>::print() const {
    if (!head) {
        cout << "Очередь пуста\n";
        return;
    }
    Node* cur = head;
    int counter = 1;
    while (cur) {
        cout << counter << ". " << cur->data << endl;
        cur = cur->next;
        counter++;
    }
}

template <typename T>
bool Queue<T>::isEmpty() const {
    return head == nullptr;
}

template <typename T>
int Queue<T>::size() const {
    int count = 0;
    Node* cur = head;
    while (cur) {
        count++;
        cur = cur->next;
    }
    return count;
}

template <typename T>
T Queue<T>::front() const {
    if (!head) throw runtime_error("Queue is empty");
    return head->data;
}

// Реализация итератора
template <typename T>
Queue<T>::Iterator::Iterator(Node* node) : current(node) {}

template <typename T>
bool Queue<T>::Iterator::operator!=(const Iterator& other) const {
    return current != other.current;
}

template <typename T>
typename Queue<T>::Iterator& Queue<T>::Iterator::operator++() {
    if (current) current = current->next;
    return *this;
}

template <typename T>
T& Queue<T>::Iterator::operator*() const {
    return current->data;
}

template <typename T>
typename Queue<T>::Iterator Queue<T>::begin() const {
    return Iterator(head);
}

template <typename T>
typename Queue<T>::Iterator Queue<T>::end() const {
    return Iterator(nullptr);
}

template <typename T>
bool Queue<T>::removeAt(int index) {
    if (index < 0 || index >= size() || !head) return false;

    if (index == 0) {
        return dequeue();
    }

    Node* prev = nullptr;
    Node* cur = head;
    int count = 0;

    while (cur && count < index) {
        prev = cur;
        cur = cur->next;
        count++;
    }

    if (!cur) return false;

    if (cur == tail) {
        tail = prev;
    }

    prev->next = cur->next;
    delete cur;
    return true;
}

template <typename T>
T Queue<T>::get(int index) const {
    if (index < 0 || index >= size()) throw out_of_range("Index out of range");

    Node* cur = head;
    int count = 0;

    while (cur && count < index) {
        cur = cur->next;
        count++;
    }

    return cur->data;
}

template <typename T>
template<typename Func>
Queue<T> Queue<T>::find(Func predicate) const {
    Queue<T> result;
    Node* cur = head;

    while (cur) {
        if (predicate(cur->data)) {
            result.enqueue(cur->data);
        }
        cur = cur->next;
    }

    return result;
}

// Базовая реализация сортировки (буде переопределена для конкретных типов)
template <typename T>
void Queue<T>::sort(SortMode mode, bool ascending) {
    if (!head || !head->next) return;

    // Базовая реализация пузырьковой сортировки
    bool swapped;
    do {
        swapped = false;
        Node* cur = head;

        while (cur->next) {
            // По умолчанию используем оператор <
            bool shouldSwap = ascending ?
                (cur->data > cur->next->data) :
                (cur->data < cur->next->data);

            if (shouldSwap) {
                swap(cur->data, cur->next->data);
                swapped = true;
            }

            cur = cur->next;
        }
    } while (swapped);
}

template <typename T>
void Queue<T>::clear() {
    while (head) {
        dequeue();
    }
}
