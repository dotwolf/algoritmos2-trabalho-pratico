#include "QueryProcessor.hpp"
#include <iostream>
#include <sstream>

/*
 * Interseção manual entre dois conjuntos ordenados (std::set<int>).
 * Complexidade: O(n), percorrendo os dois conjuntos simultaneamente.
 */
std::set<int> QueryProcessor::intersecao(const std::set<int>& a, const std::set<int>& b) {
    std::set<int> resultado;

    auto itA = a.begin();
    auto itB = b.begin();

    while (itA != a.end() && itB != b.end()) {

        if (*itA == *itB) {
            resultado.insert(*itA);
            ++itA;
            ++itB;
        }
        else if (*itA < *itB) {
            ++itA;
        }
        else { // *itA > *itB
            ++itB;
        }
    }

    return resultado;
}

/*
 * Busca múltiplas palavras com lógica AND:
 * - pega o conjunto de arquivos da primeira palavra
 * - intersecta com a da segunda
 * - continua até acabar ou o conjunto ficar vazio
 *
 * Retorna: nomes de arquivos que contêm TODAS as palavras.
 */
std::set<std::string> QueryProcessor::busca(const std::vector<std::string>& consulta, const Index& index) {
    std::set<std::string> resultadoNomes;

    if (consulta.empty()) return resultadoNomes;

    // Normaliza todas as palavras usando TextProcessor
    std::vector<std::string> termosNormalizados;
    for (const auto& termo : consulta) {
        std::string norm = processor.normalize(termo);
        // Pode quebrar em tokens caso o termo tenha espaços/pontuação
        std::istringstream iss(norm);
        std::string token;
        while (iss >> token) {
            termosNormalizados.push_back(token);
        }
    }

    if (termosNormalizados.empty()) return resultadoNomes;

    // Carrega arquivos da primeira palavra
    std::set<int> resultadoIds = index.getArquivosPorPalavra(termosNormalizados[0]);

    if (resultadoIds.empty()) return resultadoNomes;

    // Interseção com as demais palavras
    for (size_t i = 1; i < termosNormalizados.size(); ++i) {
        const std::set<int>& ids = index.getArquivosPorPalavra(termosNormalizados[i]);
        resultadoIds = intersecao(resultadoIds, ids);
        if (resultadoIds.empty()) break;
    }

    // Converte IDs em nomes de arquivo
    for (int id : resultadoIds) {
        resultadoNomes.insert(index.getNomeArquivoPorId(id));
    }

    return resultadoNomes;
}
