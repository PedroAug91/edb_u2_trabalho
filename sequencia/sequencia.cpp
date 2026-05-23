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

    void redimensionar()
    {
        this->capacidade = this->capacidade * 2;
        int *novo = new int[this->capacidade];

        for (int i = 0; i < this->tamanho; i++)
        {
            novo[i] = this->dados[i];
        }

        delete[] this->dados;
        this->dados = novo;
    }

    void inserir(int pos, int elem)
    {
        if (pos < 0 || pos > this->tamanho)
        {
            std::cout << "Erro: posicao " << pos << " fora dos limites.\n";
            return;
        }

        if (this->tamanho == this->capacidade)
        {
            this->redimensionar();
        }

        for (int i = this->tamanho; i > pos; i--)
        {
            this->dados[i] = this->dados[i - 1];
        }

        this->dados[pos] = elem;
        this->tamanho++;
    }
};

int main(void)
{
    Sequencia *s = new Sequencia();
    s->inserir(0, 10);
    s->inserir(1, 20);
    delete s;
    return 0;
}
