#include "../include/memory_pool.h"
#include <new>
#include <stdexcept>
#include <iostream>

memory_pool::memory_pool(size_t size) 
    : total_size(size), used(0) {
    block = ::operator new(size);
}

memory_pool::~memory_pool() {
    ::operator delete(block);
}

void* memory_pool::do_allocate(size_t bytes, size_t alignment) {
    size_t actual_size = (bytes + alignment - 1) & ~(alignment - 1);
    
    auto it = free_list.find(actual_size);
    if (it != free_list.end() && !it->second.empty()) {
        void* ptr = it->second.remove();
        active[ptr] = actual_size;
        return ptr;
    }

    if (used + actual_size > total_size) {
        throw std::bad_alloc();
    }

    void* ptr = static_cast<char*>(block) + used;
    active[ptr] = actual_size;
    used += actual_size;
    return ptr;
}

void memory_pool::do_deallocate(void* ptr, size_t bytes, size_t alignment) {
    auto it = active.find(ptr);
    if (it != active.end()) {
        size_t actual_size = it->second;
        free_list[actual_size].add(ptr);
        active.erase(it);
    }
}

bool memory_pool::do_is_equal(const std::pmr::memory_resource& other) const noexcept {
    return this == &other;
}

size_t memory_pool::active_count() const { 
    return active.size(); 
}

size_t memory_pool::free_count() const {
    size_t count = 0;
    for (const auto& [size, free_list] : free_list) {
        count += free_list.count;
    }
    return count;
}

size_t memory_pool::used_bytes() const { 
    return used; 
}

size_t memory_pool::total_bytes() const { 
    return total_size; 
}