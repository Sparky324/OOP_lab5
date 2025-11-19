#include "../include/memory_pool.h"
#include "../include/queue.h"
#include <iostream>
#include <string>

struct Person {
    std::string name;
    int age;
    double salary;

    Person(const std::string& n = "", int a = 0, double s = 0.0) 
        : name(n), age(a), salary(s) {}

    friend std::ostream& operator<<(std::ostream& os, const Person& p) {
        os << p.name << " (" << p.age << "), $" << p.salary;
        return os;
    }
};

void demo_int() {
    std::cout << "=== Demo with int ===" << std::endl;
    
    memory_pool pool(1024);
    Queue<int> q(&pool);
    
    for (int i = 1; i <= 5; ++i) {
        q.push(i * 10);
    }
    
    std::cout << "Size: " << q.size() << std::endl;
    std::cout << "Front: " << q.front() << ", Back: " << q.back() << std::endl;
    
    std::cout << "Items: ";
    for (const auto& item : q) {
        std::cout << item << " ";
    }
    std::cout << std::endl;
}

void demo_person() {
    std::cout << "\n=== Demo with Person ===" << std::endl;
    
    memory_pool pool(2048);
    Queue<Person> q(&pool);
    
    q.push(Person("Alice", 30, 50000));
    q.push(Person("Bob", 25, 45000));
    q.push(Person("Charlie", 35, 60000));
    
    std::cout << "Size: " << q.size() << std::endl;
    
    for (const auto& person : q) {
        std::cout << "  " << person << std::endl;
    }
}

void demo_memory_reuse() {
    std::cout << "\n=== Memory reuse demo ===" << std::endl;
    
    memory_pool pool(512);
    
    std::cout << "Initial - Active: " << pool.active_count() 
              << ", Free: " << pool.free_count() << std::endl;
    
    {
        Queue<int> q(&pool);
        for (int i = 0; i < 3; ++i) {
            q.push(i);
        }
        std::cout << "After push - Active: " << pool.active_count() 
                  << ", Free: " << pool.free_count() << std::endl;
    }
    
    std::cout << "After cleanup - Active: " << pool.active_count() 
              << ", Free: " << pool.free_count() << std::endl;
}

int main() {
    try {
        demo_int();
        demo_person();
        demo_memory_reuse();
        
        std::cout << "\n=== All demos completed ===" << std::endl;
        
    } catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << std::endl;
        return 1;
    }
    
    return 0;
}