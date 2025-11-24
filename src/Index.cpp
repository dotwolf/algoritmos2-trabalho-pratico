#include "Index.hpp"
#include <iostream>

Index::Index() {}

/*
 * Define o diretório base dos arquivos indexados.
 */
void Index::setBaseDirectory(const std::string& dir) {
    baseDirectory = dir;
}

const std::string& Index::getBaseDirectory() const {
    return baseDirectory;
}

/*
 * Retorna o ID do arquivo.
 * Se não existir, cria um novo ID.
 */
int Index::getOrCreateFileId(const std::string& filename) {
    auto it = fileToId.find(filename);

    if (it != fileToId.end()) {
        return it->second;  // já existe
    }

    // Caso contrário, cria novo ID
    int newId = (int)idToFile.size();

    fileToId[filename] = newId;
    idToFile.push_back(filename);

    return newId;
}

/*
 * Adiciona (palavra, nome_do_arquivo) ao índice invertido.
 */
void Index::adicionar(const std::string& palavra, const std::string& nomeArquivo) {
    if (palavra.empty()) return;

    int fileId = getOrCreateFileId(nomeArquivo);

    // O std::set já garante ordenação e evita duplicatas
    invertedIndex[palavra].insert(fileId);
}

/*
 * Retorna o conjunto de IDs de arquivos que contém uma palavra.
 * Se a palavra não existir, retorna um conjunto vazio.
 */
const std::set<int>& Index::getArquivosPorPalavra(const std::string& palavra) const {
    static const std::set<int> vazio;

    auto it = invertedIndex.find(palavra);
    if (it == invertedIndex.end()) {
        return vazio;
    }
    return it->second;
}

/*
 * Retorna o nome de arquivo baseado no ID.
 */
std::string Index::getNomeArquivoPorId(int id) const {
    if (id < 0 || id >= (int)idToFile.size()) {
        return "";
    }
    return idToFile[id];
}

/*
 * Getters para serialização
 */
const std::unordered_map<std::string, std::set<int>>& Index::getInvertedIndex() const {
    return invertedIndex;
}

const std::vector<std::string>& Index::getIdToFileMap() const {
    return idToFile;
}

const std::unordered_map<std::string, int>& Index::getFileToIdMap() const {
    return fileToId;
}

void Index::forceInsertFileMapping(int id, const std::string& nomeArquivo) {
    if (id >= (int)idToFile.size()) {
        idToFile.resize(id + 1);
    }
    idToFile[id] = nomeArquivo;
    fileToId[nomeArquivo] = id;
}

void Index::forceInsertInverted(const std::string& palavra, const std::set<int>& ids) {
    invertedIndex[palavra] = ids;
}

/*
 * Limpa tudo (usado pela desserialização)
 */
void Index::clear() {
    invertedIndex.clear();
    fileToId.clear();
    idToFile.clear();
    baseDirectory.clear();
}
