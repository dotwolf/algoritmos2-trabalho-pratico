#pragma once
#include <string>
#include <vector>
#include <unordered_set>

class TextProcessor {
    private:
    std::unordered_set<std::string> stopwords;
    void carregarStopwords(const std::string& arquivo);
    
    public:
    TextProcessor();
    TextProcessor(const std::string& stopwordsFile);
    std::vector<std::string> processar(const std::string& texto);
    std::string normalize(const std::string& texto);
};