
#include "SparseVector.h"
#include <iostream>

// konstruktor Node
Node::Node(int ind, int val, Node* nex)
    :index(ind), value(val), next(nex){}



// konstruktor vektora(obichnij)
Sparse_vector::Sparse_vector(int siz)
    :size(siz), head(nullptr){}



// konstruktor dlya kopij
Sparse_vector::Sparse_vector(const Sparse_vector& other)
    :size(other.size), head(nullptr){
    copy_from(other);
    }



// destruktor
Sparse_vector::~Sparse_vector(){
    clear();
}




// method get_size (nujen dlya polucheniya kol-va
// elementov v vectore)
int Sparse_vector::get_size() const{
    return size;
}





// method get_elem (nujen dlya polucheniya 
// znacheniya elementa po indexu)

int Sparse_vector::get_elem(int ind) const{
    if (ind < 0 || ind >= size) return 0; //proverka na plohoj index

    Node* current = head;
    while(current != nullptr){

        if(current->index == ind){
            return current->value;
        }

        if (current->index > ind){
            break;
        }
        current = current ->next;
    }
    return 0;
        
}







void Sparse_vector:: add_elem(int ind, int val){
    if (ind < 0 || ind >= size) return; //proverka na plohoj index

    Node* current = head;
    Node* prev = nullptr;

//idem po nashim yzlam do togo momenta poka index uzla kotorij
//mi hotim vstavit ne stane menshe ili raven inexa uzla na kotorom
//ostanovilis
    while (current != nullptr && current->index < ind){
        prev = current;
        current = current->next;
    }
    

//poyasnenie:
//situaciya kogda mi menyaem suchestvuuchij uzel
//esli menyaem na 0(udalyaem) to pered udaleniem
//svyazivaem mejdu soboj vectori kotorie teper sosedi
//esli menyaem ne na 0, to prosto perezpisivaem znachenie
    if (current != nullptr && current->index == ind){
        if (val == 0){
            if (prev == nullptr){
                head = current->next;
            }else{
                prev->next = current->next;
            }
            delete current;
        }else{
            current->value = val;
        }
    }else if(val != 0){
        Node* new_node = new Node(ind, val, current);
        if (prev == nullptr){
            head = new_node;
        }else{
            prev->next = new_node;
        }
    }

//poyasnenie 
//situaciya kogda mi dobavlayem novij nenulevoq uzel
//(esli v nash vector dobavit novij nulevoj uzel nichego ne izmenitsa)
//esli dobavili v nachalo ukazivaem chto dlya vectora teper eto
//novij pervij uzel(head)
//esli dopavlayem v seredinu ili konec - soedinaem ego s prediduscim uzlom

}











//operator =
Sparse_vector& Sparse_vector::operator=(const Sparse_vector& other){
    if (this != &other){
        clear();
        size = other.size;
        copy_from(other);
    }
    return *this;
}




//operator +=
Sparse_vector& Sparse_vector::operator+=(const Sparse_vector& other){
    if (size != other.size){
        return *this;
    }

    Node* otherCur = other.head;
    while (otherCur != nullptr){
        int newValue = get_elem(otherCur->index) + otherCur->value;
        add_elem(otherCur->index, newValue);
        otherCur = otherCur->next;
    }
    return *this;
}


//operator -=
Sparse_vector& Sparse_vector:: operator-=(const Sparse_vector& other){
    if (size != other.size){
        return *this;
    }

    Node* otherCur = other.head;
    while(otherCur != nullptr){
        int newValue = get_elem(otherCur->index) - otherCur->value;
        add_elem(otherCur->index, newValue);
        otherCur = otherCur->next;
    }
    return *this;
}

//operator +
Sparse_vector Sparse_vector::operator+(const Sparse_vector& other)const{
    Sparse_vector result(*this);
    result += other;
    return result;
}


//operator -
Sparse_vector Sparse_vector::operator-(const Sparse_vector& other)const{
    Sparse_vector result(*this);
    result -= other;
    return result;
}


//operator ==
bool Sparse_vector::operator==(const Sparse_vector& other)const{
    if (size != other.size) return false;
    Sparse_vector chek = *this - other;
    if (chek.head == nullptr){
        return true;
    }else{
        return false;
    }
    
}



//operator !=
bool Sparse_vector::operator!=(const Sparse_vector& other)const{
    return !(*this == other);
    
}



//method clear
//nujen dlya udaleniya vectora
void Sparse_vector::clear(){
    Node* cur = head;
    while(cur != nullptr){
        Node* next = cur->next;
        delete cur;
        cur = next;
    }
    head = nullptr;
}



//method dlya copij vectora
void Sparse_vector::copy_from(const Sparse_vector& other){
    if (other.head == nullptr) return;



    head = new Node(other.head->index, other.head->value);

    Node* cur = head;
    Node* kstl = other.head->next;

    while(kstl != nullptr){
        cur->next = new Node(kstl->index, kstl->value);
        cur = cur->next;
        kstl = kstl ->next;
    }

}
//tut podvoh
//nelzya prosto v argumentah ykazt next
//potomuchto togda vector kopiya svyajetsa cherez next 
//s originalnim vectorom
//poetome mi ostorojno stroim ot golovi
//novij vector
