
#include <diagnostics/unittest/test_exception.hpp>

DIAGNOSTICS_NAMESPACE_BEGIN;
UNITTEST_NAMESPACE_BEGIN;

char const * Test_Exception::name() const
    throw()
{
    return "Test_Exception";
}


char const * Test_System_Exception::name() const
    throw()
{
    return "Test_System_Exception";
}


UNITTEST_NAMESPACE_END;
DIAGNOSTICS_NAMESPACE_END;
