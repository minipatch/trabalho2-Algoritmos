#ifndef ARVORES_HPP
#define ARVORES_HPP

#include <vector>
#include <cmath>
#include <queue>
#include <limits>

struct Ponto {
    int x, y;
};

struct Resultado {
    double perimetro;
    Ponto p1, p2, p3;
};

class solucaoPerimetro {

private:
    int _qtdArvores;
    std::vector<Ponto> Arvores;
    std::vector<Ponto> ArvoPerimetro;

public:
    solucaoPerimetro(int qtd);

    void adicionarArvore(int x, int y);

    double menorPerimetro();

    bool colineares(Ponto p1, Ponto p2, Ponto p3);

    double distancia(Ponto p1, Ponto p2);

    Resultado particiona(std::vector<Ponto> conjuntoX,std::vector<Ponto> conjuntoY);

    std::vector<size_t> getnumArvore();

    void OrdenaX(std::vector<Ponto> &Conjunto);
    void OrdenaY(std::vector<Ponto> &Conjunto);
};

#endif
