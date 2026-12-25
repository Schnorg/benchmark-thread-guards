// Portions of this file are adapted from Godot Engine.
// See LICENSE for copyright and licensing information.
#pragma once

#include <thread>

bool is_current_thread_safe_for_nodes();
void *get_current_process_thread_group();

void set_current_process_thread_group(void *p_group);
void set_current_thread_safe_for_nodes(bool p_enable);

// Quick test on std::thread::id approach performance
bool is_current_thread_safe_for_nodes_id();
bool is_current_process_thread_group_id();
void set_current_thread_safe_for_nodes_id(bool p_enable);
void set_current_process_thread_group_id(void *p_group);


// Inline versions
inline thread_local bool _current_thread_safe_for_nodes_inline = false;
inline thread_local void *_current_process_thread_group_inline = nullptr;

inline bool is_current_thread_safe_for_nodes_inline() {
    return _current_thread_safe_for_nodes_inline;
}

inline void set_current_thread_safe_for_nodes_inline(bool p_enable) {
    _current_thread_safe_for_nodes_inline = p_enable;
}

inline void *get_current_process_thread_group_inline() {
    return _current_process_thread_group_inline;
}

inline void set_current_process_thread_group_inline(void *p_group) {
   _current_process_thread_group_inline = p_group;
}


// Inline ID version
/*inline thread_local bool _current_thread_safe_for_nodes_inline = false;
inline thread_local void *_current_process_thread_group_inline = nullptr;

inline bool is_current_thread_safe_for_nodes_inline() {
    return _current_thread_safe_for_nodes_inline;
}

inline void set_current_thread_safe_for_nodes_inline(bool p_enable) {
    _current_thread_safe_for_nodes_inline = p_enable;
}

inline void *get_current_process_thread_group_inline() {
    return _current_process_thread_group_inline;
}

inline void set_current_process_thread_group_inline(void *p_group) {
   _current_process_thread_group_inline = p_group;
}*/
