#pragma once
#include <iostream>

#define likely(x) __builtin_expect(!!(x), 1)
#define unlikely(x) __builtin_expect(!!(x), 0)
#define FUNCTION_STR __FUNCTION__

#define ERR_FAIL_COND_V_MSG(m_cond, m_retval, m_msg) \
	if (unlikely(m_cond)) { \
		std::cout << FUNCTION_STR << __FILE__ << __LINE__ << "Condition \"" << #m_cond << "\" is true. Returning: " << #m_retval << m_msg; \
		return m_retval; \
	} else \
		((void)0)

#define ERR_FAIL_COND_MSG(m_cond, m_msg) \
	if (unlikely(m_cond)) { \
		std::cout << FUNCTION_STR << __FILE__ << __LINE__ << "Condition \"" << #m_cond << "\" is true." << m_msg; \
		return; \
	} else \
		((void)0
