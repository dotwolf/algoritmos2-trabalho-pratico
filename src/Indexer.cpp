#include "Indexer.hpp"
#include <filesystem>
#include <fstream>
#include <sstream>
#include <iostream>

namespace fs = std::filesystem;

Indexer::Indexer(TextProcessor& p) : processor(p) {}

/*
 * construirDiretorio:
 * - percorre o diretório
 * - para cada .txt, lê conteúdo
 * - processa o texto
 * - alimenta o Index
 */
Index Indexer::construirDiretorio(const std::string& caminhoDiretorio) {
    Index index;
    index.setBaseDirectory(caminhoDiretorio);

    if (!fs::exists(caminhoDiretorio)) {
        std::cerr << "[ERRO] Diretorio nao encontrado: " << caminhoDiretorio << "\n";
        return index;  // retorna índice vazio
    }

    if (!fs::is_directory(caminhoDiretorio)) {
        std::cerr << "[ERRO] Caminho não é um diretório: " << caminhoDiretorio << "\n";
        return index;
    }

    for (const auto& entry : fs::recursive_directory_iterator(caminhoDiretorio)) {
        if (!entry.is_regular_file()) continue;

        auto path = entry.path();
        if (path.extension() != ".txt") continue;

        std::ifstream file(path);
        if (!file) {
            std::cerr << "[ERRO] Não foi possível abrir o arquivo: " 
                      << path.filename().string() << "\n";
            continue; // pula arquivo, não interrompe
        }

        try {
            std::stringstream buffer;
            buffer << file.rdbuf();
            std::string texto = buffer.str();
            std::vector<std::string> palavras = processor.processar(texto);

            for (const std::string& palavra : palavras) {
                index.adicionar(palavra, path.filename().string());
            }
        } catch (const std::exception& e) {
            std::cerr << "[ERRO] Exceção ao processar arquivo " 
                      << path.filename().string() << ": " << e.what() << "\n";
        }
    }

    return index;
}
