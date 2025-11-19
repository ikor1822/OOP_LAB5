#include "FixedMemoryResource.h"
#include <iostream>
#include <stdexcept>

FixedMemoryResource::FixedMemoryResource(size_t total_size, size_t block_size) 
    : total_size(total_size), block_size(block_size) {
    num_blocks = (total_size + block_size - 1) / block_size;
    memory_pool = new unsigned char[total_size];
    used_blocks.resize(num_blocks, false);
    
    std::cout << "Создан FixedMemoryResource: " << num_blocks 
              << " блоков по " << block_size << " байт\n";
}

FixedMemoryResource::~FixedMemoryResource() {
    delete[] memory_pool;
    std::cout << "FixedMemoryResource удален\n";
}

void* FixedMemoryResource::do_allocate(size_t bytes, size_t alignment) {
    if (bytes > block_size) {
        throw std::bad_alloc();
    }
    for (size_t i = 0; i < num_blocks; i++) {
        if (!used_blocks[i]) {
            void* block_ptr = memory_pool + i * block_size;
            if (((size_t)block_ptr % alignment) != 0) {
                continue;
            }
            used_blocks[i] = true;
            return block_ptr;
        }
    }

    throw std::bad_alloc();
}

void FixedMemoryResource::do_deallocate(void* pointer, size_t bytes, size_t alignment) {
    unsigned char* block_ptr = (unsigned char*)pointer;

    if (block_ptr < memory_pool || block_ptr >= memory_pool + total_size) {
        return;
    }

    size_t offset = block_ptr - memory_pool;
    size_t block_index = offset / block_size;

    if (block_index < num_blocks && used_blocks[block_index]) {
        used_blocks[block_index] = false;
    }
}
bool FixedMemoryResource::do_is_equal(const std::pmr::memory_resource& other) const noexcept {
    return this == &other;
}
size_t FixedMemoryResource::get_used_blocks() const {
    size_t count = 0;
    for (bool used : used_blocks) {
        if (used) count++;
    }
    return count;
}
size_t FixedMemoryResource::get_total_blocks() const {
    return num_blocks;
}
size_t FixedMemoryResource::get_available_blocks() const {
    return num_blocks - get_used_blocks();
}