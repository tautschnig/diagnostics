/**
 * @file
 * $Id: config.hpp,v 1.4 2003/03/16 02:43:01 christian Exp $
 *
 * @author Christian Schallhart
 *
 * @brief Configuration for the logging framework: there are two
 * options -- to use ACE or not, and if yes, to check against nested
 * logging.  If ACE is used, then the records contain the hostname,
 * the process id, the thread id and a time-stamp.
 */

#ifndef DIAGNOSTICS__FRAME__CONFIG_HPP__INCLUDE_GUARD
#define DIAGNOSTICS__FRAME__CONFIG_HPP__INCLUDE_GUARD

#include <diagnostics/frame/namespace.hpp>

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
#  define DIAGNOSTICS_CHECK_FOR_NESTING 1
#endif


#if DIAGNOSTICS_USE_ACE == 1

#  include <ace/OS.h> // for pid_t and ACE_thread_t

DIAGNOSTICS_NAMESPACE_BEGIN;

typedef pid_t Pid_t;
typedef ACE_thread_t Tid_t;

typedef long Sec_t;
typedef long Usec_t;

DIAGNOSTICS_NAMESPACE_END;


#endif


#endif
