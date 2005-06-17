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
 * $Id: logging_mutex.hpp,v 1.5 2005/06/17 14:13:17 schallha Exp $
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

#  define DIAGNOSTICS_RECURSIVE_MUTEX ACE_Recursive_Thread_Mutex
#  define DIAGNOSTICS_MUTEX ACE_Thread_Mutex

#  define DIAGNOSTICS_HAS_MUTEX 1
#else
#  define DIAGNOSTICS_HAS_MUTEX 0
#endif

#if DIAGNOSTICS_HAS_MUTEX == 1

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
#  if DIAGNOSTICS_CHECK_FOR_NESTING == 1
class Lock_Guard
{
private:
    typedef DIAGNOSTICS_RECURSIVE_MUTEX Mutex_t;
    static Mutex_t *m_mutex;
	static int m_nesting_count;
    
public:
    inline Lock_Guard() {
		if(m_mutex==NULL) {
			m_mutex=new Mutex_t();
			m_nesting_count=0;
		}
		m_mutex->acquire();
		++m_nesting_count;
    }


    inline ~Lock_Guard() {
		--m_nesting_count;
		m_mutex->release();
    }

    inline bool nesting() {
		return m_nesting_count!=1;
	}
};
#    define DIAGNOSTICS_LOGGING_FACILITY_LOCK_IS_NESTED(NAME) (NAME.nesting())
#  else

class Lock_Guard
{
private:
    typedef DIAGNOSTICS_MUTEX Mutex_t;
    static Mutex_t *m_mutex;
    
public:
    inline Lock_Guard() {
		if(m_mutex==NULL) 
			m_mutex=new Mutex_t();
		m_mutex->acquire();
    }

    inline ~Lock_Guard() {
		m_mutex->release();
    }
};
#    define DIAGNOSTICS_LOGGING_FACILITY_LOCK_IS_NESTED(NAME) false
#  endif    

INTERNAL_NAMESPACE_END;
DIAGNOSTICS_NAMESPACE_END;

/**
 * @brief acquires logging framework mutex
 *
 * @todo throw if the mutex is messed up
 */
#  define DIAGNOSTICS_LOGGING_FACILITY_LOCK_GUARD(NAME) ::DIAGNOSTICS_NAMESPACE::INTERNAL_NAMESPACE::Lock_Guard NAME

#else 
#  define DIAGNOSTICS_LOGGING_FACILITY_LOCK_GUARD(NAME)     ((void)0)
#  define DIAGNOSTICS_LOGGING_FACILITY_LOCK_IS_NESTED(NAME) false
#endif


#endif
