#ifndef DIAGNOSTICS__UNITTEST__TEST_SYSTEM__TEST_SYSTEM_HPP__INCLUDE_GUARD
#define DIAGNOSTICS__UNITTEST__TEST_SYSTEM__TEST_SYSTEM_HPP__INCLUDE_GUARD

#include <diagnostics/frame/namespace.hpp>
#include <diagnostics/unittest/namespace.hpp>
#include <diagnostics/unittest/test_exception.hpp>
#include <diagnostics/unittest/test_suite.hpp>

DIAGNOSTICS_NAMESPACE_BEGIN;
UNITTEST_NAMESPACE_BEGIN;

class Test_System
{
public:
    virtual ~Test_System()
	throw();
    
    virtual void add(Test_Suite * const test_suite)
	throw(Test_System_Exception)
	=0;
    virtual void add(Test_Case * const test_case)
	throw(Test_System_Exception)
	=0;
    virtual void run()
	throw(Test_System_Exception)
	=0;
};

UNITTEST_NAMESPACE_END;
DIAGNOSTICS_NAMESPACE_END;


#endif
