// Portions of this file are adapted from Godot Engine.
// See LICENSE for copyright and licensing information.

#pragma once
#include "error_macros.h"
#include "thread_safe.h"

class Node;
extern int tree_object;
extern Node process_group_owner;

//#define ERR_THREAD_GUARD ERR_FAIL_COND_MSG(!is_accessible_from_caller_thread(), "The caller thread can't call the function on this node. Use `call_deferred()` or `call_deferred_thread_group()` instead.");
#define ERR_THREAD_GUARD_V(m_ret) ERR_FAIL_COND_V_MSG(!is_accessible_from_caller_thread(), (m_ret), "The caller thread can't call the function on this node. Use `call_deferred()` or `call_deferred_thread_group()` instead.");
/*#define ERR_MAIN_THREAD_GUARD ERR_FAIL_COND_MSG(is_inside_tree() && !is_current_thread_safe_for_nodes(), vformat("%s: The function `%s()` on this node can only be accessed from the main thread. Use `call_deferred()` instead.", get_description(), FUNCTION_STR));
#define ERR_MAIN_THREAD_GUARD_V(m_ret) ERR_FAIL_COND_V_MSG(is_inside_tree() && !is_current_thread_safe_for_nodes(), (m_ret), vformat("%s: The function `%s()` on this node can only be accessed from the main thread. Use `call_deferred()` instead.", get_description(), FUNCTION_STR));
#define ERR_READ_THREAD_GUARD ERR_FAIL_COND_MSG(!is_readable_from_caller_thread(), vformat("%s: The function `%s()` on this node can only be accessed from either the main thread or a thread group. Use `call_deferred()` instead.", get_description(), FUNCTION_STR));
#define ERR_READ_THREAD_GUARD_V(m_ret) ERR_FAIL_COND_V_MSG(!is_readable_from_caller_thread(), (m_ret), "The function on this node can only be accessed from either the main thread or a thread group. Use `call_deferred()` instead.");
*/
#define ERR_THREAD_GUARD_V_ID(m_ret) ERR_FAIL_COND_V_MSG(!is_accessible_from_caller_thread_id(), (m_ret), "The caller thread can't call the function on this node. Use `call_deferred()` or `call_deferred_thread_group()` instead.");
#define ERR_THREAD_GUARD_V_INLINE(m_ret) ERR_FAIL_COND_V_MSG(!is_accessible_from_caller_thread_inline(), (m_ret), "The caller thread can't call the function on this node. Use `call_deferred()` or `call_deferred_thread_group()` instead.");

class Node {
    public: 
    int x = 0;
    int y;

    struct Data {
        void *tree = &tree_object;
        void *process_thread_group_owner = &process_group_owner;
    } data;

    int get_x_no_guard();

    inline int inline_get_x_no_guard() {
       return x;
    }

    int get_x();
    inline int inline_get_x() {
        ERR_THREAD_GUARD_V(0);
        return x;
    }

    int get_x_id();
    inline int inline_get_x_id() {
        ERR_THREAD_GUARD_V_ID(0);
        return x;
    }

    int get_x_inline();

    inline int inline_get_x_inline() {
        ERR_THREAD_GUARD_V_INLINE(0);
        return x;
    }


    inline bool is_accessible_from_caller_thread() const {
        if (get_current_process_thread_group() == nullptr) {
            // No thread processing.
            // Only accessible if node is outside the scene tree
            // or access will happen from a node-safe thread.
            return !data.tree || is_current_thread_safe_for_nodes();
        } else {
            // Thread processing.
            return get_current_process_thread_group() == data.process_thread_group_owner;
        }
    }


    inline bool is_accessible_from_caller_thread_id() const {
        if (is_current_process_thread_group_id()) {
            // No thread processing.
            // Only accessible if node is outside the scene tree
            // or access will happen from a node-safe thread.
            return !data.tree || is_current_thread_safe_for_nodes_id();
        } else {
            // Thread processing.
            return is_current_process_thread_group_id() && data.process_thread_group_owner;
        }
    }

    inline bool is_accessible_from_caller_thread_inline() const {
        if (get_current_process_thread_group_inline() == nullptr) {
            // No thread processing.
            // Only accessible if node is outside the scene tree
            // or access will happen from a node-safe thread.
            return !data.tree || is_current_thread_safe_for_nodes_inline();
        } else {
            // Thread processing.
            return get_current_process_thread_group_inline() == data.process_thread_group_owner;
        }
    }

    /*inline bool is_readable_from_caller_thread() const {
        if (get_current_process_thread_group() == nullptr) {
            // No thread processing.
            // Only accessible if node is outside the scene tree
            // or access will happen from a node-safe thread.
            return is_current_thread_safe_for_nodes() || unlikely(!data.tree);
        } else {
            // Thread processing.
            return true;
        }
    }*/    
};