
#ifndef DIAGNOSTICS__FRAME__LEVEL_HPP__INCLUDE_GUARD
#define DIAGNOSTICS__FRAME__LEVEL_HPP__INCLUDE_GUARD

#include <diagnostics/frame/namespace.hpp>

DIAGNOSTICS_NAMESPACE_BEGIN;

typedef enum {
    level_production=0,
    level_debug=1,
    level_audit=2,
    level_test=3
} Level_t;

DIAGNOSTICS_NAMESPACE_END;

#endif
