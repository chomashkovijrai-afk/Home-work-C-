#include "SparseVector.h"
#include <iostream>

int main() {
    Sparse_vector v(5);
    v.add_elem(1, 10);
    v.add_elem(3, 20);

    std::cout << "v[1] = " << v.get_elem(1) << "\n";
    std::cout << "v[3] = " << v.get_elem(3) << "\n";
    return 0;
}
