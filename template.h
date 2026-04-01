#pragma once

#include <cstddef>
#include <cstdint>
#include <algorithm>

namespace sjtu {

constexpr size_t MEMORY_SIZE = 1024 * 1024; // 1 MB

struct MemoryBlock{
    int address;
    int size;
    bool is_free;
    MemoryBlock* next = nullptr;
};

inline MemoryBlock* head = nullptr; // 内存块链表头指针

inline MemoryBlock* splitBlock(MemoryBlock* block, size_t size) {
    if (block->size < static_cast<int>(size + sizeof(MemoryBlock))) {
        return nullptr; // 无法拆分
    }
    MemoryBlock* new_block = new MemoryBlock;
    new_block->address = block->address + static_cast<int>(sizeof(MemoryBlock)) + static_cast<int>(size);
    new_block->size = block->size - static_cast<int>(size) - static_cast<int>(sizeof(MemoryBlock));
    new_block->is_free = true;
    new_block->next = block->next;
    block->size = static_cast<int>(size);
    block->next = new_block;
    return new_block;
}

inline void mergeBlock(MemoryBlock* block){
    MemoryBlock* next = block->next;
    if (next == nullptr) return;
    block->size += static_cast<int>(sizeof(MemoryBlock)) + next->size;
    block->next = next->next;
    delete next;
}

inline MemoryBlock* allocate(int size){
    if (size <= 0) return nullptr;
    MemoryBlock* cur = head;
    while (cur) {
        if (cur->is_free && cur->size >= size) {
            int remaining = cur->size - size;
            // if enough space to split, else allocate whole block
            if (remaining > static_cast<int>(sizeof(MemoryBlock))) {
                splitBlock(cur, size);
            }
            cur->is_free = false;
            return cur;
        }
        cur = cur->next;
    }
    return nullptr;
}

inline void deallocate(MemoryBlock* ptr){
    if (ptr == nullptr) return;
    ptr->is_free = true;
    // backward merge only with next
    if (ptr->next && ptr->next->is_free) {
        mergeBlock(ptr);
    }
}

inline void resetMemory(){
    MemoryBlock* temp = head;
    while (temp) {
        MemoryBlock* nxt = temp->next;
        delete temp;
        temp = nxt;
    }
    head = new MemoryBlock;
    head->address = 0;
    head->size = static_cast<int>(MEMORY_SIZE - sizeof(MemoryBlock));
    head->is_free = true;
    head->next = nullptr;
}

} // namespace sjtu

