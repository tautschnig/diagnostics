/*
 * Diagnostics - A Framework for Program Monitoring and Diagnostics
 * Copyright (C) 2002-2005 Christian Schallhart
 *
 * For permission to use, modify, copy, or distribute this software,
 * contact the author (christian@schallhart.net). 
 */

/**
 * @file diagnostics/instrumentation.hpp
 *
 * $Id$
 *
 * @author Christian Schallhart
 *
 * @brief [LEVEL: beta] Use-Case: The include file is used in a
 * main-component (i.e., a component which contains the main()
 * procedure) to switch on instrumentation analysis. 
 *
 * @attention: Causes Instrumentation Allocations/Deallocations to be slow!
 */


#ifndef DIAGNOSTICS__INSTRUMENTATION__INCLUDE_GUARD
#define DIAGNOSTICS__INSTRUMENTATION__INCLUDE_GUARD

#include <diagnostics/extensions/instrumentation/annotations.hpp>

// ATTENTION: defined a second time in diagnostics/annotations.hpp
#ifndef DIAGNOSTICS_DEBUG__LEVEL__
#  define DIAGNOSTICS_DEBUG__LEVEL__ 2
#endif

////////////////////////////////////////////////////////////////////////////////

// AUDIT

#if DIAGNOSTICS_DEBUG__LEVEL__ > 1

#  define DIAGNOSTICS_AUDIT_INSTRUMENT_C_CALL1(LIB_NAME,RETURN_TYPE,PROC,ARGS,THROW,CALL,MESG) \
          DIAGNOSTICS_BASE_INSTRUMENT_C_CALL1(::diagnostics::LEVEL_AUDIT,LIB_NAME,RETURN_TYPE,PROC,ARGS,THROW,CALL,MESG) 

#  define DIAGNOSTICS_AUDIT_INSTRUMENT_C_CALL(LIB_NAME,RETURN_TYPE,PROC,ARGS,THROW,CALL) \
          DIAGNOSTICS_BASE_INSTRUMENT_C_CALL(::diagnostics::LEVEL_AUDIT,LIB_NAME,RETURN_TYPE,PROC,ARGS,THROW,CALL) 

#else 

#  define DIAGNOSTICS_AUDIT_INSTRUMENT_C_CALL1(LIB_NAME,RETURN_TYPE,PROC,ARGS,THROW,CALL,MESG)
          void do_not_call_this_method_which_is_only_declared_for_a_semicolon(void)
#  define DIAGNOSTICS_AUDIT_INSTRUMENT_C_CALL(LIB_NAME,RETURN_TYPE,PROC,ARGS,THROW,CALL) 
          void do_not_call_this_method_which_is_only_declared_for_a_semicolon(void)
#endif

////////////////////////////////////////////////////////////////////////////////

// DEBUG

#if DIAGNOSTICS_DEBUG__LEVEL__ > 0

#  define DIAGNOSTICS_DEBUG_INSTRUMENT_C_CALL1(LIB_NAME,RETURN_TYPE,PROC,ARGS,THROW,CALL,MESG) \
          DIAGNOSTICS_BASE_INSTRUMENT_C_CALL1(::diagnostics::LEVEL_DEBUG,LIB_NAME,RETURN_TYPE,PROC,ARGS,THROW,CALL,MESG) 

#  define DIAGNOSTICS_DEBUG_INSTRUMENT_C_CALL(LIB_NAME,RETURN_TYPE,PROC,ARGS,THROW,CALL) \
          DIAGNOSTICS_BASE_INSTRUMENT_C_CALL(::diagnostics::LEVEL_DEBUG,LIB_NAME,RETURN_TYPE,PROC,ARGS,THROW,CALL) 

#else 

#  define DIAGNOSTICS_DEBUG_INSTRUMENT_C_CALL1(LIB_NAME,RETURN_TYPE,PROC,ARGS,THROW,CALL,MESG)
          void do_not_call_this_method_which_is_only_declared_for_a_semicolon(void)
#  define DIAGNOSTICS_DEBUG_INSTRUMENT_C_CALL(LIB_NAME,RETURN_TYPE,PROC,ARGS,THROW,CALL) 
          void do_not_call_this_method_which_is_only_declared_for_a_semicolon(void)
#endif

////////////////////////////////////////////////////////////////////////////////

// PROD

#define DIAGNOSTICS_PROD_INSTRUMENT_C_CALL1(LIB_NAME,RETURN_TYPE,PROC,ARGS,THROW,CALL,MESG) \
        DIAGNOSTICS_BASE_INSTRUMENT_C_CALL1(::diagnostics::LEVEL_PROD,LIB_NAME,RETURN_TYPE,PROC,ARGS,THROW,CALL,MESG) 

#define DIAGNOSTICS_PROD_INSTRUMENT_C_CALL(LIB_NAME,RETURN_TYPE,PROC,ARGS,THROW,CALL) \
        DIAGNOSTICS_BASE_INSTRUMENT_C_CALL(::diagnostics::LEVEL_PROD,LIB_NAME,RETURN_TYPE,PROC,ARGS,THROW,CALL) 

#endif

// vim:ts=4:sw=4

