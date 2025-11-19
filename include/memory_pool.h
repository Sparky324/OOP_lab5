#pragma once

#include <memory_resource>
#include <map>
#include <cstddef>

class memory_pool : public std::pmr::memory_resource {
private:
    struct FreeList {
        void** blocks;
        size_t count;
        size_t capacity;
        
        FreeList() : blocks(nullptr), count(0), capacity(0) {}
        
        ~FreeList() {
            delete[] blocks;
        }
        
        void add(void* block) {
            if (count >= capacity) {
                size_t new_capacity = capacity == 0 ? 4 : capacity * 2;
                void** new_blocks = new void*[new_capacity];
                
                for (size_t i = 0; i < count; ++i) {
                    new_blocks[i] = blocks[i];
                }
                
                delete[] blocks;
                blocks = new_blocks;
                capacity = new_capacity;
            }
            
            blocks[count++] = block;
        }
        
        void* remove() {
            if (count == 0) return nullptr;
            return blocks[--count];
        }
        
        bool empty() const {
            return count == 0;
        }
    };

    void* block;
    size_t total_size;
    size_t used;
    std::map<void*, size_t> active;
    std::map<size_t, FreeList> free_list;

public:
    explicit memory_pool(size_t size);
    ~memory_pool() override;

    memory_pool(const memory_pool&) = delete;
    memory_pool& operator=(const memory_pool&) = delete;
    memory_pool(memory_pool&&) = delete;
    memory_pool& operator=(memory_pool&&) = delete;

    size_t active_count() const;
    size_t free_count() const;
    size_t used_bytes() const;
    size_t total_bytes() const;

protected:
    void* do_allocate(size_t bytes, size_t alignment) override;
    void do_deallocate(void* ptr, size_t bytes, size_t alignment) override;
    bool do_is_equal(const std::pmr::memory_resource& other) const noexcept override;
};