
#include <diagnostics/unittest/test_suite.hpp>
#include "library/source/unittest/name_separators.hpp"

DIAGNOSTICS_NAMESPACE_BEGIN;
UNITTEST_NAMESPACE_BEGIN;

Test_Suite::Test_Suite(::std::string const & name) 
    : m_name(name)
      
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

Test_Suite::~Test_Suite()
{
    {
	Test_Cases_t::iterator current(m_test_cases.begin());
	Test_Cases_t::iterator const end (m_test_cases.end());
	for(;current!=end;++current) delete *current;
    }
    
    {
	Test_Suites_t::iterator current(m_test_suites.begin());
	Test_Suites_t::iterator const end (m_test_suites.end());
	for(;current!=end;++current) delete *current;
    }
}

void Test_Suite::add(Test_Case* const test_case) 
{
    if(test_case==NULL)	throw Test_System_Exception("test_case==NULL");
    if(test_case->name().size()==0) throw Test_System_Exception("tried to a add an unnamed test_case");    

    Test_Cases_t::const_iterator current(m_test_cases.begin());
    Test_Cases_t::const_iterator const end (m_test_cases.end());
    for(;current!=end;++current)
	if((*current)->name()==test_case->name())
	    throw Test_System_Exception("A Test_Case with name " + test_case->name() + " already exists.");
    

    m_test_cases.push_back(test_case);
}

void Test_Suite::add(Test_Suite* const test_suite) 
{
    if(test_suite==NULL) throw Test_System_Exception("test_suite==NULL");
    if(test_suite->name().size()==0) throw Test_System_Exception("tried to a add an unnamed test_suite");

    Test_Suites_t::const_iterator current(m_test_suites.begin());
    Test_Suites_t::const_iterator const end (m_test_suites.end());
    for(;current!=end;++current)
	if((*current)->name()==test_suite->name())
	    throw Test_System_Exception("A Test_Suite with name " + test_suite->name() + " already exists.");

    m_test_suites.push_back(test_suite);
}


UNITTEST_NAMESPACE_END;
DIAGNOSTICS_NAMESPACE_END;
