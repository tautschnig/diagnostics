
#ifndef DIAGNOSTICS__FRAME__LEVEL_HPP__INCLUDE_GUARD
#define DIAGNOSTICS__FRAME__LEVEL_HPP__INCLUDE_GUARD

#include <diagnostics/frame/namespace.hpp>

DIAGNOSTICS_NAMESPACE_BEGIN;

typedef enum {
    level_prod=0,
    level_debug=1,
    level_audit=2,
    level_test=3
} Level_t;

inline char const * level_to_string(Level_t const level) 
    throw()
{
    char const * const level_map[]= {"PRO","DEB","AUD","TES","UNK"};
    return (level>level_test ? level_map[level_test+1] : level_map[level]);
}


DIAGNOSTICS_NAMESPACE_END;

#endif
