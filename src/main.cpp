#include "FixedMemoryResource.h"
#include "DoublyLinkedList.h"
#include <iostream>
#include <string>

void demo_memory() {
    FixedMemoryResource memory_manager(1024, 64);
    
    std::cout << "Всего блоков: " << memory_manager.get_total_blocks() << "\n";
    std::cout << "Свободно блоков: " << memory_manager.get_available_blocks() << "\n";

    void* block1 = memory_manager.allocate(32, 8);
    void* block2 = memory_manager.allocate(16, 8);
    void* block3 = memory_manager.allocate(64, 8);
    
    std::cout << "После выделения 3 блоков свободно: " 
              << memory_manager.get_available_blocks() << "\n";

    memory_manager.deallocate(block1, 32, 8);
    memory_manager.deallocate(block2, 16, 8);
    
    std::cout << "После освобождения 2 блоков свободно: " 
              << memory_manager.get_available_blocks() << "\n";

    void* block4 = memory_manager.allocate(32, 8);
    std::cout << "После повторного выделения свободно: " 
              << memory_manager.get_available_blocks() << "\n";

    memory_manager.deallocate(block3, 64, 8);
    memory_manager.deallocate(block4, 32, 8);
}

void demo_list_with_allocator() {
    FixedMemoryResource memory_manager(2048, 128);
    DoublyLinkedList<int> list(&memory_manager);
    for (int i = 1; i <= 5; i++) {
        list.push_back(i * 10);
        list.push_front(i);
    }
    
    std::cout << "Размер списка: " << list.size() << "\n";
    list.print();
    std::cout << "Обход с помощью итератора: ";
    for (auto it = list.begin(); it != list.end(); ++it) {
        std::cout << *it << " ";
    }
    std::cout << "\n";
    for (const auto& element : list) {
        std::cout << element << " ";
    }
    std::cout << "\n";
    list.pop_front();
    list.pop_back();
    std::cout << "После удаления первого и последнего: ";
    list.print();
}

void demo_string_list() {
    FixedMemoryResource memory_manager(4096, 256);
    DoublyLinkedList<std::string> string_list(&memory_manager);
    string_list.push_back("Привет");
    string_list.push_back("мир");
    string_list.push_back("это");
    string_list.push_back("C++");
    string_list.push_back("итераторы");
    
    std::cout << "Список строк: ";
    for (const auto& str : string_list) {
        std::cout << str << " ";
    }
    std::cout << "\n";
}

int main() {    
    demo_memory();
    demo_list_with_allocator();
    demo_string_list();
    return 0;
}