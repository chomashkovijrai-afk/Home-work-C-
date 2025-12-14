
#include <iostream>
#include <stdexcept>
#include <string>
#include <algorithm> 
using namespace std;



template <typename T, int maxSize>
class Heap{
    private:
    T data[maxSize];
    int currentSize;

    public:
    //konstruktor
    Heap(): currentSize(0){}

    //bazovie metodi
    bool isEmpty() const{
        return (currentSize == 0);
    }

    bool isFull() const{
        return (currentSize == maxSize);
    }

    int size() const{
        return currentSize;
    }


    //dobavlenie elementa v kuchu
    void insert(const T& value){
        if (isFull()){
            throw overflow_error("Heap is full!");
        }


        int index = currentSize;
        data[index] = value;
        currentSize += 1;

        
        while (index > 0){
            int parent_index = (index - 1) / 2;
            if (data[index] < data[parent_index]){
                swap(data[index], data[parent_index]);
                index = parent_index;
            }else break;
        }
    }



    //izvlechenie vershini kuchi
    T extractMin(){
        if (isEmpty()){
            throw underflow_error("heap is empty!");
        }

        T result = data[0];
        currentSize -= 1;
        data[0] = data[currentSize];

        int index = 0;
        while (true){
            int left_d = 2 * index + 1;
            int right_d = 2 * index + 2;
            int most_small_index = index;

            if (left_d < currentSize && data[left_d] < data[most_small_index]){
                most_small_index = left_d;
            }

            if (right_d < currentSize && data[right_d] < data[most_small_index]){
                most_small_index = right_d;
            }

            
            if (most_small_index == index){
                break;
            }
            swap(data[index], data[most_small_index]);
            index = most_small_index;
        }
        return result;
        
    }



    //prosmotr vershini bez izmenenij
    T getMin()const {
        if (isEmpty()){
            throw underflow_error("heap is empty!");
        }

    return data[0];
    }
};