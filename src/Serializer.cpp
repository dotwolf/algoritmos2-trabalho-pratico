#include "Serializer.hpp"
#include <fstream>
#include <iostream>
#include <cstdint>

/*
 * Funções auxiliares internas
 */

static void escreverString(std::ofstream& out, const std::string& s) {
    uint32_t tamanho = (uint32_t)s.size();
    out.write(reinterpret_cast<const char*>(&tamanho), sizeof(tamanho));
    out.write(s.data(), tamanho);
}

static std::string lerString(std::ifstream& in) {
    uint32_t tamanho = 0;
    in.read(reinterpret_cast<char*>(&tamanho), sizeof(tamanho));

    std::string s(tamanho, '\0');
    in.read(&s[0], tamanho);
    return s;
}

static void escreverInt(std::ofstream& out, int valor) {
    out.write(reinterpret_cast<const char*>(&valor), sizeof(valor));
}

static int lerInt(std::ifstream& in) {
    int v;
    in.read(reinterpret_cast<char*>(&v), sizeof(v));
    return v;
}

/*
 * SALVAR O ÍNDICE EM ARQUIVO BINÁRIO
 */
void Serializer::salvar(const Index& index, const std::string& arquivo) {
    std::ofstream out(arquivo, std::ios::binary);
    if (!out) {
        std::cerr << "[ERRO] Nao foi possivel criar o arquivo: " << arquivo << "\n";
        return;
    }

    try {
        // (1) Salvar diretório base
        escreverString(out, index.getBaseDirectory());

        // (2) Salvar idToFile (lista de arquivos)
        const auto& idToFile = index.getIdToFileMap();
        uint32_t totalArquivos = (uint32_t)idToFile.size();
        out.write(reinterpret_cast<const char*>(&totalArquivos), sizeof(totalArquivos));

        for (const auto& nome : idToFile) {
            escreverString(out, nome);
        }

        // (3) Salvar índice invertido
        const auto& inverted = index.getInvertedIndex();
        uint32_t totalPalavras = (uint32_t)inverted.size();
        out.write(reinterpret_cast<const char*>(&totalPalavras), sizeof(totalPalavras));

        for (const auto& par : inverted) {
            const std::string& palavra = par.first;
            const std::set<int>& ids = par.second;

            escreverString(out, palavra);

            uint32_t totalIds = (uint32_t)ids.size();
            out.write(reinterpret_cast<const char*>(&totalIds), sizeof(totalIds));
            for (int id : ids) {
                escreverInt(out, id);
            }
        }
    } catch (const std::exception& e) {
        std::cerr << "[ERRO] Excecaoo ao salvar o indice: " << e.what() << "\n";
    }
}

/*
 * CARREGAR O ÍNDICE DO ARQUIVO BINÁRIO
 */
bool Serializer::carregar(const std::string& arquivo, Index& index) {
    std::ifstream in(arquivo, std::ios::binary);
    if (!in) {
        std::cerr << "[ERRO] Nao foi possivel abrir o arquivo de indice: " << arquivo << "\n";
        return false;
    }

    try {
        index.clear();

        // (1) Diretório base
        std::string baseDir = lerString(in);
        index.setBaseDirectory(baseDir);

        // (2) Lista idToFile
        uint32_t totalArquivos = 0;
        in.read(reinterpret_cast<char*>(&totalArquivos), sizeof(totalArquivos));

        std::vector<std::string> idToFile(totalArquivos);
        for (uint32_t i = 0; i < totalArquivos; ++i) {
            idToFile[i] = lerString(in);
        }

        // reconstruir fileToId
        for (uint32_t i = 0; i < totalArquivos; ++i) {
            index.forceInsertFileMapping(i, idToFile[i]);
        }

        // (3) Índice invertido
        uint32_t totalPalavras = 0;
        in.read(reinterpret_cast<char*>(&totalPalavras), sizeof(totalPalavras));

        for (uint32_t i = 0; i < totalPalavras; ++i) {
            std::string palavra = lerString(in);

            uint32_t totalIds = 0;
            in.read(reinterpret_cast<char*>(&totalIds), sizeof(totalIds));

            std::set<int> ids;
            for (uint32_t j = 0; j < totalIds; ++j) {
                int id = lerInt(in);
                ids.insert(id);
            }

            index.forceInsertInverted(palavra, ids);
        }
    } catch (const std::exception& e) {
        std::cerr << "[ERRO] Excecao ao carregar o indice: " << e.what() << "\n";
        return false;
    }


    return true;
}
