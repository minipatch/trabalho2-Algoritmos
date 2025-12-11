#include <iostream>
#include <string>
#include <iomanip>
#include "Arvores.hpp"
#include "Muro.hpp"

int main()
{

    int qtdPilhas;

    long long qtdBlocos;

    std::cin >> qtdPilhas;

    SolucaoMuro m1(qtdPilhas);

    for (int i = 0; i < qtdPilhas; i++)
    {

        std::cin >> qtdBlocos;

        m1.adicionaqtdBlocos(qtdBlocos);
    }

    std::cout << "Parte 1: " << m1.AlturaDoTriangulo() << std::endl;

    int quantidadeArvores, x, y;

    std::cin >> quantidadeArvores;

    solucaoPerimetro p1(quantidadeArvores);

    for (int i = 0; i < quantidadeArvores; i++)
    {
        std::cin >> x >> y;
        p1.adicionarArvore(x, y);
    }

    double menor = p1.menorPerimetro();
    std::vector<size_t> numArvores = p1.getnumArvore();

    std::cout << "Parte 2: " << std::fixed << std::setprecision(4) << menor << " ";

    for (size_t i = 0; i < numArvores.size(); i++)
    {
        std::cout << numArvores[i] << " ";
    }

    std::cout<<std::endl;

    return 0;
}