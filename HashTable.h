#ifndef HASHTABLE_H
#define HASHTABLE_H

#include <ostream>
#include <stdexcept>
#include <string>
#include <utility>
#include "Dict.h"
#include "TableEntry.h"

#include "listLinked/ListLinked.h"

template <typename V>
class HashTable;

template <typename V>
std::ostream &operator<<(std::ostream &out, const HashTable<V> &th);

template <typename V>
class HashTable: public Dict<V> {
    public:
        explicit HashTable(int size);
        ~HashTable() override;

        int capacity();
        int entries() override;
        void insert(std::string key, V value) override;
        V search(std::string key) override;
        V remove(std::string key) override;

        V operator[](const std::string &key) { return this->search(key); }
        friend std::ostream &operator<< <>(std::ostream &out, const HashTable<V> &th);

    private:
        int n;
        int max;
        ListLinked<TableEntry<V>>* table; // array of buckets (size = max)
        int h(std::string key);
};

template <typename V>
HashTable<V>::HashTable(int size) : n(0), max(size), table(nullptr) {
    if (size <= 0) {
        throw std::runtime_error("HashTable size must be positive");
    }
    table = new ListLinked<TableEntry<V>>[max];
}

template <typename V>
HashTable<V>::~HashTable() {
    delete[] table;
    table = nullptr;
    n = 0;
    max = 0;
}

template <typename V>
int HashTable<V>::capacity() {
    return max;
}

template <typename V>
int HashTable<V>::entries() {
    return n;
}

template <typename V>
int HashTable<V>::h(std::string key) {
    // Simple hash: polynomial rolling mod max
    unsigned long long hash = 0;
    for (unsigned char c : key) {
        hash = hash * 131ULL + static_cast<unsigned long long>(c);
    }
    return static_cast<int>(hash % static_cast<unsigned long long>(max));
}

template <typename V>
void HashTable<V>::insert(std::string key, V value) {
    int idx = h(key);
    ListLinked<TableEntry<V>>& bucket = table[idx];

    for (int i = 0; i < bucket.size(); ++i) {
        if (bucket.get(i).key == key) {
            throw std::runtime_error("Key already exists");
        }
    }

    bucket.append(TableEntry<V>(std::move(key), std::move(value)));
    ++n;
}

template <typename V>
V HashTable<V>::search(std::string key) {
    int idx = h(key);
    ListLinked<TableEntry<V>>& bucket = table[idx];

    for (int i = 0; i < bucket.size(); ++i) {
        TableEntry<V> entry = bucket.get(i);
        if (entry.key == key) {
            return entry.value;
        }
    }
    throw std::runtime_error("Key not found");
}

template <typename V>
V HashTable<V>::remove(std::string key) {
    int idx = h(key);
    ListLinked<TableEntry<V>>& bucket = table[idx];

    for (int i = 0; i < bucket.size(); ++i) {
        TableEntry<V> entry = bucket.get(i);
        if (entry.key == key) {
            TableEntry<V> removed = bucket.remove(i);
            --n;
            return removed.value;
        }
    }
    throw std::runtime_error("Key not found");
}

template <typename V>
std::ostream &operator<<(std::ostream &out, const HashTable<V> &th) {
    out << "{capacity=" << th.max << ", entries=" << th.n << ", buckets=[";
    for (int i = 0; i < th.max; ++i) {
        out << th.table[i];
        if (i + 1 < th.max) {
            out << ", ";
        }
    }
    out << "]}";
    return out;
}

#endif
