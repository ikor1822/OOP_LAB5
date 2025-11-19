#include <gtest/gtest.h>
#include "FixedMemoryResource.h"
#include "DoublyLinkedList.h"
#include <vector>
#include <string>

TEST(FixedMemoryResourceTest, BasicAllocation) {
    FixedMemoryResource memory(256, 64);
    EXPECT_EQ(memory.get_total_blocks(), 4);
    EXPECT_EQ(memory.get_available_blocks(), 4);
    void* block1 = memory.allocate(32, 8);
    void* block2 = memory.allocate(16, 8);
    EXPECT_NE(block1, nullptr);
    EXPECT_NE(block2, nullptr);
    EXPECT_EQ(memory.get_used_blocks(), 2);
    memory.deallocate(block1, 32, 8);
    memory.deallocate(block2, 16, 8);
    EXPECT_EQ(memory.get_used_blocks(), 0);
}

TEST(FixedMemoryResourceTest, OutOfMemory) {
    FixedMemoryResource memory(128, 64);
    void* block1 = memory.allocate(64, 8);
    void* block2 = memory.allocate(64, 8);
    EXPECT_NE(block1, nullptr);
    EXPECT_NE(block2, nullptr);
    EXPECT_THROW({
        void* block3 = memory.allocate(64, 8);
        (void)block3;
    }, std::bad_alloc);
    
    memory.deallocate(block1, 64, 8);
    memory.deallocate(block2, 64, 8);
}

TEST(FixedMemoryResourceTest, MemoryReuse) {
    FixedMemoryResource memory(256, 64); // 4 блока
    void* blocks[4];
    for (int i = 0; i < 4; i++) {
        blocks[i] = memory.allocate(32, 8);
    }
    EXPECT_EQ(memory.get_used_blocks(), 4);
    memory.deallocate(blocks[0], 32, 8);
    memory.deallocate(blocks[2], 32, 8);
    EXPECT_EQ(memory.get_used_blocks(), 2);

    void* new_block1 = memory.allocate(32, 8);
    void* new_block2 = memory.allocate(32, 8);
    EXPECT_NE(new_block1, nullptr);
    EXPECT_NE(new_block2, nullptr);
    EXPECT_EQ(memory.get_used_blocks(), 4);
}

TEST(DoublyLinkedListTest, BasicOperations) {
    DoublyLinkedList<int> list;

    EXPECT_TRUE(list.empty());
    EXPECT_EQ(list.size(), 0);

    list.push_back(1);
    list.push_back(2);
    list.push_back(3);
    EXPECT_EQ(list.size(), 3);

    list.pop_front();
    list.pop_back();
    EXPECT_EQ(list.size(), 1);

    list.clear();
    EXPECT_TRUE(list.empty());
}

TEST(DoublyLinkedListTest, Iterators) {
    DoublyLinkedList<int> list;
    list.push_back(1);
    list.push_back(2);
    list.push_back(3);
    auto it = list.begin();
    EXPECT_EQ(*it, 1);
    ++it;
    EXPECT_EQ(*it, 2);
    ++it;
    EXPECT_EQ(*it, 3);
    ++it;
    EXPECT_EQ(it, list.end());
    std::vector<int> result;
    for (const auto& item : list) {
        result.push_back(item);
    }
    
    EXPECT_EQ(result.size(), 3);
    EXPECT_EQ(result[0], 1);
    EXPECT_EQ(result[1], 2);
    EXPECT_EQ(result[2], 3);
}

TEST(DoublyLinkedListTest, WithAllocator) {
    FixedMemoryResource memory(1024, 128);
    DoublyLinkedList<int> list(&memory);
    list.push_back(10);
    list.push_back(20);
    list.push_back(30);
    EXPECT_EQ(list.size(), 3);
    int sum = 0;
    for (const auto& item : list) {
        sum += item;
    }
    EXPECT_EQ(sum, 60);
}
TEST(DoublyLinkedListTest, StringList) {
    DoublyLinkedList<std::string> list;
    list.push_back("Hello");
    list.push_back("World");
    list.push_back("Test");
    EXPECT_EQ(list.size(), 3);
    std::string result;
    for (const auto& str : list) {
        result += str + " ";
    }
    EXPECT_FALSE(result.empty());
}
int main(int argc, char **argv) {
    testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}