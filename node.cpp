#include "node.h"

int tree_object = 10;
Node process_group_owner;

int Node::get_x() {
    ERR_THREAD_GUARD_V(0);
    return x;
}

int Node::get_x_id() {
    ERR_THREAD_GUARD_V_ID(0);
    return x;
}

int Node::get_x_inline() {
    ERR_THREAD_GUARD_V_INLINE(0);
    return x;
}

int Node::get_x_no_guard() {
    return x;
}