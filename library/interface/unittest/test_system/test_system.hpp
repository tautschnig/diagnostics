#ifndef DIAGNOSTICS__UNITTEST__TEST_SYSTEM__TEST_SYSTEM_HPP__INCLUDE_GUARD
#define DIAGNOSTICS__UNITTEST__TEST_SYSTEM__TEST_SYSTEM_HPP__INCLUDE_GUARD

#include <diagnostics/frame/namespace.hpp>
#include <diagnostics/unittest/namespace.hpp>

DIAGNOSTICS_NAMESPACE_BEGIN;
UNITTEST_NAMESPACE_BEGIN;

// used in the interface by reference
// <diagnostics/unittest/test_suite.hpp>
class Test_Suite;

// used in the interface by reference
// <diagnostics/unittest/test_case.hpp>
class Test_Case;

class Test_System
{
public:
    /**
     * @throw never
     */
    virtual ~Test_System();

    /**
     * @throw Test_System_Exception
     */
    virtual void add(Test_Suite * const test_suite)
	=0;

    /**
     * @throw Test_System_Exception
     */
    virtual void add(Test_Case * const test_case)
	=0;

    /**
     * @throw Test_System_Exception
     */
    virtual void run()
	=0;
};

UNITTEST_NAMESPACE_END;
DIAGNOSTICS_NAMESPACE_END;


#endif
