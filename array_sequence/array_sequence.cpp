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
};

int main(void)
{
    ArraySequence *seq = new ArraySequence();
    seq->pushBack(10);
    seq->pushBack(20);
    delete seq;
    return 0;
}
