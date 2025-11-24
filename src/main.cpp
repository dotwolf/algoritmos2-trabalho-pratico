#include "CommandLineInterface.hpp"
#include <iostream>
#include <sstream>
#include <filesystem>

int main() {
    CommandLineInterface cli;

    std::cout << "=== Sistema de Busca ===\n";
    std::cout << "Diretorio atual: " 
          << std::filesystem::current_path() 
          << "\n\n";
    std::cout << "Digite comandos.\n";
    std::cout << "  construir <diretorio> <arquivo_indice.dat>.\n";
    std::cout << "  buscar <arquivo_indice> palavra1 palavra2 ...\n";
    std::cout << "  print_dat <arquivo.dat>\n";
    std::cout << "  sair\n\n";
    std::cout << "Exemplos.\n";
    std::cout << "  construir ../testfile/machado/conto index.dat\n";
    std::cout << "  construir ../testfile/machado/romance index.dat\n";
    std::cout << "  construir ../testfile/machado/tradução index.dat\n";
    std::cout << "  buscar index.dat leitura\n";
    std::cout << "  print_dat index.dat\n";
    std::cout << "  sair\n\n";

    std::string linha;

    while (true) {
        std::cout << "> ";
        std::getline(std::cin, linha);

        if (linha == "sair" || linha == "exit" || linha == "quit") {
            std::cout << "Encerrando...\n";
            break;
        }

        if (linha.empty())
            continue;

        // separar argumentos como argv
        std::vector<std::string> args;
        std::string temp;
        std::istringstream iss(linha);

        args.push_back("indice");

        while (iss >> temp)
            args.push_back(temp);

        // criar argc/argv artificiais
        std::vector<char*> argv;
        for (auto& a : args)
            argv.push_back(&a[0]);
        int argc = (int)argv.size();

        cli.main(argc, argv.data());
    }

    return 0;
}