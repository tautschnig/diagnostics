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

    type_unexpected_exception=9,
    type_wrong_exception=10,

    type_testcase_enter=11,
    type_testcase_exit=12
} Type_t;

DIAGNOSTICS_NAMESPACE_END;

#endif
