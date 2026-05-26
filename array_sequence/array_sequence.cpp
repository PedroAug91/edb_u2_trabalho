#include <iostream>

class ArraySequence
{
public:
    int *data;
    int size;
    int capacity;

    ArraySequence(int capacity = 4)
    {
        this->capacity = capacity;
        this->size = 0;
        this->data = new int[this->capacity];
    }

    ~ArraySequence()
    {
        delete[] this->data;
    }

    void resize()
    {
        this->capacity = this->capacity * 2;
        int *new_data = new int[this->capacity];

        for (int i = 0; i < this->size; i++)
        {
            new_data[i] = this->data[i];
        }

        delete[] this->data;
        this->data = new_data;
    }

    void pushBack(int value)
    {
        if (this->size == this->capacity)
        {
            this->resize();
        }

        this->data[this->size] = value;
        this->size++;
    }

    void pushFront(int value)
    {
        if (this->size == this->capacity)
        {
            this->resize();
        }

        for (int i = this->size; i > 0; i--)
        {
            this->data[i] = this->data[i - 1];
        }

        this->data[0] = value;
        this->size++;
    }

    void insert(int pos, int value)
    {
        if (pos < 0 || pos > this->size)
        {
            std::cout << "Erro: posicao " << pos << " fora dos limites.\n";
            return;
        }

        if (this->size == this->capacity)
        {
            this->resize();
        }

        for (int i = this->size; i > pos; i--)
        {
            this->data[i] = this->data[i - 1];
        }

        this->data[pos] = value;
        this->size++;
    }

    void remove(int pos)
    {
        if (pos < 0 || pos >= this->size)
        {
            std::cout << "Erro: posicao " << pos << " fora dos limites.\n";
            return;
        }

        for (int i = pos; i < this->size - 1; i++)
        {
            this->data[i] = this->data[i + 1];
        }

        this->size--;
    }

    int find(int value)
    {
        for (int i = 0; i < this->size; i++)
        {
            if (this->data[i] == value)
            {
                return i;
            }
        }

        return -1;
    }

    int getSize()
    {
        return this->size;
    }

    void print()
    {
        std::cout << "ArraySequence [" << this->size << "/" << this->capacity << "]: [";

        for (int i = 0; i < this->size; i++)
        {
            std::cout << this->data[i];
            if (i < this->size - 1)
            {
                std::cout << ", ";
            }
        }

        std::cout << "]\n";
    }
};

int main(void)
{
    ArraySequence *seq = new ArraySequence();

    std::cout << "-- Inserindo valores no final: 10, 20, 30, 40 --\n";
    seq->pushBack(10);
    seq->pushBack(20);
    seq->pushBack(30);
    seq->pushBack(40);
    seq->print();

    std::cout << "\n-- Inserindo 5 no inicio --\n";
    seq->pushFront(5);
    seq->print();

    std::cout << "\n-- Inserindo 25 no meio (posicao 3) --\n";
    seq->insert(3, 25);
    seq->print();

    std::cout << "\n-- Removendo elemento na posicao 2 --\n";
    seq->remove(2);
    seq->print();

    std::cout << "\n-- Estrutura final --\n";
    seq->print();

    std::cout << "\n-- Buscando valor 25 --\n";
    int idx = seq->find(25);
    if (idx != -1)
    {
        std::cout << "Valor 25 encontrado na posicao " << idx << ".\n";
    }
    else
    {
        std::cout << "Valor 25 nao encontrado.\n";
    }

    std::cout << "\n-- Buscando valor 99 --\n";
    idx = seq->find(99);
    if (idx != -1)
    {
        std::cout << "Valor 99 encontrado na posicao " << idx << ".\n";
    }
    else
    {
        std::cout << "Valor 99 nao encontrado.\n";
    }

    std::cout << "\n-- Tamanho atual: " << seq->getSize() << " --\n";

    std::cout << "\n-- Teste de posicao invalida --\n";
    seq->insert(99, 0);
    seq->remove(-1);

    delete seq;
    return 0;
}
