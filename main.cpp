#include "SparseVector.h"
#include <iostream>
#include <cassert>

using namespace std;

void test_constructor() {
    cout << "1. Testing constructor... ";
    Sparse_vector v(10);
    assert(v.get_size() == 10);
    
    for (int i = 0; i < 10; i++) {
        assert(v.get_elem(i) == 0);
    }
    cout << "PASSED!" << endl;
}

void test_basic_operations() {
    cout << "2. Testing basic operations... ";
    Sparse_vector v(5);
    
    
    v.add_elem(1, 10);
    v.add_elem(3, 20);
    v.add_elem(4, 30);
    
    
    assert(v.get_elem(0) == 0);
    assert(v.get_elem(1) == 10);
    assert(v.get_elem(2) == 0);
    assert(v.get_elem(3) == 20);
    assert(v.get_elem(4) == 30);
    
    
    v.add_elem(1, 15);
    assert(v.get_elem(1) == 15);
    
    
    v.add_elem(3, 0);
    assert(v.get_elem(3) == 0);
    
    cout << "PASSED!" << endl;
}

void test_edge_cases() {
    cout << "3. Testing edge cases... ";
    Sparse_vector v(3);
    
   
    assert(v.get_elem(-1) == 0);
    assert(v.get_elem(5) == 0);
    

    v.add_elem(-1, 10);
    v.add_elem(5, 20);
    assert(v.get_elem(-1) == 0);
    assert(v.get_elem(5) == 0);
    

    v.add_elem(1, 0);
    assert(v.get_elem(1) == 0);
    
    cout << "PASSED!" << endl;
}

void test_copy_constructor() {
    cout << "4. Testing copy constructor... ";
    Sparse_vector original(5);
    original.add_elem(1, 10);
    original.add_elem(3, 20);
    original.add_elem(4, 30);
    
  
    Sparse_vector copy(original);
    
   
    assert(copy.get_size() == 5);
    assert(copy.get_elem(1) == 10);
    assert(copy.get_elem(3) == 20);
    assert(copy.get_elem(4) == 30);
    
   
    original.add_elem(1, 999);  
    assert(copy.get_elem(1) == 10); 
    
    copy.add_elem(3, 888); 
    assert(original.get_elem(3) == 20);  
    
    cout << "PASSED!" << endl;
}

void test_assignment_operator() {
    cout << "5. Testing assignment operator... ";
    Sparse_vector v1(5), v2(5);
    v1.add_elem(1, 10);
    v1.add_elem(3, 20);
    
    
    v2 = v1;
    

    assert(v2.get_size() == 5);
    assert(v2.get_elem(1) == 10);
    assert(v2.get_elem(3) == 20);
    
    
    v1.add_elem(1, 999);
    assert(v2.get_elem(1) == 10);
    
    
    v2 = v2;
    assert(v2.get_elem(1) == 10);  
    
    cout << "PASSED!" << endl;
}

void test_addition() {
    cout << "6. Testing addition... ";
    Sparse_vector v1(5), v2(5);
    v1.add_elem(1, 10);
    v1.add_elem(3, 20);
    v2.add_elem(1, 5);
    v2.add_elem(2, 15);
    v2.add_elem(4, 25);
    
    
    Sparse_vector result1 = v1 + v2;
    assert(result1.get_elem(0) == 0);
    assert(result1.get_elem(1) == 15);  
    assert(result1.get_elem(2) == 15);  
    assert(result1.get_elem(3) == 20);  
    assert(result1.get_elem(4) == 25);  
    
   
    Sparse_vector result2 = v1;
    result2 += v2;
    assert(result2.get_elem(1) == 15);
    assert(result2.get_elem(2) == 15);
    
    
    Sparse_vector small(3);
    small.add_elem(1, 5);
    result2 = v1;  
    result2 += small;
    assert(result2.get_elem(1) == 10);  
    
    cout << "PASSED!" << endl;
}

void test_subtraction() {
    cout << "7. Testing subtraction... ";
    Sparse_vector v1(5), v2(5);
    v1.add_elem(1, 10);
    v1.add_elem(3, 20);
    v2.add_elem(1, 5);
    v2.add_elem(2, 15);
    
    
    Sparse_vector result1 = v1 - v2;
    assert(result1.get_elem(0) == 0);
    assert(result1.get_elem(1) == 5);   
    assert(result1.get_elem(2) == -15); 
    assert(result1.get_elem(3) == 20);  
    
    
    Sparse_vector result2 = v1;
    result2 -= v2;
    assert(result2.get_elem(1) == 5);
    assert(result2.get_elem(2) == -15);
    
    cout << "PASSED!" << endl;
}

void test_comparison_operators() {
    cout << "8. Testing comparison operators... ";
    Sparse_vector v1(5), v2(5), v3(5), v4(4);
    
    v1.add_elem(1, 10);
    v1.add_elem(3, 20);
    
    v2.add_elem(1, 10);
    v2.add_elem(3, 20);
    
    v3.add_elem(1, 10);
    v3.add_elem(3, 25);  
    
    
    assert(v1 == v2);
    assert(!(v1 == v3));
    
    
    assert(v1 != v3);
    assert(!(v1 != v2));
    
    
    assert(v1 != v4);
    
    cout << "PASSED!" << endl;
}

void test_complex_scenarios() {
    cout << "9. Testing complex scenarios... ";
    
    
    Sparse_vector v1(5), v2(5), v3(5);
    v1.add_elem(1, 10);
    v2.add_elem(1, 5);
    v3.add_elem(2, 15);
    
    Sparse_vector result = v1 + v2 - v3;
    assert(result.get_elem(1) == 15);  
    assert(result.get_elem(2) == -15); 
    
    
    Sparse_vector v(5);
    v.add_elem(2, 5);
    v.add_elem(2, 10);
    v.add_elem(2, 15);
    assert(v.get_elem(2) == 15);
    
    v.add_elem(2, 0);  
    assert(v.get_elem(2) == 0);
    
    cout << "PASSED!" << endl;
}

void test_memory_management() {
    cout << "10. Testing memory management... ";
    {
        Sparse_vector v1(5);
        v1.add_elem(1, 10);
        v1.add_elem(2, 20);
        v1.add_elem(3, 30);
        
       
        Sparse_vector v2 = v1;
        Sparse_vector v3(v1);
        
        
        Sparse_vector v4(5);
        v4 = v1;
        
       
    } 
    
    cout << "PASSED!" << endl;
}

int main() {
    cout << "=== STARTING SPARSE VECTOR TESTS ===" << endl;
    cout << endl;
    
    try {
        test_constructor();
        test_basic_operations();
        test_edge_cases();
        test_copy_constructor();
        test_assignment_operator();
        test_addition();
        test_subtraction();
        test_comparison_operators();
        test_complex_scenarios();
        test_memory_management();
        
        cout << endl;
        cout << "=== ALL TESTS PASSED! ===" << endl;
        cout << "Your SparseVector implementation is correct and ready for submission!" << endl;
        
    } catch (const exception& e) {
        cout << "TEST FAILED: " << e.what() << endl;
        return 1;
    }
    
    return 0;
}