
#include <diagnostics/unittest/test_case.hpp>

#include "library/source/unittest/name_separators.hpp"


DIAGNOSTICS_NAMESPACE_BEGIN;
UNITTEST_NAMESPACE_BEGIN;

Test_Case::Test_Case(::std::string const & name,
		     int const timeout,
		     bool const is_rerunable,
		     bool const testable_at_prod,
		     bool const testable_at_debug,
		     bool const testable_at_audit) 
    : m_name(name),
      m_timeout(timeout),
      m_is_rerunable(is_rerunable),
      m_testable_at( (testable_at_prod  ? (1 << level_prod)  : 0)
		    |(testable_at_debug ? (1 << level_debug) : 0)
		    |(testable_at_audit ? (1 << level_audit) : 0))
{
    if(m_timeout<0) throw Test_System_Exception("Negative timeout value");

    if(::std::string::npos!=name.find(DIAGNOSTICS_UNITTEST_TEST_CASE_NAME_SEPARATOR))
	throw Test_System_Exception("A Test_Suit name is not allowed to contain '" 
			     DIAGNOSTICS_UNITTEST_TEST_CASE_NAME_SEPARATOR 
			     "'");
    if(::std::string::npos!=name.find(DIAGNOSTICS_UNITTEST_TEST_DATA_NAME_SEPARATOR))
	throw Test_System_Exception("A Test_Suit name is not allowed to contain '" 
			     DIAGNOSTICS_UNITTEST_TEST_DATA_NAME_SEPARATOR 
			     "'");
}

Test_Case::~Test_Case()
{
}


UNITTEST_NAMESPACE_END;
DIAGNOSTICS_NAMESPACE_END;
