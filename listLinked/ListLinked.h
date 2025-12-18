#ifndef LISTLINKED_H
#define LISTLINKED_H

#include <ostream>
#include <stdexcept>

#include "List.h"
#include "Node.h"

template <typename T>
class ListLinked : public List<T> {
private:
    Node<T>* first;
    int n;

public:
    ListLinked() : first(nullptr), n(0) {}

    ~ListLinked() override {
        while (first != nullptr) {
            Node<T>* next = first->pNext;
            delete first;
            first = next;
        }
        n = 0;
    }

    T operator[](int pos) override { return get(pos); }

    void insert(int pos, T e) override {
        if (pos < 0 || pos > n) {
            throw std::out_of_range("Posicion fuera de rango");
        }

        if (pos == 0) {
            first = new Node<T>(e, first);
            ++n;
            return;
        }

        Node<T>* prev = first;
        for (int i = 1; i < pos; ++i) {
            prev = prev->pNext;
        }
        prev->pNext = new Node<T>(e, prev->pNext);
        ++n;
    }

    void append(T e) override { insert(n, e); }

    void prepend(T e) override { insert(0, e); }

    T remove(int pos) override {
        if (pos < 0 || pos >= n) {
            throw std::out_of_range("Posicion fuera de rango");
        }

        Node<T>* toDelete = nullptr;
        T removedValue{};

        if (pos == 0) {
            toDelete = first;
            removedValue = first->info;
            first = first->pNext;
        } else {
            Node<T>* prev = first;
            for (int i = 1; i < pos; ++i) {
                prev = prev->pNext;
            }
            toDelete = prev->pNext;
            removedValue = toDelete->info;
            prev->pNext = toDelete->pNext;
        }

        delete toDelete;
        --n;
        return removedValue;
    }

    T get(int pos) override {
        if (pos < 0 || pos >= n) {
            throw std::out_of_range("Posicion fuera de rango");
        }
        Node<T>* current = first;
        for (int i = 0; i < pos; ++i) {
            current = current->pNext;
        }
        return current->info;
    }

    int search(T e) override {
        Node<T>* current = first;
        int i = 0;
        while (current != nullptr) {
            if (current->info == e) {
                return i;
            }
            current = current->pNext;
            ++i;
        }
        return -1;
    }

    bool empty() override { return n == 0; }

    int size() override { return n; }

    template <typename U>
    friend std::ostream& operator<<(std::ostream& out, const ListLinked<U>& list);
};

template <typename U>
std::ostream& operator<<(std::ostream& out, const ListLinked<U>& list) {
    out << "[";
    Node<U>* current = list.first;
    while (current != nullptr) {
        out << current->info;
        current = current->pNext;
        if (current != nullptr) {
            out << ", ";
        }
    }
    out << "]";
    return out;
}

#endif
