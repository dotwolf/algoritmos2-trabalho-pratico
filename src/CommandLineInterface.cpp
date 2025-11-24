#include "CommandLineInterface.hpp"
#include "Indexer.hpp"
#include "QueryProcessor.hpp"
#include "Serializer.hpp"
#include "TextProcessor.hpp"
#include <iostream>
#include <filesystem>

void CommandLineInterface::main(int argc, char** argv) {
    if (argc < 2) {
        std::cout << "Uso:\n"
            << "  " << argv[0] << " construir <diretorio> <arquivo_indice>\n"
            << "  " << argv[0] << " buscar <arquivo_indice> palavra1 palavra2 ...\n"
            << "  " << argv[0] << " print_dat <arquivo.dat>\n";
        return;
    }

    std::string comando = argv[1];

    if (comando == "construir") {

        if (argc < 4) {
            std::cerr << "Uso: " << argv[0] 
                      << " construir <diretorio> <arquivo_indice>\n";
            return;
        }

        std::string diretorio = argv[2];
        std::string arquivoIndice = argv[3];

        // Mostrar caminho absoluto do diretório
        std::filesystem::path dirPath = std::filesystem::u8path(diretorio);

        // Verificar existência
        if (!std::filesystem::exists(dirPath)) {
            std::cerr << "[ERRO] Diretorio nao encontrado: " 
                      << std::filesystem::absolute(dirPath) << "\n";
            return;
        }

        TextProcessor processor;
        Indexer indexer(processor);

        std::cout << "Construindo indice a partir do diretorio: " 
                  << diretorio << "\n";

        Index index = indexer.construirDiretorio(diretorio);

        // Mostrar caminho absoluto do arquivo de índice
        std::filesystem::path idxPath = arquivoIndice;
        std::cout << "[INFO] Arquivo de indice (absoluto): "
                  << std::filesystem::absolute(idxPath) << "\n";

        std::cout << "Salvando indice em: " << arquivoIndice << "\n";

        Serializer::salvar(index, arquivoIndice);

        std::cout << "Indice criado com sucesso.\n";
        return;
    }

    if (comando == "buscar") {

        if (argc < 4) {
            std::cerr << "Uso: " << argv[0] << " buscar <arquivo_indice> palavra1 palavra2 ...\n";
            return;
        }

        std::string arquivoIndice = argv[2];

        // carregar o índice
        Index index;
        if (!Serializer::carregar(arquivoIndice, index)) {
            std::cerr << "[ERRO] Falha ao carregar o indice do arquivo: " << arquivoIndice 
                    << ". Execute 'construir' primeiro.\n";
            return;
        }

        // coletar palavras da consulta
        std::vector<std::string> consulta;
        for (int i = 3; i < argc; ++i) {
            std::string palavra = argv[i];

            // normalização básica: tudo minúsculo
            for (char& c : palavra) {
                c = std::tolower((unsigned char)c);
            }

            consulta.push_back(palavra);
        }

        TextProcessor processor;  // para normalização
        QueryProcessor qp(processor);
        std::set<std::string> resultados = qp.busca(consulta, index);


        if (resultados.empty()) {
            std::cout << "Nenhum arquivo encontrado.\n";
            return;
        }

        std::cout << "Arquivos encontrados:\n";
        for (const auto& nome : resultados) {
            std::cout << nome << "\n";
        }

        return;
    }

    if (comando == "print_dat") {

        if (argc < 3) {
            std::cerr << "Uso: " << argv[0] << " print_dat <arquivo_indice>\n";
            return;
        }

        std::string arquivoIndice = argv[2];

        Index index;
        if (!Serializer::carregar(arquivoIndice, index)) {
            std::cerr << "[ERRO] Falha ao carregar o indice.\n";
            return;
        }

        std::cout << "Diretorio base: " << index.getBaseDirectory() << "\n\n";

        const auto& idToFile = index.getIdToFileMap();

        std::cout << "Arquivos (" << idToFile.size() << "):\n";
        for (size_t i = 0; i < idToFile.size(); i++) {
            std::cout << "  [" << i << "] " << idToFile[i] << "\n";
        }

        std::cout << "\nPalavras indexadas:\n";

        const auto& inverted = index.getInvertedIndex();
        int count = 0;

        for (const auto& p : inverted) {
            if (count >= 30) {
                std::cout << "... (restante omitido) ...\n";
                break;
            }

            std::cout << "  " << p.first << " -> { ";
            for (int id : p.second) {
                std::cout << id << " ";
            }
            std::cout << "}\n";

            count++;
        }

        return;
    }



    // Comando inválido
    std::cerr << "Comando desconhecido: " << comando << "\n";
    std::cout << "Comandos:\n"
              << " construir <diretorio> <arquivo_indice>\n"
              << " buscar <arquivo_indice> palavra1 palavra2 ...\n"
              << " print_dat <arquivo.dat> ...\n"
              << " sair ...\n\n";
    std::cout << "Exemplos.\n";
    std::cout << "  construir ../testfile/machado/conto index.dat\n";
    std::cout << "  construir ../testfile/machado/romance index.dat\n";
    std::cout << "  construir ../testfile/machado/tradução index.dat\n";
    std::cout << "  print_dat index.dat\n";
    std::cout << "  buscar index.dat leitura\n";
    std::cout << "  sair\n\n";
}
