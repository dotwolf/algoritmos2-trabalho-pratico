#pragma once
#include <string>
#include "Index.hpp"

class Serializer {
public:
    static void salvar(const Index& index, const std::string& arquivo);
    static bool carregar(const std::string& arquivo, Index& index);
};
