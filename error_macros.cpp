#include "error_macros.h"

#include <iostream>

void _err_print_error(const char *p_function, const char *p_file, int p_line, const char *p_error, const char *p_message) {
    std::cout << p_function << p_file << p_line << p_error << p_message << "\n";
}
