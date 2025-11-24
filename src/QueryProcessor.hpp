#pragma once
#include "Index.hpp"
#include "TextProcessor.hpp"
#include <set>
#include <string>
#include <vector>

class QueryProcessor {
private:
    TextProcessor& processor;

    std::set<int> intersecao(const std::set<int>& a, const std::set<int>& b);

public:
    QueryProcessor(TextProcessor& tp) : processor(tp) {}
    
    std::set<std::string> busca(const std::vector<std::string>& consulta, const Index& index);
};
