#ifndef DIAGNOSTICS__FRAME__TYPE_HPP__INCLUDE_GUARD
#define DIAGNOSTICS__FRAME__TYPE_HPP__INCLUDE_GUARD

#include <diagnostics/frame/namespace.hpp>

DIAGNOSTICS_NAMESPACE_BEGIN;

typedef enum {
    type_block_enter=0,
    type_block_exit=1,

    type_procedure_enter=2,
    type_procedure_exit=3,

    type_method_enter=4,
    type_method_exit=5,

    type_trace=6,
    type_trace_binary=7,

    type_failed_assertion=8,
    type_failed_check=9,

    type_unexpected_exception=10,
    type_wrong_exception=11,
    type_missing_exception=12,

    type_testcase_enter=13,
    type_testcase_exit=14,

    type_log_open=15,
    type_log_close=16
} Type_t;


inline char const * type_to_string(Type_t const type) 
    throw()
{
    char const * const type_map[]= 
	{ "block_enter",
	  "block_exit",
	  
	  "procedure_enter",
	  "procedure_exit",
				
	  "method_enter",
	  "method_exit",
				
	  "trace",
	  "trace_binary",
				
	  "failed_assertion",
	  "failed_check",
				
	  "unexpected_exception",
	  "wrong_exception",
	  "missing_exception",

	  "testcase_enter",
	  "testcase_exit",

	  "log_open",
	  "log_close",
 
          "unknown"};

    return (type>type_log_close ? type_map[type_log_close+1] : type_map[type]);
}


DIAGNOSTICS_NAMESPACE_END;

#endif
