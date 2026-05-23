#include <iostream>

class Sequencia
{
public:
    int *dados;
    int tamanho;
    int capacidade;

    Sequencia(int capacidade = 4)
    {
        this->capacidade = capacidade;
        this->tamanho = 0;
        this->dados = new int[this->capacidade];
    }

    ~Sequencia()
    {
        delete[] this->dados;
    }
};

int main(void)
{
    Sequencia *s = new Sequencia();
    delete s;
    return 0;
}
