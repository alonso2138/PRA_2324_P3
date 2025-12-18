#ifndef BSTREEDICT_H
#define BSTREEDICT_H

#include <ostream>
#include <string>
#include <utility>

#include "Dict.h"
#include "BSTree.h"
#include "TableEntry.h"

template <typename V>
class BSTreeDict;

template <typename V>
std::ostream& operator<<(std::ostream &out, const BSTreeDict<V> &bs);

template <typename V>
class BSTreeDict: public Dict<V> {
    private:
        BSTree<TableEntry<V>>* tree;

    public:
        BSTreeDict() : tree(new BSTree<TableEntry<V>>()) {}

        BSTreeDict(const BSTreeDict<V>& other) : tree(new BSTree<TableEntry<V>>(*other.tree)) {}

        BSTreeDict(BSTreeDict<V>&& other) noexcept : tree(other.tree) {
            other.tree = nullptr;
        }

        BSTreeDict<V>& operator=(const BSTreeDict<V>& other) {
            if (this == &other) {
                return *this;
            }
            delete tree;
            tree = new BSTree<TableEntry<V>>(*other.tree);
            return *this;
        }

        BSTreeDict<V>& operator=(BSTreeDict<V>&& other) noexcept {
            if (this == &other) {
                return *this;
            }
            delete tree;
            tree = other.tree;
            other.tree = nullptr;
            return *this;
        }

        ~BSTreeDict() override {
            delete tree;
            tree = nullptr;
        }

        int entries() override {
            return tree->size();
        }

        void insert(std::string key, V value) override {
            tree->insert(TableEntry<V>(std::move(key), std::move(value)));
        }

        V search(std::string key) override {
            TableEntry<V> probe(std::move(key));
            return tree->search(probe).value;
        }

        V remove(std::string key) override {
            TableEntry<V> probe(std::move(key));
            V value = tree->search(probe).value;
            tree->remove(probe);
            return value;
        }

        V operator[](std::string key) { return this->search(std::move(key)); }

        friend std::ostream& operator<< <>(std::ostream &out, const BSTreeDict<V> &bs);
};

template <typename V>
std::ostream& operator<<(std::ostream &out, const BSTreeDict<V> &bs) {
    if (bs.tree != nullptr) {
        out << *bs.tree;
    }
    return out;
}

#endif

