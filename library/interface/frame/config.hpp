
#ifndef DIAGNOSTICS__FRAME__CONFIG_HPP__INCLUDE_GUARD
#define DIAGNOSTICS__FRAME__CONFIG_HPP__INCLUDE_GUARD

#include <diagnostics/frame/namespace.hpp>

#ifndef DIAGNOSTICS_USE_ACE
#  define DIAGNOSTICS_USE_ACE 1
#endif

#ifndef DIAGNOSTICS_CHECK_FOR_NESTING
#  define DIAGNOSTICS_CHECK_FOR_NESTING 1
#endif

DIAGNOSTICS_NAMESPACE_BEGIN;

#if DIAGNOSTICS_USE_ACE == 1

typedef int Pid_t;
typedef int Tid_t;
    
typedef long Sec_t;
typedef long Usec_t;

#endif

DIAGNOSTICS_NAMESPACE_END;

#endif
