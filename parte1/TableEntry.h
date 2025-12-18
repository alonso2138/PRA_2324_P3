#ifndef TABLEENTRY_H
#define TABLEENTRY_H

#include <string>
#include <ostream>
#include <utility>

template <typename V>
class TableEntry;

template <typename V>
bool operator==(const TableEntry<V> &te1, const TableEntry<V> &te2);

template <typename V>
bool operator!=(const TableEntry<V> &te1, const TableEntry<V> &te2);

template <typename V>
bool operator<(const TableEntry<V> &te1, const TableEntry<V> &te2);

template <typename V>
bool operator>(const TableEntry<V> &te1, const TableEntry<V> &te2);

template <typename V>
std::ostream &operator<<(std::ostream &out, const TableEntry<V> &te);

template <typename V>
class TableEntry {
    public:
    std::string key;
    V value;

    TableEntry() : key(), value() {}

    explicit TableEntry(std::string key) : key(std::move(key)), value() {}

    TableEntry(std::string key, V value) : key(std::move(key)), value(std::move(value)) {}

    friend bool operator== <>(const TableEntry<V> &te1, const TableEntry<V> &te2);
    friend bool operator!= <>(const TableEntry<V> &te1, const TableEntry<V> &te2);
    friend bool operator< <>(const TableEntry<V> &te1, const TableEntry<V> &te2);
    friend bool operator> <>(const TableEntry<V> &te1, const TableEntry<V> &te2);
    friend std::ostream &operator<< <>(std::ostream &out, const TableEntry<V> &te);

};

template <typename V>
bool operator==(const TableEntry<V> &te1, const TableEntry<V> &te2) {
    return te1.key == te2.key;
}

template <typename V>
bool operator!=(const TableEntry<V> &te1, const TableEntry<V> &te2) {
    return !(te1 == te2);
}

template <typename V>
bool operator<(const TableEntry<V> &te1, const TableEntry<V> &te2) {
    return te1.key < te2.key;
}

template <typename V>
bool operator>(const TableEntry<V> &te1, const TableEntry<V> &te2) {
    return te1.key > te2.key;
}

template <typename V>
std::ostream &operator<<(std::ostream &out, const TableEntry<V> &te) {
    out << "('" << te.key << "' => " << te.value << ")";
    return out;
}

#endif
