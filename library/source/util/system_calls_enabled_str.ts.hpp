/*
 * Diagnostics - A Framework for Program Monitoring and Diagnostics
 * Copyright (C) 2002-2005 Christian Schallhart
 *
 * For permission to use, modify, copy, or distribute this software,
 * contact the author (christian@schallhart.net). 
 */

#ifndef DIAGNOSTICS_UTIL_SYSTEM_CALLS_ENABLED_TS__INCLUDE_GUARD
#define DIAGNOSTICS_UTIL_SYSTEM_CALLS_ENABLED_TS__INCLUDE_GUARD

#include <diagnostics/frame/platform_config.hpp>

/**
 * @brief used to distinguish test data with/without syscalls
 */
#if DIAGNOSTICS_SWITCH_SYSTEM_CALLS_ENABLED == 1
#  define DIAGNOSTICS_SWITCH_SYSTEM_CALLS_ENABLED_STR ""
#else
#  define DIAGNOSTICS_SWITCH_SYSTEM_CALLS_ENABLED_STR "NOSYSCALLS:"
#endif

#endif
