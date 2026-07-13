#ifndef LIST_HPP
#define LIST_HPP

#include <iostream>
#include <utility> 

template <typename T>
class List{
public:
    using pointer = T*;
    using valueType = T;
    using reference = T&;
    using sizeType = size_t; 

private:
    struct ListNode
    {
        ListNode* prev;
        ListNode* next;
        valueType data;
        ListNode(): prev(nullptr), next(nullptr), data(T()){}
    };
    
    ListNode* sentinel;
    sizeType size;

public:
    explicit List noexcept(): size(0){
        sentinel = new ListNode;
        sentinel->prev = sentinel;
        sentinel->next = sentinel;
    }
    
    ~List(){
        clear();
        
    }
    void push_back(valueType&& value){
    }
    void clear(){

    }
};


#endif