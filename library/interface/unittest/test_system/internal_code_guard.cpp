/*
 * Diagnostics - A Framework for Program Monitoring and Diagnostics
 * Copyright (C) 2002-2005 Christian Schallhart
 *
 * For permission to use, modify, copy, or distribute this software,
 * contact the author (christian@schallhart.net). 
 */

/**
 * @file library/interface/unittest/test_system/internal_code_guard.cpp
 *
 * @brief [LEVEL: pre-alpha] implementation of class @ref
 * diagnostics::unittest::internal::Internal_Code_Guard
 *
 * $Id: internal_code_guard.cpp,v 1.6 2005/06/10 13:39:57 schallha Exp $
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

