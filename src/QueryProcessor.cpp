#include "QueryProcessor.hpp"
#include <iostream>
#include <sstream>

/*
 *Interseção manual entre dois sets, O(n), percorre os dois conjuntos simultaneamente.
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
 * Busca múltiplas palavras:
 * - pega o conjunto de arquivos da primeira palavra
 * - intersecta com a da segunda
 * - continua até acabar ou o conjunto ficar vazio
 *
 * Retorna nomes de arquivos com todas as palavras.
 */
std::set<std::string> QueryProcessor::busca(const std::vector<std::string>& consulta, const Index& index) {
    std::set<std::string> resultadoNomes;

    if (consulta.empty()) return resultadoNomes;

    // normaliza com TextProcessor
    std::vector<std::string> termosNormalizados;
    for (const auto& termo : consulta) {
        std::string norm = processor.normalize(termo);
        // quebra em tokens se tiver espaco ou pontuacao
        std::istringstream iss(norm);
        std::string token;
        while (iss >> token) {
            termosNormalizados.push_back(token);
        }
    }

    if (termosNormalizados.empty()) return resultadoNomes;

    // carrega arquivos da primeira palavra
    std::set<int> resultadoIds = index.getArquivosPorPalavra(termosNormalizados[0]);

    if (resultadoIds.empty()) return resultadoNomes;

    // interseção com as demais palavras
    for (size_t i = 1; i < termosNormalizados.size(); ++i) {
        const std::set<int>& ids = index.getArquivosPorPalavra(termosNormalizados[i]);
        resultadoIds = intersecao(resultadoIds, ids);
        if (resultadoIds.empty()) break;
    }

    // converte IDs em nomes de arquivo
    for (int id : resultadoIds) {
        resultadoNomes.insert(index.getNomeArquivoPorId(id));
    }

    return resultadoNomes;
}
