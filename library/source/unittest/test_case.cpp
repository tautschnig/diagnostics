
#include <diagnostics/unittest/test_case.hpp>

DIAGNOSTICS_NAMESPACE_BEGIN;
UNITTEST_NAMESPACE_BEGIN;

Test_Case::Test_Case(::std::string const & name,
		     int const timeout,
		     Level_t const test_level,
		     bool const is_rerunable) :
    m_name(name),
    m_timeout(timeout),
    m_test_level(test_level),
    m_is_rerunable(is_rerunable)
{
    
}


Test_Case::~Test_Case()
{
}


UNITTEST_NAMESPACE_END;
DIAGNOSTICS_NAMESPACE_END;
