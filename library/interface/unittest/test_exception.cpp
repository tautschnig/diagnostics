/**
 * @file library/interface/unittest/test_exception.cpp
 *
 * @brief [LEVEL: alpha] implementation of @ref
 * diagnostics::unittest::Test_Exception and @ref
 * diagnostics::unittest::Test_System_Exception classes
 *
 * $Id: test_exception.cpp,v 1.5 2003/07/28 19:28:55 christian Exp $
 * 
 * @author Christian Schallhart
 */

#include <diagnostics/unittest/test_exception.hpp>

DIAGNOSTICS_NAMESPACE_BEGIN;
UNITTEST_NAMESPACE_BEGIN;

Test_Exception::~Test_Exception()
{
}

Test_System_Exception::~Test_System_Exception()
{
}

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
