#ifndef LISTA_ENCADEADA_HPP
#define LISTA_ENCADEADA_HPP
#include "Trie.hpp"

class Node {
    private:
        Node* prox;
        TrieNode* valor;
    public:
        Node(TrieNode* valor);
        ~Node();

        Node* get_prox();
        TrieNode* get_valor();
        bool set_prox(Node* proximo);
};

class ListaEncadeada{
    private:
        Node* node_atual;
        int size;
        Node* first_node;
    public:
        ListaEncadeada(Node* first_node);
        ~ListaEncadeada();
        void push_back(Node* node);
        bool pop_first();
        int get_size();
        Node* front();
};

#endif