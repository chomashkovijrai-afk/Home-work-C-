#include <iostream>
#include <string>
#include <cassert>

// Включаем ваш заголовочный файл
// Если сохранили как Heap.h:
#include "heap.h"

using namespace std;

void testEmptyHeap() {
    cout << "=== Test 1: Empty Heap ===" << endl;
    Heap<int, 5> heap;
    
    assert(heap.isEmpty() == true);
    assert(heap.isFull() == false);
    assert(heap.size() == 0);
    
    cout << "✓ isEmpty() works" << endl;
    cout << "✓ isFull() works" << endl;
    cout << "✓ size() works" << endl;
}

void testInsertAndGetMin() {
    cout << "\n=== Test 2: Insert and GetMin ===" << endl;
    Heap<int, 5> heap;
    
    heap.insert(10);
    assert(heap.getMin() == 10);
    assert(heap.size() == 1);
    cout << "✓ Inserted 10, min is 10" << endl;
    
    heap.insert(5);
    assert(heap.getMin() == 5);
    assert(heap.size() == 2);
    cout << "✓ Inserted 5, min is now 5" << endl;
    
    heap.insert(15);
    assert(heap.getMin() == 5);  
    assert(heap.size() == 3);
    cout << "✓ Inserted 15, min is still 5" << endl;
    
    heap.insert(3);
    assert(heap.getMin() == 3);
    cout << "✓ Inserted 3, min is now 3" << endl;
    
    heap.insert(7);
    assert(heap.getMin() == 3);
    assert(heap.size() == 5);
    assert(heap.isFull() == true);
    cout << "✓ Inserted 7, heap is now full" << endl;
}

void testExtractMin() {
    cout << "\n=== Test 3: ExtractMin ===" << endl;
    Heap<int, 6> heap;
    
    
    heap.insert(20);
    heap.insert(10);
    heap.insert(30);
    heap.insert(5);
    heap.insert(15);
    heap.insert(25);
    
    cout << "Extracting in order: ";
    int prev = heap.extractMin();
    cout << prev << " ";
    assert(prev == 5);
    
    while (!heap.isEmpty()) {
        int current = heap.extractMin();
        cout << current << " ";
        assert(current >= prev);  
        prev = current;
    }
    cout << endl;
    cout << "✓ All elements extracted in ascending order" << endl;
    assert(heap.isEmpty() == true);
}

void testWithStrings() {
    cout << "\n=== Test 4: Heap with Strings ===" << endl;
    Heap<string, 5> heap;
    
    heap.insert("zebra");
    heap.insert("apple");
    heap.insert("banana");
    heap.insert("cherry");
    heap.insert("date");
    
    cout << "Words in alphabetical order: ";
    assert(heap.getMin() == "apple");
    cout << heap.extractMin() << " ";  
    
    assert(heap.getMin() == "banana");
    cout << heap.extractMin() << " ";  
    
    assert(heap.getMin() == "cherry");
    cout << heap.extractMin() << " ";  
    
    assert(heap.getMin() == "date");
    cout << heap.extractMin() << " ";  
    
    assert(heap.getMin() == "zebra");
    cout << heap.extractMin() << " ";  
    
    cout << endl;
    cout << "✓ Strings sorted alphabetically" << endl;
    assert(heap.isEmpty() == true);
}

void testExceptions() {
    cout << "\n=== Test 5: Exceptions ===" << endl;
    
    
    Heap<int, 2> smallHeap;
    smallHeap.insert(1);
    smallHeap.insert(2);
    
    try {
        smallHeap.insert(3);
        cout << "✗ ERROR: Should have thrown overflow_error!" << endl;
        assert(false);  
    } catch (const overflow_error& e) {
        cout << "✓ Correctly caught overflow_error: " << e.what() << endl;
    }
    
    
    Heap<int, 3> emptyHeap;
    try {
        emptyHeap.extractMin();
        cout << "✗ ERROR: Should have thrown underflow_error!" << endl;
        assert(false);
    } catch (const underflow_error& e) {
        cout << "✓ Correctly caught underflow_error: " << e.what() << endl;
    }
    
    
    Heap<int, 3> anotherEmptyHeap;
    try {
        anotherEmptyHeap.getMin();
        cout << "✗ ERROR: Should have thrown underflow_error!" << endl;
        assert(false);
    } catch (const underflow_error& e) {
        cout << "✓ Correctly caught underflow_error: " << e.what() << endl;
    }
}

void testComplexScenario() {
    cout << "\n=== Test 6: Complex Scenario ===" << endl;
    Heap<int, 10> heap;
    
    
    heap.insert(50);
    heap.insert(20);
    heap.insert(80);
    
    assert(heap.extractMin() == 20);  
    assert(heap.getMin() == 50);      
    
    heap.insert(10);                  
    assert(heap.getMin() == 10);
    
    heap.insert(30);
    heap.insert(40);
    
    assert(heap.extractMin() == 10);
    assert(heap.extractMin() == 30);
    assert(heap.extractMin() == 40);
    assert(heap.extractMin() == 50);
    assert(heap.extractMin() == 80);
    
    assert(heap.isEmpty() == true);
    cout << "✓ Complex insert/extract sequence works correctly" << endl;
}

void testHeapProperty() {
    cout << "\n=== Test 7: Heap Property Verification ===" << endl;
    Heap<int, 7> heap;
    

    int values[] = {9, 4, 7, 1, 3, 6, 2};
    for (int val : values) {
        heap.insert(val);
    }
    
    int expected[] = {1, 2, 3, 4, 6, 7, 9};
    
    cout << "Extracted order: ";
    for (int i = 0; i < 7; i++) {
        int extracted = heap.extractMin();
        cout << extracted << " ";
        assert(extracted == expected[i]);
    }
    cout << endl;
    cout << "✓ Heap property maintained correctly" << endl;
}

int main() {
    cout << "========== HEAP TEST SUITE ==========\n" << endl;
    
    try {
        testEmptyHeap();
        testInsertAndGetMin();
        testExtractMin();
        testWithStrings();
        testExceptions();
        testComplexScenario();
        testHeapProperty();
        
        cout << "\n=====================================" << endl;
        cout << "✅ ALL TESTS PASSED SUCCESSFULLY!" << endl;
        cout << "=====================================" << endl;
        
    } catch (const exception& e) {
        cout << "\n❌ TEST FAILED: " << e.what() << endl;
        return 1;
    }
    
    return 0;
}