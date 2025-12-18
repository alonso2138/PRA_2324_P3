#ifndef BSTREE_H
#define BSTREE_H

#include <ostream>
#include <stdexcept>
#include "BSNode.h"

template <typename T> 
class BSTree {
    private:
        void delete_cascade(BSNode<T>* n);
        BSNode<T>* remove_max(BSNode<T>* n);
        T max(BSNode<T>* n) const;
        BSNode<T>* remove(BSNode<T>* n, T e);
        void print_inorder(std::ostream &out, BSNode<T>* n) const;
        BSNode<T>* insert(BSNode<T>* n, T e);

    public:
        ~BSTree();
        void remove(T e);
        void insert(T e);
        friend std::ostream& operator<<(std::ostream &out, const BSTree<T> &bst);
};

#endif