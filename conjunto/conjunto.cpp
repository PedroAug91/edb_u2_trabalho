#include <iostream>

class Set
{
public:
    int *data;
    int size;
    int capacity;

    Set(int capacity = 4)
    {
        this->capacity = capacity;
        this->size = 0;
        this->data = new int[this->capacity];
    }

    Set(const Set &other)
    {
        this->capacity = other.capacity;
        this->size = other.size;
        this->data = new int[this->capacity];

        for (int i = 0; i < this->size; i++)
        {
            this->data[i] = other.data[i];
        }
    }

    ~Set()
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

    bool contains(int elem)
    {
        for (int i = 0; i < this->size; i++)
        {
            if (this->data[i] == elem)
            {
                return true;
            }
        }

        return false;
    }

    void add(int elem)
    {
        if (this->contains(elem))
        {
            std::cout << "Elemento " << elem << " ja existe no conjunto.\n";
            return;
        }

        if (this->size == this->capacity)
        {
            this->resize();
        }

        this->data[this->size] = elem;
        this->size++;
    }

    void remove(int elem)
    {
        for (int i = 0; i < this->size; i++)
        {
            if (this->data[i] == elem)
            {
                for (int j = i; j < this->size - 1; j++)
                {
                    this->data[j] = this->data[j + 1];
                }

                this->size--;
                return;
            }
        }

        std::cout << "Elemento " << elem << " nao encontrado no conjunto.\n";
    }

    Set set_union(Set &other)
    {
        Set result(*this);

        for (int i = 0; i < other.size; i++)
        {
            result.add(other.data[i]);
        }

        return result;
    }

    Set intersection(Set &other)
    {
        Set result;

        for (int i = 0; i < this->size; i++)
        {
            if (other.contains(this->data[i]))
            {
                result.add(this->data[i]);
            }
        }

        return result;
    }

    void print()
    {
        std::cout << "{ ";

        for (int i = 0; i < this->size; i++)
        {
            std::cout << this->data[i];
            if (i < this->size - 1)
            {
                std::cout << ", ";
            }
        }

        std::cout << " }\n";
    }
};

int main(void)
{
    Set *a = new Set();
    a->add(1);
    a->add(2);
    a->add(3);
    a->add(5);

    Set *b = new Set();
    b->add(3);
    b->add(4);
    b->add(5);
    b->add(6);

    std::cout << "-- Conjunto A --\n";
    a->print();

    std::cout << "\n-- Conjunto B --\n";
    b->print();

    std::cout << "\n-- Uniao (A U B) --\n";
    Set u = a->set_union(*b);
    u.print();

    std::cout << "\n-- Intersecao (A n B) --\n";
    Set inter = a->intersection(*b);
    inter.print();

    std::cout << "\n-- Teste de elemento duplicado --\n";
    a->add(3);

    std::cout << "\n-- Removendo elemento 2 de A --\n";
    a->remove(2);
    a->print();

    std::cout << "\n-- Removendo elemento inexistente --\n";
    a->remove(99);

    std::cout << "\n-- Contem 5 em A? " << (a->contains(5) ? "Sim" : "Nao") << " --\n";
    std::cout << "-- Contem 2 em A? " << (a->contains(2) ? "Sim" : "Nao") << " --\n";

    delete a;
    delete b;

    return 0;
}
