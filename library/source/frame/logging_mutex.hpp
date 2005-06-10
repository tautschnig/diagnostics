/*
 * Diagnostics - A Framework for Program Monitoring and Diagnostics
 * Copyright (C) 2002-2005 Christian Schallhart
 *
 * For permission to use, modify, copy, or distribute this software,
 * contact the author (christian@schallhart.net). 
 */

/**
 * @file "library/source/frame/logging_mutex.hpp"
 *
 * $Id: logging_mutex.hpp,v 1.4 2005/06/10 13:39:56 schallha Exp $
 *
 * @author Christian Schallhart
 *
 * @brief [LEVEL: alpha] the two macros
 * @ref DIAGNOSTICS_LOGGING_FACILITY_LOCK_GUARD
 * @ref DIAGNOSTICS_LOGGING_FACILITY_LOCK_IS_NESTED
 *
 */
#ifndef DIAGNOSTICS__SOURCE__FRAME__LOGGING_MUTEX_HPP__INCLUDE_GUARD
#define DIAGNOSTICS__SOURCE__FRAME__LOGGING_MUTEX_HPP__INCLUDE_GUARD

#include <diagnostics/frame/config.hpp>

#if DIAGNOSTICS_USE_ACE == 1
#  include <diagnostics/frame/namespace.hpp>
#  include <ace/Synch.h>

DIAGNOSTICS_NAMESPACE_BEGIN;
INTERNAL_NAMESPACE_BEGIN;
/**
 * @brief Simple Lock Guard with a method to check for nesting.
 *
 * If @ref DIAGNOSTICS_CHECK_FOR_NESTING != 1 @ref nesting always
 * returns false -- and a non recursive mutex is used. The @ref
 * m_mutex is created on the heap to allow usage even during static
 * initialization.
 *
 * @todo Check for mutex mess-ups.
 */
class Lock_Guard
{
private:
#  if DIAGNOSTICS_CHECK_FOR_NESTING == 1
    typedef ACE_Recursive_Thread_Mutex Mutex_t;
#  else
    typedef ACE_Thread_Mutex Mutex_t;
#endif

    static Mutex_t *m_mutex;
    
public:
    Lock_Guard() 
    {
	if(m_mutex==NULL) m_mutex=new Mutex_t();
	m_mutex->acquire();
    }
    ~Lock_Guard()
    {
	m_mutex->release();
    }

#  if DIAGNOSTICS_CHECK_FOR_NESTING == 1
    inline bool nesting() 
    {
	return m_mutex->get_nesting_level()!=1;
    }
#  else
    inline bool nesting() 
    {
	return false;
    }
#  endif    
};

INTERNAL_NAMESPACE_END;
DIAGNOSTICS_NAMESPACE_END;

/**
 * @brief acquires logging framework mutex
 *
 * @todo throw if the mutex is messed up
 */
#  define DIAGNOSTICS_LOGGING_FACILITY_LOCK_GUARD(NAME) ::DIAGNOSTICS_NAMESPACE::INTERNAL_NAMESPACE::Lock_Guard NAME

/**
 * @brief returns true if nesting occured
 */
#  if DIAGNOSTICS_CHECK_FOR_NESTING == 1
#    define DIAGNOSTICS_LOGGING_FACILITY_LOCK_IS_NESTED(NAME) (NAME.nesting())  
#  else
#    define DIAGNOSTICS_LOGGING_FACILITY_LOCK_IS_NESTED(NAME) false
#  endif    


#else 
#  define DIAGNOSTICS_LOGGING_FACILITY_LOCK_GUARD(NAME)     ((void)0)
#  define DIAGNOSTICS_LOGGING_FACILITY_LOCK_IS_NESTED(NAME) false
#endif


#endif
