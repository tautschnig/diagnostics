/**
 * @file "library/source/frame/logging_mutex.cpp"
 *
 * @brief [LEVEL: alpha] Implementation of @ref Lock_Guard
 *
 * $Id: logging_mutex.cpp,v 1.1 2003/04/23 20:58:25 christian Exp $
 *
 * @author Christian Schallhart
 */

#include "library/source/frame/logging_mutex.hpp"


#if DIAGNOSTICS_USE_ACE == 1

DIAGNOSTICS_NAMESPACE_BEGIN;
INTERNAL_NAMESPACE_BEGIN;

Lock_Guard::Mutex_t* Lock_Guard::m_mutex=NULL;
INTERNAL_NAMESPACE_END;
DIAGNOSTICS_NAMESPACE_END;

#endif

