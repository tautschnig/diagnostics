
#include <diagnostics/unittest/test_suite.hpp>

DIAGNOSTICS_NAMESPACE_BEGIN;
UNITTEST_NAMESPACE_BEGIN;

Test_Suite::Test_Suite(::std::string const & name) :
    m_name(name)
{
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
    m_test_cases.push_back(test_case);
}

void Test_Suite::add(Test_Suite* const test_suite) 
{
    m_test_suites.push_back(test_suite);
}


UNITTEST_NAMESPACE_END;
DIAGNOSTICS_NAMESPACE_END;
