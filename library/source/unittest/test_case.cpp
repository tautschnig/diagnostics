
#include <diagnostics/unittest/test_case.hpp>
#include "library/source/unittest/name_separators.hpp"

DIAGNOSTICS_NAMESPACE_BEGIN;
UNITTEST_NAMESPACE_BEGIN;

Test_Case::Test_Case(::std::string const & name,
		     int const timeout,
		     Level_t const test_level,
		     bool const is_rerunable) 
    throw(Test_System_Exception)
    : m_name(name),
      m_timeout(timeout),
      m_test_level(test_level),
      m_is_rerunable(is_rerunable)
{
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
