#pragma once

#include <memory>
#include <iterator>
#include <stdexcept>
#include <memory_resource>
#include "memory_pool.h"

template<typename T>
class Queue {
private:
    struct Node {
        T data;
        Node* next;
        
        template<typename... Args>
        Node(Args&&... args) 
            : data(std::forward<Args>(args)...), next(nullptr) {}
    };

    Node* head;
    Node* tail;
    size_t size_;
    std::pmr::polymorphic_allocator<Node> alloc;

public:
    using value_type = T;

    explicit Queue(std::pmr::memory_resource* mr = nullptr) 
        : head(nullptr), tail(nullptr), size_(0), alloc(mr) {}

    Queue(const Queue& other) 
        : head(nullptr), tail(nullptr), size_(0), alloc(other.alloc) {
        Node* current = other.head;
        while (current) {
            push(current->data);
            current = current->next;
        }
    }

    Queue(Queue&& other) noexcept 
        : head(other.head), tail(other.tail), size_(other.size_), 
          alloc(std::move(other.alloc)) {
        other.head = nullptr;
        other.tail = nullptr;
        other.size_ = 0;
    }

    ~Queue() {
        clear();
    }

    Queue& operator=(const Queue& other) {
        if (this != &other) {
            clear();
            Node* current = other.head;
            while (current) {
                push(current->data);
                current = current->next;
            }
        }
        return *this;
    }

    Queue& operator=(Queue&& other) noexcept {
        if (this != &other) {
            clear();
            head = other.head;
            tail = other.tail;
            size_ = other.size_;
            alloc = std::move(other.alloc);
            
            other.head = nullptr;
            other.tail = nullptr;
            other.size_ = 0;
        }
        return *this;
    }

    template<typename U>
    void push(U&& value) {
        Node* new_node = alloc.allocate(1);
        try {
            alloc.construct(new_node, std::forward<U>(value));
        } catch (...) {
            alloc.deallocate(new_node, 1);
            throw;
        }

        if (!tail) {
            head = tail = new_node;
        } else {
            tail->next = new_node;
            tail = new_node;
        }
        ++size_;
    }

    void pop() {
        if (empty()) {
            throw std::runtime_error("Queue is empty");
        }
        
        Node* old_head = head;
        head = head->next;
        if (!head) {
            tail = nullptr;
        }
        
        alloc.destroy(old_head);
        alloc.deallocate(old_head, 1);
        --size_;
    }

    T& front() {
        if (empty()) {
            throw std::runtime_error("Queue is empty");
        }
        return head->data;
    }

    const T& front() const {
        if (empty()) {
            throw std::runtime_error("Queue is empty");
        }
        return head->data;
    }

    T& back() {
        if (empty()) {
            throw std::runtime_error("Queue is empty");
        }
        return tail->data;
    }

    const T& back() const {
        if (empty()) {
            throw std::runtime_error("Queue is empty");
        }
        return tail->data;
    }

    bool empty() const {
        return head == nullptr;
    }

    size_t size() const {
        return size_;
    }

    void clear() {
        while (!empty()) {
            pop();
        }
    }

    class Iterator {
    private:
        Node* current;

    public:
        using iterator_category = std::forward_iterator_tag;
        using value_type = T;
        using difference_type = std::ptrdiff_t;
        using pointer = T*;
        using reference = T&;

        explicit Iterator(Node* node = nullptr) : current(node) {}

        reference operator*() const {
            return current->data;
        }

        pointer operator->() const {
            return &current->data;
        }

        Iterator& operator++() {
            if (current) {
                current = current->next;
            }
            return *this;
        }

        Iterator operator++(int) {
            Iterator temp = *this;
            ++(*this);
            return temp;
        }

        bool operator==(const Iterator& other) const {
            return current == other.current;
        }

        bool operator!=(const Iterator& other) const {
            return current != other.current;
        }
    };

    class ConstIterator {
    private:
        const Node* current;

    public:
        using iterator_category = std::forward_iterator_tag;
        using value_type = const T;
        using difference_type = std::ptrdiff_t;
        using pointer = const T*;
        using reference = const T&;

        explicit ConstIterator(const Node* node = nullptr) : current(node) {}

        reference operator*() const {
            return current->data;
        }

        pointer operator->() const {
            return &current->data;
        }

        ConstIterator& operator++() {
            if (current) {
                current = current->next;
            }
            return *this;
        }

        ConstIterator operator++(int) {
            ConstIterator temp = *this;
            ++(*this);
            return temp;
        }

        bool operator==(const ConstIterator& other) const {
            return current == other.current;
        }

        bool operator!=(const ConstIterator& other) const {
            return current != other.current;
        }
    };

    Iterator begin() { return Iterator(head); }
    Iterator end() { return Iterator(nullptr); }
    ConstIterator begin() const { return ConstIterator(head); }
    ConstIterator end() const { return ConstIterator(nullptr); }
    ConstIterator cbegin() const { return ConstIterator(head); }
    ConstIterator cend() const { return ConstIterator(nullptr); }
};