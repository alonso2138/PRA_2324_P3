#ifndef HASHTABLE_H
#define HASHTABLE_H

#include <ostream>
#include <stdexcept>
#include "Dict.h"
#include "TableEntry.h"

#include "listLinked/ListLinked.h"

template <typename V>
class HashTable: public Dict<V> {
    public:
        HashTable(int size);
        ~HashTable();
        int capacity();
        friend std::ostream& operator<<(std::ostream &out, const HashTable<V> &th);
        friend std::ostream& operator<<(std::ostream &out, const HashTable<V> &th);

    private:
        int n;
        int max;
        ListLinked<TableEntry<V>>* table;
        int h(std::string key);
};

#endif