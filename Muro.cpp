#include "Muro.hpp"

// construtor que recebe quantidade de pilhas
SolucaoMuro::SolucaoMuro(int qtd)
{
    this->_qtdPilha = qtd;
}

// adiciona quantidade de blocos em cada pilha
void SolucaoMuro::adicionaqtdBlocos(long long n)
{
    pilhas.push_back(n);
}

/**  Ela percorre as pilhas da esquerda e da direita para determinar até que ponto é possível
 formar um triângulo em cada posição, e retorna a altura máxima que esse triângulo pode alcançar. **/
int SolucaoMuro::AlturaDoTriangulo()
{
    std::vector<long long> left(_qtdPilha);
    std::vector<long long> right(_qtdPilha);

    left[0] = 1;
    right[_qtdPilha - 1] = 1;

    for (int i = 1; i < _qtdPilha; i++)
    {
        if (left[i - 1] < pilhas[i])
        {
            left[i] = left[i - 1] + 1;
        }
        else
        {
            left[i] = pilhas[i];
        }
    }

    for (int i = _qtdPilha - 2; i >= 0; i--)
    {
        if (right[i + 1] < pilhas[i])
        {
            right[i] = right[i + 1] + 1;
        }
        else
        {
            right[i] = pilhas[i];
        }
    }

    std::vector<long long> triangulo(_qtdPilha);

    for (int i = 0; i < _qtdPilha; i++)
    {
        if (right[i] < left[i])
        {
            triangulo[i] = right[i];
        }
        else
        {
            triangulo[i] = left[i];
        }
    }

    long long alturaMax = triangulo[0];

    for (int i = 1; i < _qtdPilha; i++)
    {
        if (alturaMax < triangulo[i])
        {
            alturaMax = triangulo[i];
        }
    }

    return int(alturaMax);
}

