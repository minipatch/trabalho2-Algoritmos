#ifndef TRIANGULOE_HPP
#define TRIANGULOE_HPP

#include <iostream>
#include <vector>
#include <queue>
#include <cmath>


class SolucaoMuro
{
private:
    int _qtdPilha;

    std::vector<long long> pilhas;


public:
    SolucaoMuro(int qtd);

    void adicionaqtdBlocos(long long qtd);

    int AlturaDoTriangulo();
};


#endif