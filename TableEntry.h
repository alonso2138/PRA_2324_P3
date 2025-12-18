#ifndef TABLEENTRY_H
#define TABLEENTRY_H

#include <string>
#include <ostream>

template <typename V> 

class TableEntry {
    public:
    std::string key;
    V value;
    TableEntry();
    TableEntry(std::string key);
    TableEntry(std::string key, V value);
    friend bool operator==(const TableEntry<V> &te1, const TableEntry<V> &te2);
    friend bool operator!=(const TableEntry<V> &te1, const TableEntry<V> &te2);
    friend std::ostream& operator<<(std::ostream &out, const TableEntry<V> &te);

};

#endif