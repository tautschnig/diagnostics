#ifndef DIAGNOSTICS__EXAMPLE__BIT_COUNT1_HPP
#define DIAGNOSTICS__EXAMPLE__BIT_COUNT1_HPP

#include "example.hpp"

EXAMPLE_NAMESPACE_BEGIN;

template<typename T>
inline int bit_count(T t)
{
	EXP_AUDIT_PROCEDURE_GUARD(to_string(t));
	int count(0);
	for(;t!=0;++count) {
		EXP_AUDIT_TRACE(to_string(t));
		t&=t-1;
	}
	return count;
}

EXAMPLE_NAMESPACE_END;

#endif
