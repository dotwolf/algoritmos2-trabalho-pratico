# algoritmos2-trabalho-pratico
## Trabalho Prático: Construção de Um Mecanismo de Indexação de Arquivos

### Aluno: João Gabriel Wolf, 2650428

## Objetivo
Desenvolver uma aplicação de linha de comando que simula um mecanismo de busca para documentos
de texto. A aplicação deverá ter duas funcionalidades principais:
- Indexação: Ler uma coleção de arquivos de texto (.txt) de um diretório, processar seu conteúdo e construir um índice invertido em memória. Ao final, este índice deve ser serializado
e salvo em um arquivo no disco.
- Busca: Carregar o índice previamente salvo no disco (desserialização) e permitir que o usuário realize buscas por palavras-chave, retornando de forma eficiente a lista de documentos que contêm os termos pesquisados.
## Rodando localmente

Clone o projeto

```bash
  git clone https://link-para-o-projeto
```

Entre no diretório src do projeto

```bash
  cd algoritmos2-trabalho-pratico\src
```

Compile (Linux)

```bash
  g++ main.cpp CommandLineInterface.cpp Index.cpp Indexer.cpp QueryProcessor.cpp Serializer.cpp TextProcessor.cpp -o indice && ./indice
```

Compile (Windows)

```bash
  g++ main.cpp CommandLineInterface.cpp Index.cpp Indexer.cpp QueryProcessor.cpp Serializer.cpp TextProcessor.cpp -o indice.exe
```

Abra o executável gerado e use comandos no CMD aberto.