#ifndef BSTREE_H
#define BSTREE_H

#include <ostream>
#include <stdexcept>
#include <utility>
#include "BSNode.h"

template <typename T>
class BSTree;

template <typename T>
std::ostream& operator<<(std::ostream &out, const BSTree<T> &bst);

template <typename T> 
class BSTree {
    private:
        BSNode<T>* root;
        int n;

        void delete_cascade(BSNode<T>* n);
        BSNode<T>* remove_max(BSNode<T>* n);
        T max(BSNode<T>* n) const;
        BSNode<T>* remove(BSNode<T>* n, T e);
        void print_inorder(std::ostream &out, BSNode<T>* n) const;
        BSNode<T>* insert(BSNode<T>* n, T e);

        static BSNode<T>* clone(const BSNode<T>* n);

    public:
        BSTree();
        BSTree(const BSTree<T>& other);
        BSTree(BSTree<T>&& other) noexcept;
        BSTree<T>& operator=(const BSTree<T>& other);
        BSTree<T>& operator=(BSTree<T>&& other) noexcept;
        ~BSTree();
        int size() const;
        T search(T e) const;
        void remove(T e);
        void insert(T e);
        friend std::ostream& operator<< <>(std::ostream &out, const BSTree<T> &bst);
};

template <typename T>
BSTree<T>::BSTree() : root(nullptr), n(0) {}

template <typename T>
BSNode<T>* BSTree<T>::clone(const BSNode<T>* node) {
    if (node == nullptr) {
        return nullptr;
    }
    return new BSNode<T>(node->elem, clone(node->left), clone(node->right));
}

template <typename T>
BSTree<T>::BSTree(const BSTree<T>& other) : root(clone(other.root)), n(other.n) {}

template <typename T>
BSTree<T>::BSTree(BSTree<T>&& other) noexcept : root(other.root), n(other.n) {
    other.root = nullptr;
    other.n = 0;
}

template <typename T>
BSTree<T>& BSTree<T>::operator=(const BSTree<T>& other) {
    if (this == &other) {
        return *this;
    }
    delete_cascade(root);
    root = clone(other.root);
    n = other.n;
    return *this;
}

template <typename T>
BSTree<T>& BSTree<T>::operator=(BSTree<T>&& other) noexcept {
    if (this == &other) {
        return *this;
    }
    delete_cascade(root);
    root = other.root;
    n = other.n;
    other.root = nullptr;
    other.n = 0;
    return *this;
}

template <typename T>
BSTree<T>::~BSTree() {
    delete_cascade(root);
    root = nullptr;
    n = 0;
}

template <typename T>
void BSTree<T>::delete_cascade(BSNode<T>* node) {
    if (node == nullptr) {
        return;
    }
    delete_cascade(node->left);
    delete_cascade(node->right);
    delete node;
}

template <typename T>
int BSTree<T>::size() const {
    return n;
}

template <typename T>
T BSTree<T>::search(T e) const {
    BSNode<T>* cur = root;
    while (cur != nullptr) {
        if (e < cur->elem) {
            cur = cur->left;
        } else if (cur->elem < e) {
            cur = cur->right;
        } else {
            return cur->elem;
        }
    }
    throw std::runtime_error("Element not found!");
}

template <typename T>
void BSTree<T>::insert(T e) {
    root = insert(root, e);
}

template <typename T>
BSNode<T>* BSTree<T>::insert(BSNode<T>* node, T e) {
    if (node == nullptr) {
        ++n;
        return new BSNode<T>(e);
    }

    if (e < node->elem) {
        node->left = insert(node->left, e);
        return node;
    }
    if (node->elem < e) {
        node->right = insert(node->right, e);
        return node;
    }

    throw std::runtime_error("Duplicated element!");
}

template <typename T>
void BSTree<T>::remove(T e) {
    root = remove(root, e);
}

template <typename T>
BSNode<T>* BSTree<T>::remove(BSNode<T>* node, T e) {
    if (node == nullptr) {
        throw std::runtime_error("Element not found!");
    }

    if (e < node->elem) {
        node->left = remove(node->left, e);
        return node;
    }
    if (node->elem < e) {
        node->right = remove(node->right, e);
        return node;
    }

    if (node->left == nullptr && node->right == nullptr) {
        delete node;
        --n;
        return nullptr;
    }
    if (node->left == nullptr) {
        BSNode<T>* right = node->right;
        delete node;
        --n;
        return right;
    }
    if (node->right == nullptr) {
        BSNode<T>* left = node->left;
        delete node;
        --n;
        return left;
    }

    node->elem = max(node->left);
    node->left = remove_max(node->left);
    return node;
}

template <typename T>
T BSTree<T>::max(BSNode<T>* node) const {
    if (node == nullptr) {
        throw std::runtime_error("Element not found!");
    }
    BSNode<T>* cur = node;
    while (cur->right != nullptr) {
        cur = cur->right;
    }
    return cur->elem;
}

template <typename T>
BSNode<T>* BSTree<T>::remove_max(BSNode<T>* node) {
    if (node == nullptr) {
        return nullptr;
    }

    if (node->right == nullptr) {
        BSNode<T>* left = node->left;
        delete node;
        --n;
        return left;
    }

    node->right = remove_max(node->right);
    return node;
}

template <typename T>
void BSTree<T>::print_inorder(std::ostream &out, BSNode<T>* node) const {
    if (node == nullptr) {
        return;
    }
    print_inorder(out, node->left);
    out << node->elem << " ";
    print_inorder(out, node->right);
}

template <typename T>
std::ostream& operator<<(std::ostream &out, const BSTree<T> &bst) {
    bst.print_inorder(out, bst.root);
    return out;
}

#endif
