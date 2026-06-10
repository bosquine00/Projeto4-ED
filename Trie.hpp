// ```cpp
#ifndef TRIE_HPP
#define TRIE_HPP

#include <string>
#include <vector>

#include "Game.hpp"

// só pode ser letra (26) ou número (10), portanto são (36) opcoes
const int ALPHABET_SIZE = 36;

// classe que representa um nó da trie
class TrieNode {

public:
    // cada nó pode ter até 36 filhos (alphabet_size)
    TrieNode* children[ALPHABET_SIZE];
    // aqui define se formou o nome de um jogo ou nao
    bool isEndOfTitle;
    // ponteiro que indica o jogo (caso exista)
    Game* game;

    TrieNode();
    ~TrieNode();
};

// classe que representa a árvore toda
class Trie {

private:
    // raiz da árvore (início)
    TrieNode* root;

public:

    Trie();
    ~Trie();

    // responsável por normalizar os nomes (remover espaços, converter para minúsculo)
    std::string toSearchKey(std::string text);

    // converte cada caractere para um índice
    int charToIndex(char c);

    // insere um jogo dentro da trie 
    bool insert(Game* game);

    // verifica se um título existe na trie
    bool contains(std::string title);

    // retorna ate k jogos com títulos que começam com o prefixo pesquisado
    std::vector<Game*> autocomplete(std::string prefix, int k);

    // ordenar por maior popularidade, e caso tenha empate, desempatar por ordem alfabética
    void sortResults(std::vector<Game*>& games);

    int partition(std::vector<Game*>& games, int low, int high);
    void quickSort(std::vector<Game*>& games, int low, int high);
    bool menor(Game* a, Game* b);
};


#endif
