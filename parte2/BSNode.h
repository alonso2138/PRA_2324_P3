#ifndef BSNODE_H
#define BSNODE_H

#include <ostream>

template <typename T> 
class BSNode {
    public:
        T elem;
        BSNode<T>* left;
        BSNode<T>* right;
        friend std::ostream& operator<<(std::ostream &out, const BSNode<T> &bsn);
        BSNode(T elem, BSNode<T>* left=nullptr, BSNode<T>* right=nullptr);
};

#endif