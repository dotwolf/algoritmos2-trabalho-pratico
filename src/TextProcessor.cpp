#include "TextProcessor.hpp"
#include <fstream>
#include <iostream>
#include <sstream>
#include <algorithm>
#include <cctype>

TextProcessor::TextProcessor() {
    carregarStopwords("../stopwords.txt");
}

void TextProcessor::carregarStopwords(const std::string& arquivo) {
    std::ifstream in(arquivo);
    if (!in) {
        std::cerr << "[AVISO] Arquivo de stopwords não encontrado: " << arquivo 
                  << ". Nenhuma stopword será usada.\n";
        return;
    }
    std::string palavra;
    while (in >> palavra) {
        // normaliza cada stopword
        for (char& c : palavra) {
            c = std::tolower((unsigned char)c);
        }
        stopwords.insert(palavra);
    }
}

std::string TextProcessor::normalize(const std::string& texto) {
    std::string out = texto;

    for (char& c : out) {
        if (std::ispunct(static_cast<unsigned char>(c))) {
            c = ' '; // remove pontuação
        } else {
            c = std::tolower(static_cast<unsigned char>(c));
        }
    }

    return out;
}

/*
 * processar():
 * 1. normaliza 
 * 2. tokeniza por espaços
 * 3. remove stopwords
 */
std::vector<std::string> TextProcessor::processar(const std::string& texto) {
    std::vector<std::string> palavras;
    std::string limpo = normalize(texto);

    std::istringstream iss(limpo);
    std::string token;

    while (iss >> token) {
        if (stopwords.count(token) == 0) {  // não é stopword
            palavras.push_back(token);
        }
    }

    return palavras;
}
