#ifndef DOUBLY_LINKED_LIST_H
#define DOUBLY_LINKED_LIST_H

#include <memory_resource>
#include <iostream>


template<typename T>
class DoublyLinkedList {
private:
    struct Node {
        T data;
        Node* prev;
        Node* next;
        Node(const T& value, Node* previous = nullptr, Node* next_node = nullptr)
            : data(value), prev(previous), next(next_node) {}
    };

    Node* head;
    Node* tail;
    size_t size_;
    std::pmr::polymorphic_allocator<Node> allocator;

public:
    class Iterator {
    private:
        Node* current_node;

    public:
        using iterator_category = std::forward_iterator_tag;
        using value_type = T;
        using difference_type = std::ptrdiff_t;
        using pointer = T*;
        using reference = T&;
        Iterator(Node* node = nullptr) : current_node(node) {}
        reference operator*() const { return current_node->data; }
        pointer operator->() const { return &current_node->data; }
        Iterator& operator++() {
            current_node = current_node->next;
            return *this;
        }
        Iterator operator++(int) {
            Iterator temp = *this;
            current_node = current_node->next;
            return temp;
        }
        bool operator==(const Iterator& other) const { 
            return current_node == other.current_node; 
        }
        
        bool operator!=(const Iterator& other) const { 
            return current_node != other.current_node; 
        }
    };
    DoublyLinkedList(std::pmr::memory_resource* memory_resource = nullptr) 
        : head(nullptr), tail(nullptr), size_(0), allocator(memory_resource) {}
    ~DoublyLinkedList() { clear(); }
    void push_back(const T& value);
    void push_front(const T& value);
    void pop_back();
    void pop_front();
    void clear();
    Iterator begin() { return Iterator(head); }
    Iterator end() { return Iterator(nullptr); }
    bool empty() const { return size_ == 0; }
    size_t size() const { return size_; }
    void print() const;
};

#endif