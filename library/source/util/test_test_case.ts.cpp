
#include "library/source/util/test_test_case.ts.hpp"

DIAGNOSTICS_NAMESPACE_BEGIN;
UNITTEST_NAMESPACE_BEGIN;
TEST_NAMESPACE_BEGIN;

Test_Test_Case::Test_Test_Case(::std::string const & name,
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


void Test_Test_Case::run(::diagnostics::unittest::Test_Data & test_data) const 
{
}


Stupid_Test_Case::Stupid_Test_Case(::std::string const & name) 
    : Super(name,0,true,true,true,true)
{
}

TEST_NAMESPACE_END;
UNITTEST_NAMESPACE_END;
DIAGNOSTICS_NAMESPACE_END;

