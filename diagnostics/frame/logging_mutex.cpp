/*
 * Diagnostics - A Framework for Program Monitoring and Diagnostics
 * Copyright (C) 2002-2005 Christian Schallhart
 *
 * For permission to use, modify, copy, or distribute this software,
 * contact the author (christian@schallhart.net). 
 */

/**
 * @file diagnostics/frame/logging_mutex.cpp
 *
 * @brief [LEVEL: alpha] Implementation of @ref diagnostics::internal::Lock_Guard
 *
 * $Id: logging_mutex.cpp,v 1.6 2005/06/23 09:54:29 esdentem Exp $
 *
 * @author Christian Schallhart
 */

#include <diagnostics/frame/logging_mutex.hpp>


////////////////////////////////////////////////////////////////////////////////
//
// check for recursion but no mutex
//
#if DIAGNOSTICS_INTERNAL_SWITCH_MUTEX == 3
DIAGNOSTICS_NAMESPACE_BEGIN;
INTERNAL_NAMESPACE_BEGIN;
int Lock_Guard::m_nesting_count=0;
INTERNAL_NAMESPACE_END;
DIAGNOSTICS_NAMESPACE_END;
#endif




#if DIAGNOSTICS_INTERNAL_SWITCH_USE_ACE == 1

////////////////////////////////////////////////////////////////////////////////
//
// Use ACE for non-recursive, multithreaded solution
//
#  if DIAGNOSTICS_INTERNAL_SWITCH_MUTEX == 1
DIAGNOSTICS_NAMESPACE_BEGIN;
INTERNAL_NAMESPACE_BEGIN;
Lock_Guard::Mutex_t * Lock_Guard::m_mutex=NULL;
INTERNAL_NAMESPACE_END;
DIAGNOSTICS_NAMESPACE_END;
#  endif


////////////////////////////////////////////////////////////////////////////////
//
// Use ACE for recursive, multithreaded solution
//
#  if DIAGNOSTICS_INTERNAL_SWITCH_MUTEX == 2
DIAGNOSTICS_NAMESPACE_BEGIN;
INTERNAL_NAMESPACE_BEGIN;
Lock_Guard::Mutex_t * Lock_Guard::m_mutex=NULL;
int Lock_Guard::m_nesting_count=0;
INTERNAL_NAMESPACE_END;
DIAGNOSTICS_NAMESPACE_END;
#  endif
#endif



// vim:ts=4:sw=4
