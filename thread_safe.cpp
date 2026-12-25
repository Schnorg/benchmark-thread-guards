// Portions of this file are adapted from Godot Engine.
// See LICENSE for copyright and licensing information.
#include <thread>
#include "thread_safe.h"

thread_local bool _current_thread_safe_for_nodes = false;
thread_local void *_current_process_thread_group = nullptr;
std::thread::id _current_thread_safe_for_nodes_id {};
std::thread::id _current_process_thread_group_id {};

// ------------
[[gnu::noinline]] bool is_current_thread_safe_for_nodes() {
    return _current_thread_safe_for_nodes;
}

[[gnu::noinline]] void set_current_thread_safe_for_nodes(bool p_enable) {
    _current_thread_safe_for_nodes = p_enable;
}

[[gnu::noinline]] void *get_current_process_thread_group() {
    return _current_process_thread_group;
}

[[gnu::noinline]] void set_current_process_thread_group(void *p_group) {
   _current_process_thread_group = p_group;
}

// Rough simulation of a method using std::thread::id
bool is_current_thread_safe_for_nodes_id() {
    return std::this_thread::get_id() == _current_thread_safe_for_nodes_id;
}

// Not sure how to trivially do this with thread id's, but just using
// the minimum possible instructions here on the assumption that something could be done.
bool is_current_process_thread_group_id() {
    return std::this_thread::get_id() == _current_process_thread_group_id;
}

void set_current_thread_safe_for_nodes_id(bool p_enable) {
    if (p_enable) {
        _current_thread_safe_for_nodes_id = std::this_thread::get_id(); 
    } else {
        _current_thread_safe_for_nodes_id = std::thread::id{};
    }
}

void set_current_process_thread_group_id(void *p_group) {
    _current_process_thread_group_id = std::this_thread::get_id();
}


