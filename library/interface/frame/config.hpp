/*
 * Diagnostics - A Framework for Program Monitoring and Diagnostics
 * Copyright (C) 2002-2005 Christian Schallhart
 *
 * For permission to use, modify, copy, or distribute this software,
 * contact the author (christian@schallhart.net). 
 */

/**
 * @file diagnostics/frame/config.hpp
 *
 * $Id: config.hpp,v 1.9 2005/06/10 13:39:58 schallha Exp $
 *
 * @author Christian Schallhart
 *
 * @brief [LEVEL: alpha] Configuration for the logging framework:
 * there are two options -- to use ACE or not, and if yes, to check
 * against nested logging.  If ACE is used, then the records contain
 * the hostname, the process id, the thread id and a time-stamp.
 */

#ifndef DIAGNOSTICS__FRAME__CONFIG_HPP__INCLUDE_GUARD
#define DIAGNOSTICS__FRAME__CONFIG_HPP__INCLUDE_GUARD

#include <diagnostics/frame/namespace.hpp>

/**
 * @brief set to throw() if you have ::std::exception::~exception()
 * and ::std::exception::~what() declared with throw()
 */
#ifndef DIAGNOSTICS_EXCEPTIONS_THROW_DECL
#  define DIAGNOSTICS_EXCEPTIONS_THROW_DECL throw()
#endif

/**
 * @brief set to 1 to use ACE
 */
#ifndef DIAGNOSTICS_USE_ACE
#  define DIAGNOSTICS_USE_ACE 1
#endif

/**
 * @brief set to 1 to check against nested logging
 */
#ifndef DIAGNOSTICS_CHECK_FOR_NESTING
// currently broken: ACE does not return the correct nesting level
#  define DIAGNOSTICS_CHECK_FOR_NESTING 0
#endif

#if DIAGNOSTICS_USE_ACE == 1

#  include <ace/OS.h> // for pid_t and ACE_thread_t

/**
 * @brief set to 1 if hostname, process id, thread id and timestamps are enabled
 */
#  define DIAGNOSTICS_SYSTEM_CALLS_ENABLED 1

DIAGNOSTICS_NAMESPACE_BEGIN;

typedef pid_t Pid_t;
typedef ACE_thread_t Tid_t;

typedef long Sec_t;
typedef long Usec_t;


DIAGNOSTICS_NAMESPACE_END;

#else

#  define DIAGNOSTICS_SYSTEM_CALLS_ENABLED 0

#endif


#endif
