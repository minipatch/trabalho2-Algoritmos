#include "Arvores.hpp"

// construtor
solucaoPerimetro::solucaoPerimetro(int qtd)
{
    this->_qtdArvores = qtd;
}

// adiciona as cordenadas da arvore em um vetor
void solucaoPerimetro::adicionarArvore(int x, int y)
{
    Arvores.push_back({x, y});
}

// inicia a busca pelo menor perímetro e ordena os pontos em ordem crescente pela cordenada x e y
double solucaoPerimetro::menorPerimetro()
{
    std::vector<Ponto> pontosX = Arvores;
    std::vector<Ponto> pontosY = Arvores;

    OrdenaX(pontosX);
    OrdenaY(pontosY);

    Resultado r = particiona(pontosX, pontosY);

    ArvoPerimetro = {r.p1, r.p2, r.p3};

    return r.perimetro;
}

// verifica se os 3 arvores são colineares
bool solucaoPerimetro::colineares(Ponto p1, Ponto p2, Ponto p3)
{
    double area = fabs(p1.x * (p2.y - p3.y) + p2.x * (p1.y - p3.y) + p3.x * (p1.y - p2.y));

    if (area == 0)
    {
        return true;
    }

    else
    {
        return false;
    }
}

// calcula a distancia entre duas arvores
double solucaoPerimetro::distancia(Ponto p1, Ponto p2)
{
    double distancia = sqrt(pow(p1.x - p2.x, 2) + pow(p1.y - p2.y, 2));

    return distancia;
}

/**  Encontra o triângulo de menor perímetro via divisão e conquista,
 comparando as metades e uma faixa ao redor da linha de divisão.**/
Resultado solucaoPerimetro::particiona(std::vector<Ponto> conjuntoX,
                                       std::vector<Ponto> conjuntoY)
{
    size_t n = conjuntoX.size();

    if (n < 3)
    {
        return {std::numeric_limits<double>::infinity(), {}, {}, {}};
    }

    if (n == 3)
    {
        if (colineares(conjuntoX[0], conjuntoX[1], conjuntoX[2]))
        {
            return {std::numeric_limits<double>::infinity(), {}, {}, {}};
        }

        double a = distancia(conjuntoX[0], conjuntoX[1]);
        double b = distancia(conjuntoX[1], conjuntoX[2]);
        double c = distancia(conjuntoX[2], conjuntoX[0]);

        return {a + b + c, conjuntoX[0], conjuntoX[1], conjuntoX[2]};
    }

    size_t mid = n / 2;
    double xmid = conjuntoX[mid].x;

    std::vector<Ponto> subConjuntoAX(conjuntoX.begin(), conjuntoX.begin() + mid);
    std::vector<Ponto> subConjuntoBX(conjuntoX.begin() + mid, conjuntoX.end());

    std::vector<Ponto> SubConjuntoAY, SubConjuntoBY;

    for (size_t i = 0; i < conjuntoY.size(); i++)
    {
        if (conjuntoY[i].x <= xmid)
        {
            SubConjuntoAY.push_back(conjuntoY[i]);
        }
        else
        {
            SubConjuntoBY.push_back(conjuntoY[i]);
        }
    }

    Resultado menorA = particiona(subConjuntoAX, SubConjuntoAY);
    Resultado menorB = particiona(subConjuntoBX, SubConjuntoBY);

    Resultado menor;

    if (menorA.perimetro < menorB.perimetro)
    {
        menor = menorA;
    }

    else
    {
        menor = menorB;
    }

    std::vector<Ponto> faixa;
    for (size_t i = 0; i < conjuntoY.size(); i++)
        if (fabs(conjuntoY[i].x - xmid) < menor.perimetro)
            faixa.push_back(conjuntoY[i]);

    for (size_t i = 0; i < faixa.size(); ++i)
    {
        for (size_t j = i + 1; j < faixa.size(); ++j)
        {
            if ((faixa[j].y - faixa[i].y) >= menor.perimetro)
            {
                break;
            }

            for (size_t k = j + 1; k < faixa.size(); ++k)
            {
                if ((faixa[k].y - faixa[i].y) >= menor.perimetro)
                {
                    break;
                }
                if (!colineares(faixa[i], faixa[j], faixa[k]))
                {
                    double p = distancia(faixa[i], faixa[j]) + distancia(faixa[j], faixa[k]) + distancia(faixa[k], faixa[i]);

                    if (p < menor.perimetro)
                    {
                        menor = {p, faixa[i], faixa[j], faixa[k]};
                    }
                }
            }
        }
    }

    return menor;
}

// retorna a numeração das arvores pelas coordenadas
std::vector<size_t> solucaoPerimetro::getnumArvore()
{
    auto cmp = [](size_t a, size_t b)
    { return a > b; };

    std::priority_queue<size_t, std::vector<size_t>, decltype(cmp)> heap(cmp);

    for (size_t i = 0; i < ArvoPerimetro.size(); i++)
    {
        for (size_t j = 0; j < Arvores.size(); j++)
        {
            if (Arvores[j].x == ArvoPerimetro[i].x && Arvores[j].y == ArvoPerimetro[i].y)
            {
                heap.push(j + 1);
                break;
            }
        }
    }

    std::vector<size_t> arvoresMenPeri;
    while (!heap.empty())
    {
        arvoresMenPeri.push_back(heap.top());
        heap.pop();
    }
    return arvoresMenPeri;
}

// Ordena o conjunto em relação a x
void solucaoPerimetro::OrdenaX(std::vector<Ponto> &Conjunto)
{
    auto cmp = [](Ponto a, Ponto b)
    { return a.x > b.x; };

    std::priority_queue<Ponto, std::vector<Ponto>, decltype(cmp)> heap(cmp);

    for (size_t i = 0; i < Conjunto.size(); i++)
    {
        heap.push(Conjunto[i]);
    }

    for (size_t i = 0; i < Conjunto.size(); i++)
    {
        Conjunto[i] = heap.top();
        heap.pop();
    }
}

// ordena o conjunto em relação a y
void solucaoPerimetro::OrdenaY(std::vector<Ponto> &Conjunto)
{
    auto cmp = [](Ponto a, Ponto b)
    { return a.y > b.y; };

    std::priority_queue<Ponto, std::vector<Ponto>, decltype(cmp)> heap(cmp);

    for (size_t i = 0; i < Conjunto.size(); i++)
    {
        heap.push(Conjunto[i]);
    }

    for (size_t i = 0; i < Conjunto.size(); i++)
    {
        Conjunto[i] = heap.top();
        heap.pop();
    }
}
