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
 * $Id: logging_mutex.cpp,v 1.4 2005/06/17 14:13:17 schallha Exp $
 *
 * @author Christian Schallhart
 */

#include "library/source/frame/logging_mutex.hpp"


#if DIAGNOSTICS_USE_ACE == 1

DIAGNOSTICS_NAMESPACE_BEGIN;
INTERNAL_NAMESPACE_BEGIN;

Lock_Guard::Mutex_t* Lock_Guard::m_mutex=NULL;

#  if DIAGNOSTICS_CHECK_FOR_NESTING == 1
int Lock_Guard::m_nesting_count=0;
#  endif

INTERNAL_NAMESPACE_END;
DIAGNOSTICS_NAMESPACE_END;

#endif

