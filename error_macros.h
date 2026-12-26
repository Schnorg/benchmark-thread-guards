#pragma once
#include <iostream>

#define likely(x) __builtin_expect(!!(x), 1)
#define unlikely(x) __builtin_expect(!!(x), 0)
#define FUNCTION_STR __FUNCTION__

[[gnu::noinline]] void _err_print_error(const char *p_function, const char *p_file, int p_line, const char *p_error, const char *p_message);

/**
 * Ensures `m_cond` is false.
 * If `m_cond` is true, prints `m_msg` and the current function returns `m_retval`.
 *
 * If checking for null use ERR_FAIL_NULL_V_MSG instead.
 * If checking index bounds use ERR_FAIL_INDEX_V_MSG instead.
 */
#define ERR_FAIL_COND_V_MSG(m_cond, m_retval, m_msg) \
	if (unlikely(m_cond)) { \
		_err_print_error(__FUNCTION__, __FILE__, __LINE__, "Condition \"" #m_cond "\" is true. Returning: " #m_retval, m_msg); \
		return m_retval; \
	} else \
		((void)0)

/**
 * Ensures `m_cond` is false.
 * If `m_cond` is true, prints `m_msg` and the current function returns.
 *
 * If checking for null use ERR_FAIL_NULL_MSG instead.
 * If checking index bounds use ERR_FAIL_INDEX_MSG instead.
 */
#define ERR_FAIL_COND_MSG(m_cond, m_msg) \
	if (unlikely(m_cond)) { \
		_err_print_error(__FUNCTION__, __FILE__, __LINE__, "Condition \"" #m_cond "\" is true.", m_msg); \
		return; \
	} else \
		((void)0)
