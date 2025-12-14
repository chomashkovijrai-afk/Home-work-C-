
#ifndef SPARSEVECTOR_H
#define SPARSEVECTOR_H

// создали структуру, которая обозначает элемент вектора
// пример, вектор [5,32,1] для этого вектора, нод1 хранит:
// индекс 0
// значение 5
// указание на следующий элемент; и еще 2 нода для 32 и для 1
struct Node{
    int index;
    int value;
    Node* next;
    Node(int ind, int val, Node* nex = nullptr);
};


//создали класс нашего улучшеного вектора, который имеет
//размер и указатель на первый элемент
//(этого нам достаточно, чтобы реализовать функционал)
class Sparse_vector{
private:
    int size;
    Node* head;
public:
//конструкторы и диструктор
//1 конструктор обычный, 2 чтоб копировать векторы
    Sparse_vector(int size); 
    Sparse_vector(const Sparse_vector& other);
    ~Sparse_vector();


// функионал
    int get_size() const;
    int get_elem(int ind) const;
    
    void add_elem(int ind, int val);

    Sparse_vector& operator=(const Sparse_vector& other);
    Sparse_vector& operator+=(const Sparse_vector& other);
    Sparse_vector& operator-=(const Sparse_vector& other);
    Sparse_vector operator+(const Sparse_vector& other)const;
    Sparse_vector operator-(const Sparse_vector& other)const;
    bool operator==(const Sparse_vector& other) const;
    bool operator!=(const Sparse_vector& other) const;


//pomosch
    void clear();
    void copy_from(const Sparse_vector& other);
};
#endif