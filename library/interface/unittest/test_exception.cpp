/**
 * @file library/interface/unittest/test_exception.cpp
 * @brief [LEVEL: alpha] implementation of @ref Test_Exception and
 * @ref Test_System_Exception classes
 *
 * $Id: test_exception.cpp,v 1.3 2003/04/27 23:50:43 christian Exp $
 * 
 * @author Christian Schallhart
 */

#include <diagnostics/unittest/test_exception.hpp>

DIAGNOSTICS_NAMESPACE_BEGIN;
UNITTEST_NAMESPACE_BEGIN;

char const * Test_Exception::name() const
{
    return "Test_Exception";
}


char const * Test_System_Exception::name() const
{
    return "Test_System_Exception";
}


UNITTEST_NAMESPACE_END;
DIAGNOSTICS_NAMESPACE_END;
