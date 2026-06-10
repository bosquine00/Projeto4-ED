#include "lista_encadeada.hpp"

Node::Node(TrieNode* valor){
    this->prox = nullptr;
    this->valor = valor;
}

Node::~Node(){
}

Node* Node::get_prox(){
    return prox;
}

bool Node::set_prox(Node* proximo){
    if (prox!= nullptr){
        return false;
    }
    prox = proximo;
    return true;
}

TrieNode* Node::get_valor(){
    return valor;
}

ListaEncadeada::ListaEncadeada(Node* first_node){
    this->first_node = first_node;
    this->node_atual = first_node;
    this->size = 1;
}

ListaEncadeada::~ListaEncadeada(){
    while (first_node != nullptr) {
        Node* temp = first_node->get_prox();
        delete first_node;
        first_node = temp;
    }
}

void ListaEncadeada::push_back(Node* node){
    if (size == 0){
        first_node = node;
        node_atual = node;
    } else {
        node_atual->set_prox(node);
        node_atual = node;
    }
    size++;
}
 
bool ListaEncadeada::pop_first(){
    if (size==0){
        return false;
    }

    if (size == 1){
    delete first_node;
    first_node = nullptr;
    node_atual = nullptr;
    size = 0;
    return true;
}

    Node* temp = first_node->get_prox();
    delete first_node; 
    first_node = temp;
    size--;
    return true;
}

Node* ListaEncadeada::front(){
    return first_node;
}

int ListaEncadeada::get_size(){
    return size;
}