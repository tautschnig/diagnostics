

#include <diagnostics/unittest/std_test_case.hpp>

#include "library/source/unittest/name_separators.hpp"


DIAGNOSTICS_NAMESPACE_BEGIN;
UNITTEST_NAMESPACE_BEGIN;

Std_Test_Case::Std_Test_Case(::std::string const & name,
			     int const timeout,
			     bool const is_rerunable,
			     bool const testable_at_prod,
			     bool const testable_at_debug,
			     bool const testable_at_audit,
			     Level_t const build_level) 
    : m_name(name),
      m_timeout(timeout),
      m_is_rerunable(is_rerunable),
      m_testable_at((testable_at_prod   ? (1 << level_prod)  : 0)
		    |(testable_at_debug ? (1 << level_debug) : 0)
		    |(testable_at_audit ? (1 << level_audit) : 0)),
      m_build_level(build_level)
{
    if(m_timeout<0) throw Test_System_Exception("Negative timeout value");

    if(name.size()==0) throw Test_System_Exception("Empty Name");

    if(::std::string::npos!=name.find(DIAGNOSTICS_UNITTEST_TEST_CASE_NAME_SEPARATOR))
	throw Test_System_Exception("A Test_Suit name is not allowed to contain '" 
			     DIAGNOSTICS_UNITTEST_TEST_CASE_NAME_SEPARATOR 
			     "'");
    if(::std::string::npos!=name.find(DIAGNOSTICS_UNITTEST_TEST_DATA_NAME_SEPARATOR))
	throw Test_System_Exception("A Test_Suit name is not allowed to contain '" 
			     DIAGNOSTICS_UNITTEST_TEST_DATA_NAME_SEPARATOR 
			     "'");
}

bool Std_Test_Case::is_testable_at(Level_t const level) const 
{ 
    return (m_testable_at&(1<<level)); 
}

Level_t Std_Test_Case::build_level() const 
{
    return m_build_level;
}

 ::std::string const & Std_Test_Case::name() const 
{ 
    return m_name; 
}

 int Std_Test_Case::timeout() const { 
     return m_timeout; 
}
    
 bool Std_Test_Case::is_rerunable() const 
{ 
    return m_is_rerunable; 
}



UNITTEST_NAMESPACE_END;
DIAGNOSTICS_NAMESPACE_END;


