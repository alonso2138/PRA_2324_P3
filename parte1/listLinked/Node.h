#ifndef NODE_H
#define NODE_H

template <typename T>
struct Node {
    T info;         // Nombre de variable visto en algunas versiones
    Node<T>* pNext; // Estilo de puntero de otra versión

    Node(T info, Node<T>* pNext = nullptr) {
        this->info = info;
        this->pNext = pNext;
    }
};

#endif