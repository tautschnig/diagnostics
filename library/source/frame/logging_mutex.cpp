/*
 * Diagnostics - A Framework for Program Monitoring and Diagnostics
 * Copyright (C) 2002-2005 Christian Schallhart
 *
 * For permission to use, modify, copy, or distribute this software,
 * contact the author (christian@schallhart.net). 
 */

/**
 * @file "library/source/frame/logging_mutex.cpp"
 *
 * @brief [LEVEL: alpha] Implementation of @ref diagnostics::internal::Lock_Guard
 *
 * $Id: logging_mutex.cpp,v 1.6 2005/06/23 09:54:29 esdentem Exp $
 *
 * @author Christian Schallhart
 */

#include "library/source/frame/logging_mutex.hpp"

#if DIAGNOSTICS_SWITCH_SYSTEM_CALLS_ENABLED == 1

#  if DIAGNOSTICS_INTERNAL_SWITCH_USE_ACE == 1

DIAGNOSTICS_NAMESPACE_BEGIN;
INTERNAL_NAMESPACE_BEGIN;

#    if DIAGNOSTICS_SWITCH_CHECK_FOR_NESTING == 1
int Lock_Guard::m_nesting_count=0;
#    endif
Lock_Guard::Mutex_t* Lock_Guard::m_mutex=NULL;

INTERNAL_NAMESPACE_END;
DIAGNOSTICS_NAMESPACE_END;

#  endif // DIAGNOSTICS_INTERNAL_SWITCH_USE_ACE == 1
#else 
#  if DIAGNOSTICS_SWITCH_CHECK_FOR_NESTING == 1
int Lock_Guard::m_nesting_count=0;
#  endif // DIAGNOSTICS_SWITCH_CHECK_FOR_NESTING == 1
#endif // DIAGNOSTICS_SWITCH_CHECK_FOR_NESTING

// vim:ts=4:sw=4
