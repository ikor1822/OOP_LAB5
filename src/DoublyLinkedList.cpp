#include "DoublyLinkedList.h"

template<typename T>
void DoublyLinkedList<T>::push_back(const T& value) {
    Node* new_node = allocator.allocate(1);
    allocator.construct(new_node, value, tail, nullptr);
    
    if (tail) {
        tail->next = new_node;
    } else {
        head = new_node;
    }
    tail = new_node;
    size_++;
}

template<typename T>
void DoublyLinkedList<T>::push_front(const T& value) {
    Node* new_node = allocator.allocate(1);
    allocator.construct(new_node, value, nullptr, head);
    
    if (head) {
        head->prev = new_node;
    } else {
        tail = new_node;
    }
    head = new_node;
    size_++;
}

template<typename T>
void DoublyLinkedList<T>::pop_back() {
    if (!tail) return;
    
    Node* to_delete = tail;
    tail = tail->prev;
    
    if (tail) {
        tail->next = nullptr;
    } else {
        head = nullptr;
    }
    
    allocator.destroy(to_delete);
    allocator.deallocate(to_delete, 1);
    size_--;
}

template<typename T>
void DoublyLinkedList<T>::pop_front() {
    if (!head) return;
    
    Node* to_delete = head;
    head = head->next;
    
    if (head) {
        head->prev = nullptr;
    } else {
        tail = nullptr;
    }
    
    allocator.destroy(to_delete);
    allocator.deallocate(to_delete, 1);
    size_--;
}

template<typename T>
void DoublyLinkedList<T>::clear() {
    while (!empty()) {
        pop_front();
    }
}

template<typename T>
void DoublyLinkedList<T>::print() const {
    Node* current = head;
    std::cout << "List: ";
    while (current) {
        std::cout << current->data << " ";
        current = current->next;
    }
    std::cout << std::endl;
}

// Явные инстанциации для часто используемых типов
template class DoublyLinkedList<int>;
template class DoublyLinkedList<double>;
template class DoublyLinkedList<std::string>;