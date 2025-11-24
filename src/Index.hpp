#pragma once
#include <unordered_map>
#include <vector>
#include <string>
#include <set>

class Index {
private:
    // Índice invertido: palavra → conjunto de IDs
    std::unordered_map<std::string, std::set<int>> invertedIndex;

    // Mapeamentos de arquivos
    std::unordered_map<std::string, int> fileToId;
    std::vector<std::string> idToFile;

    // Caminho-base onde os arquivos foram indexados
    std::string baseDirectory;

public:
    Index();

    void setBaseDirectory(const std::string& dir);
    const std::string& getBaseDirectory() const;

    // Cria ID se não existir
    int getOrCreateFileId(const std::string& filename);

    // Métodos públicos principais
    void adicionar(const std::string& palavra, const std::string& nomeArquivo);
    const std::set<int>& getArquivosPorPalavra(const std::string& palavra) const;
    std::string getNomeArquivoPorId(int id) const;

    // Métodos usados pelo Serializador
    const std::unordered_map<std::string, std::set<int>>& getInvertedIndex() const;
    const std::vector<std::string>& getIdToFileMap() const;
    const std::unordered_map<std::string, int>& getFileToIdMap() const;

    void forceInsertFileMapping(int id, const std::string& nomeArquivo);
    void forceInsertInverted(const std::string& palavra, const std::set<int>& ids);

    void clear(); // Usado na desserialização
};
