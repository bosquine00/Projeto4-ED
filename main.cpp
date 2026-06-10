#include <iostream>
#include <vector>
#include "Trie.hpp"
#include "GamesDatabase.hpp"
#include "lista_encadeada.cpp"

int main(int argc, char* argv[]) {
    //VERIFICAR SE A QUANTIDADE DE ARGUMENTOS ESTÁ CORRETA
    if (argc != 3) {
        std::cout << "Usage: ./app k prefix\n";
        return 1;
    }

    //CARREGAR OS JOGOS FORNECIDOS:
    Trie trie;
    for (int i=0;i<numberOfGames;i++){
        trie.insert(&games[i]);
    }

    //BUSCA POR PREFIXO

    int k = std::stoi(argv[1]);
    std::string prefixo = argv[2];

    std:: cout << "Busca pelo prefixo " << prefixo << "\n";

    std::vector<Game*> jogos_encontrados = trie.autocomplete(prefixo, k);
    Game* jogo;

    if (jogos_encontrados.size()==0){
        //VERIFICO SE O TAMANHO É NULO
        std::cout << "No results found\n";
    }
    else{
        std:: cout << "Título | Descrição | Popularidade\n";
        for (int i=0; i<jogos_encontrados.size(); i++){
            jogo = jogos_encontrados[i];
            std::cout << jogo->getTitle() << " | " << jogo->getShortDescription() << " | " << jogo->getPopularity()<< "\n";
        }
    }
    return 0;
}