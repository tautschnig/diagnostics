#ifndef DIAGNOSTICS__EXECUTABLES__SOURCE__TEST_TEST_CASE_HPP__INCLUDE_GUARD
#define DIAGNOSTICS__EXECUTABLES__SOURCE__TEST_TEST_CASE_HPP__INCLUDE_GUARD

#include <diagnostics/unittest/test_case.hpp>
#include <diagnostics/unittest.hpp>


TESTING_NAMESPACE_BEGIN;
INTERNAL_NAMESPACE_BEGIN;

class Test_Test_Case :
    public ::diagnostics::unittest::Test_Case
{
    typedef ::diagnostics::unittest::Test_Case Super;
public:
    Test_Test_Case(::std::string const & name,
		   int const timeout,
		   bool const is_rerunable,
		   bool const testable_at_prod,
		   bool const testable_at_debug,
		   bool const testable_at_audit) 
	: Super(name,
		timeout,
		is_rerunable,
		testable_at_prod,
		testable_at_debug,
		testable_at_audit)
    {
    }
    

    virtual void run(::diagnostics::unittest::Test_Data & test_data) const 
    {
    }
};

INTERNAL_NAMESPACE_END;
TESTING_NAMESPACE_END;


#endif
