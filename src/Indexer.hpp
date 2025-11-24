#pragma once
#include <string>
#include "Index.hpp"
#include "TextProcessor.hpp"

class Indexer {
private:
    TextProcessor& processor;

public:
    Indexer(TextProcessor& p);

    // Cria e popula o índice
    Index construirDiretorio(const std::string& caminhoDiretorio);
};
