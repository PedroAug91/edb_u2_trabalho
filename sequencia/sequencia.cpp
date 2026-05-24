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

    void remover(int pos)
    {
        if (pos < 0 || pos >= this->tamanho)
        {
            std::cout << "Erro: posicao " << pos << " fora dos limites.\n";
            return;
        }

        for (int i = pos; i < this->tamanho - 1; i++)
        {
            this->dados[i] = this->dados[i + 1];
        }

        this->tamanho--;
    }

    int obter(int pos)
    {
        if (pos < 0 || pos >= this->tamanho)
        {
            std::cout << "Erro: posicao " << pos << " fora dos limites.\n";
            return -1;
        }

        return this->dados[pos];
    }

    void imprimir()
    {
        std::cout << "Sequencia [" << this->tamanho << "/" << this->capacidade << "]: [";

        for (int i = 0; i < this->tamanho; i++)
        {
            std::cout << this->dados[i];
            if (i < this->tamanho - 1)
            {
                std::cout << ", ";
            }
        }

        std::cout << "]\n";
    }
};

int main(void)
{
    Sequencia *s = new Sequencia();

    std::cout << "-- Inserindo 10 elementos --\n";
    for (int i = 0; i < 10; i++)
    {
        s->inserir(i, (i + 1) * 10);
    }
    s->imprimir();

    std::cout << "\n-- Sequencia antes da remocao --\n";
    s->imprimir();

    std::cout << "\n-- Removendo elemento da posicao 4 --\n";
    s->remover(4);
    s->imprimir();

    std::cout << "\n-- Removendo elemento da posicao 6 --\n";
    s->remover(6);
    s->imprimir();

    std::cout << "\n-- Sequencia apos as remocoes --\n";
    s->imprimir();

    std::cout << "\n-- Obtendo elemento na posicao 2: " << s->obter(2) << " --\n";

    std::cout << "\n-- Teste de posicao invalida --\n";
    s->inserir(99, 0);
    s->remover(-1);
    s->obter(50);

    delete s;
    return 0;
}
