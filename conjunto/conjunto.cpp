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
};

int main(void)
{
    Set *a = new Set();
    delete a;
    return 0;
}
