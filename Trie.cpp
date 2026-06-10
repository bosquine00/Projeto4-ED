#include "Trie.hpp"
#include "lista_encadeada.hpp"

#include <string>
#include <vector>
#include <cctype>
#include <iostream>


// construtor "trienode"
TrieNode::TrieNode() {

    for (int i = 0; i < ALPHABET_SIZE; i++) {
        children[i] = nullptr;
    }

    isEndOfTitle = false;
    game = nullptr;
}

// destrutor "trienode"
TrieNode::~TrieNode() {

    for (int i = 0; i < ALPHABET_SIZE; i++) {

        if (children[i] != nullptr) {
            delete children[i];
        }
    }
}

// construtor "trie"
Trie::Trie() {
    root = new TrieNode();
}

// destrutor "trie"
Trie::~Trie() {
    delete root;
}

// método "toSearchKey"
std::string Trie::toSearchKey(std::string text) {

    std::string key = "";

    for (char c : text) {
        if (c == ' ') {
            continue;
        }

        c = std::tolower(c);
        key += c;
    }
    return key;
}

//função auxiliar
int Trie::charToIndex(char c) {
    if (c >= 'a' && c <= 'z') {
        return c - 'a';
    } 
    else if (c >= '0' && c <= '9') {
        return c - '0' + 26;
    }
    return -1;
}


// método insert
bool Trie::insert(Game*game){
    if(game == nullptr){
        return false;
    }
    std::string key = toSearchKey(game->getTitle());
    TrieNode* current = root;

    for(char c:key){
        int index = charToIndex(c);
        
        //ignorar caracteres inválidos
        if(index == -1) continue;

        //se o nó filho não existir, instanciamos um novo
        if (current->children[index] == nullptr) {
            current->children[index] = new TrieNode();
        }
        current = current->children[index];
    }

    current->isEndOfTitle = true;
    current->game = game;
    return true;
}


//método contains
bool Trie:: contains(std::string title){
    std::string key = toSearchKey(title);
    TrieNode* current = root;

    for (char c : key) {
        int index = charToIndex(c);
        if (index == -1) continue;

        if (current->children[index] == nullptr) {
            return false;
        }
        
        current = current->children[index];
    }
    return (current != nullptr && current->isEndOfTitle);
}

bool Trie::menor(Game* a, Game* b)
{
    if (a->getPopularity() != b->getPopularity())
        return a->getPopularity() > b->getPopularity();

    return a->getTitle() < b->getTitle();
}

int Trie::partition(std::vector<Game*>& games, int low, int high)
{
    Game* pivot = games[low];

    int left = low + 1;
    int right = high;

    while (true)
    {
        while (left <= right &&
               menor(games[left], pivot))
        {
            left++;
        }

        while (left <= right &&
               menor(pivot, games[right]))
        {
            right--;
        }

        if (left > right)
            break;

        std::swap(games[left], games[right]);

        left++;
        right--;
    }

    std::swap(games[low], games[right]);

    return right;
}

void Trie::quickSort(std::vector<Game*>& games, int low, int high){
    if (low < high) {
        int pi = partition(games, low, high);

        quickSort(games, low, pi - 1);
        quickSort(games, pi + 1, high);
    }
}

void Trie::sortResults(std::vector<Game*>& games){
    //foi realizada uma adaptação do algoritmo quick sort
    int low = 0;
    int high = games.size()-1;
    this->quickSort(games, low, high);
}


std::vector<Game*> Trie::autocomplete(std::string prefix, int k){
    //preciso saber a profundidade que devo ir:
    int size = prefix.size();
    char c;
    int index_c;
    std::vector<Game*> jogos_encontrados = {};
    TrieNode* current = root;

    for (int i=0; i<size; i++){
        c = prefix[i];
        index_c = charToIndex(c);

        if (index_c==-1){
            continue;
        }

        if (current->children[index_c]!=nullptr){
            current = current->children[index_c];
        }
        else{
            return jogos_encontrados;
        }
    }

    if (current->game!=nullptr){
        jogos_encontrados.push_back(current->game);
    }
    //AGORA TENHO QUE PERCORRER TODOS OS NÓS
    //o algoritmo será uma adaptação de Breadth-First Search

    Node* first_node = new Node(current);

    ListaEncadeada filhos_funcionais(first_node);

    TrieNode* filho;
    Game* jogo;
    
    while (filhos_funcionais.get_size() != 0) {
    Node* atual = filhos_funcionais.front();

    TrieNode* trie_atual = atual->get_valor();

    filhos_funcionais.pop_first();

    for (int i = 0; i < ALPHABET_SIZE; i++) {
        TrieNode* filho = trie_atual->children[i];

        if (filho != nullptr) {
            filhos_funcionais.push_back(new Node(filho));

            if (filho->game != nullptr) {
                jogos_encontrados.push_back(filho->game);
            }
        }
    }
}
    //AGORA QUE TEMOS TODOS OS JOGOS, BASTA ORDENAR E FILTRAR OS PRIMEIROS;

    this->sortResults(jogos_encontrados);

    int limite = std::min(k, (int)jogos_encontrados.size());

    std::vector<Game*> jogos_finais(jogos_encontrados.begin(), jogos_encontrados.begin()+ limite);
    return jogos_finais;
}