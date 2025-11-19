#ifndef FIXED_MEMORY_RESOURCE_H
#define FIXED_MEMORY_RESOURCE_H

#include <memory_resource>
#include <vector>

class FixedMemoryResource : public std::pmr::memory_resource {
private:
    unsigned char* memory_pool;
    size_t total_size;
    size_t block_size;
    size_t num_blocks;
    std::vector<bool> used_blocks;

public:
    FixedMemoryResource(size_t total_size, size_t block_size = 64);
    ~FixedMemoryResource();
    FixedMemoryResource(const FixedMemoryResource&) = delete;
    FixedMemoryResource& operator=(const FixedMemoryResource&) = delete;

    size_t get_used_blocks() const;
    size_t get_total_blocks() const;
    size_t get_available_blocks() const;

private:
    void* do_allocate(size_t bytes, size_t alignment) override;
    void do_deallocate(void* pointer, size_t bytes, size_t alignment) override;
    bool do_is_equal(const std::pmr::memory_resource& other) const noexcept override;
};

#endif