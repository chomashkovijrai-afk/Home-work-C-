#include "heap.h"
#include <iostream>

int main() {
    Heap<int, 5> heap;
    heap.insert(10);
    heap.insert(3);
    heap.insert(7);

    std::cout << "Min = " << heap.getMin() << "\n";
    return 0;
}

