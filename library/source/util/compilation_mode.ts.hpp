/*
 * Diagnostics - A Framework for Program Monitoring and Diagnostics
 * Copyright (C) 2002-2005 Christian Schallhart
 *
 * For permission to use, modify, copy, or distribute this software,
 * contact the author (christian@schallhart.net). 
 */

#ifndef DIAGNOSTICS_UTIL_COMPILATION_MODE_TS__INCLUDE_GUARD
#define DIAGNOSTICS_UTIL_COMPILATION_MODE_TS__INCLUDE_GUARD

#include <diagnostics/frame/platform_config.hpp>

#include "library/source/util/dummy_values_for_tid_pid.ts.hpp"

#include <string>

/**
 * @brief used to generate different test data ids for different buid styles
 */
#if DIAGNOSTICS_SWITCH_SYSTEM_CALLS_ENABLED == 1
#  define DIAGNOSTICS_COMPILATION_MODE_ID  (::std::string("sys")+ \
                                           (::diagnostics::testing::Dummy_Values_For_Pid::is_pointer ? "p" : "i")+ \
                                           (::diagnostics::testing::Dummy_Values_For_Tid::is_pointer ? "p" : "i") )
#else
#  define DIAGNOSTICS_COMPILATION_MODE_ID (::std::string("nosys"))
#endif

#endif
// vim:ts=4:sw=4
