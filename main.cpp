#include <atomic>
#include <iostream>
#include <thread>
#include <algorithm>
#include <chrono>
#include "thread_safe.h"
#include "node.h"

constexpr std::int64_t NUM_ITERATIONS = 80000;
std::atomic<std::int64_t> total_time;

void _thread_start(int thread_number) {
    using namespace std::chrono;
    set_current_thread_safe_for_nodes(true);
    set_current_process_thread_group(&process_group_owner);

    Node *node = new Node;

    auto start = steady_clock::now();
    for (int i = 0; i < (NUM_ITERATIONS/8); ++i) {
        int test = node->get_x();
        test += node->get_x();
        test += node->get_x();
        test += node->get_x();
        test += node->get_x();
        test += node->get_x();
        test += node->get_x();
        test += node->get_x();
    }
    total_time.fetch_add(static_cast<nanoseconds>(steady_clock::now() - start).count());
}

void _inline_thread_start(int thread_number) {
    using namespace std::chrono;
    set_current_thread_safe_for_nodes(true);
    set_current_process_thread_group(&process_group_owner);

    Node *node = new Node;

    auto start = steady_clock::now();
    for (int i = 0; i < (NUM_ITERATIONS/8); ++i) {
        int test = node->inline_get_x();
        test += node->inline_get_x();
        test += node->inline_get_x();
        test += node->inline_get_x();
        test += node->inline_get_x();
        test += node->inline_get_x();
        test += node->inline_get_x();
        test += node->inline_get_x();
    }
    total_time.fetch_add(static_cast<nanoseconds>(steady_clock::now() - start).count());
}

void _thread_start_id_version(int thread_number) {
    using namespace std::chrono;

    set_current_thread_safe_for_nodes_id(true);
    set_current_process_thread_group_id(&process_group_owner);
    Node *node = new Node;

    auto start = steady_clock::now();
    for (int i = 0; i < (NUM_ITERATIONS/8); ++i) {
        int test = node->get_x_id();
        test += node->get_x_id();
        test += node->get_x_id();
        test += node->get_x_id();
        test += node->get_x_id();
        test += node->get_x_id();
        test += node->get_x_id();
        test += node->get_x_id();        
    }
    total_time.fetch_add(static_cast<nanoseconds>(steady_clock::now() - start).count());
}

void _thread_start_inline_version(int thread_number) {
    using namespace std::chrono;

    set_current_thread_safe_for_nodes_inline(true);
    set_current_process_thread_group_inline(&process_group_owner);
    Node *node = new Node;

    auto start = steady_clock::now();
    for (int i = 0; i < (NUM_ITERATIONS/8); ++i) {
        int test = node->get_x_inline();
        test += node->get_x_inline();        
        test += node->get_x_inline();        
        test += node->get_x_inline();        
        test += node->get_x_inline();        
        test += node->get_x_inline();        
        test += node->get_x_inline();        
        test += node->get_x_inline();
    }
    total_time.fetch_add(static_cast<nanoseconds>(steady_clock::now() - start).count());
}

void _inline_thread_start_inline_version(int thread_number) {
    using namespace std::chrono;

    set_current_thread_safe_for_nodes_inline(true);
    set_current_process_thread_group_inline(&process_group_owner);
    Node *node = new Node;

    auto start = steady_clock::now();
    for (int i = 0; i < (NUM_ITERATIONS/8); ++i) {
        int test = node->inline_get_x_inline();
        test += node->inline_get_x_inline();        
        test += node->inline_get_x_inline();        
        test += node->inline_get_x_inline();        
        test += node->inline_get_x_inline();        
        test += node->inline_get_x_inline();        
        test += node->inline_get_x_inline();        
        test += node->inline_get_x_inline();
    }
    total_time.fetch_add(static_cast<nanoseconds>(steady_clock::now() - start).count());
}

void _thread_start_no_guard_version(int thread_number) {
    using namespace std::chrono;

    Node *node = new Node;

    auto start = steady_clock::now();
    for (int i = 0; i < (NUM_ITERATIONS/8); ++i) {
        int test = node->get_x_no_guard();
        test += node->get_x_no_guard();        
        test += node->get_x_no_guard();        
        test += node->get_x_no_guard();        
        test += node->get_x_no_guard();        
        test += node->get_x_no_guard();        
        test += node->get_x_no_guard();        
        test += node->get_x_no_guard();
    }
    total_time.fetch_add(static_cast<nanoseconds>(steady_clock::now() - start).count());
}

void _inline_thread_start_no_guard_version(int thread_number) {
    using namespace std::chrono;

    Node *node = new Node;

    auto start = steady_clock::now();
    for (int i = 0; i < (NUM_ITERATIONS/8); ++i) {
        asm volatile("" : : "r"(node->inline_get_x_no_guard()), "r"(node) : "memory");
        asm volatile("" : : "r"(node->inline_get_x_no_guard()), "r"(node) : "memory");
        asm volatile("" : : "r"(node->inline_get_x_no_guard()), "r"(node) : "memory");
        asm volatile("" : : "r"(node->inline_get_x_no_guard()), "r"(node) : "memory");
        asm volatile("" : : "r"(node->inline_get_x_no_guard()), "r"(node) : "memory");
        asm volatile("" : : "r"(node->inline_get_x_no_guard()), "r"(node) : "memory");
        asm volatile("" : : "r"(node->inline_get_x_no_guard()), "r"(node) : "memory");
        asm volatile("" : : "r"(node->inline_get_x_no_guard()), "r"(node) : "memory");
       /*int test = node->inline_get_x_no_guard();  
        test += node->inline_get_x_no_guard();                
        test += node->inline_get_x_no_guard();                
        test += node->inline_get_x_no_guard();                
        test += node->inline_get_x_no_guard();                
        test += node->inline_get_x_no_guard();                
        test += node->inline_get_x_no_guard();                
        test += node->inline_get_x_no_guard(); */      
    }
    total_time.fetch_add(static_cast<nanoseconds>(steady_clock::now() - start).count());
}

void test(std::string test_name, void (*func)(int), bool do_mt = true) {
    if (do_mt) {
        int thread_count = std::max(std::thread::hardware_concurrency(), 4u);
        std::thread threads[thread_count];
        total_time.store(0, std::memory_order_relaxed);

        for (int j = 0; j < thread_count; ++j) {
            threads[j] = std::move(std::thread(func, j));
        }

        for (int j = 0; j < thread_count; ++j) {
            threads[j].join();
        }
        std::cout << test_name << " mt time = " << 0.01 * double(total_time * 100 / (NUM_ITERATIONS * thread_count)) << "\n";
    }

    total_time.store(0, std::memory_order_relaxed);
    func(0);
    std::cout << test_name << " st time = " << 0.01 * double(total_time * 100 / (NUM_ITERATIONS)) << "\n";
}

int main() {
    test("getter no guards", _thread_start_no_guard_version);    
    test("inline getter no guards", _inline_thread_start_no_guard_version);    
    test("getter with thread local guards", _thread_start);
    test("inline getter with thread local guards", _inline_thread_start);
    test("getter with std::thread guards", _thread_start_id_version, false);
    test("getter with thread local inline guards", _thread_start_inline_version);    
    test("inline getter with thread local inline guards", _inline_thread_start_inline_version);    
}