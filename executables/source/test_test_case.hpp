#ifndef DIAGNOSTICS__EXECUTABLES__SOURCE__TEST_TEST_CASE_HPP__INCLUDE_GUARD
#define DIAGNOSTICS__EXECUTABLES__SOURCE__TEST_TEST_CASE_HPP__INCLUDE_GUARD

#include <diagnostics/unittest/test_case.hpp>
#include <diagnostics/unittest.hpp>


TESTING_NAMESPACE_BEGIN;

class Test_Test_Case :
    public ::diagnostics::unittest::Std_Test_Case
{
    typedef ::diagnostics::unittest::Std_Test_Case Super;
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
		testable_at_audit,
		static_cast< ::diagnostics::Level_t>(DEBUG__LEVEL__))
    {
    }
    

    virtual void run(::diagnostics::unittest::Test_Data & test_data) const 
    {
    }
};

class Stupid_Test_Case :
    public Test_Test_Case
{
    typedef Test_Test_Case Super;
public:
    Stupid_Test_Case(::std::string const & name) 
	: Super(name,0,true,true,true,true)
    {
    }
};


TESTING_NAMESPACE_END;


#endif
