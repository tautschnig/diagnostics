/**
 * @file library/interface/unittest/test_system/internal_code_guard.cpp
 * @brief [LEVEL: pre-alpha] implementation of class @ref Internal_Code_Guard
 *
 * $Id: internal_code_guard.cpp,v 1.4 2003/05/22 14:28:04 christian Exp $
 * 
 * @author Christian Schallhart
 */

#include <diagnostics/unittest/test_system/internal_code_guard.hpp>

DIAGNOSTICS_NAMESPACE_BEGIN;
UNITTEST_NAMESPACE_BEGIN;
INTERNAL_NAMESPACE_BEGIN;

#if DIAGNOSTICS_USE_ACE == 1
#else 
int Internal_Code_Guard::m_nesting_level=0;
#endif

INTERNAL_NAMESPACE_END;
UNITTEST_NAMESPACE_END;
DIAGNOSTICS_NAMESPACE_END;

