
#include <diagnostics/unittest/test_system/test_list_result.hpp>

DIAGNOSTICS_NAMESPACE_BEGIN;
UNITTEST_NAMESPACE_BEGIN;

Test_List_Result::Test_List_Result(::std::string const & name,
				   int const timeout,
				   bool const is_rerunable,
				   bool const is_testable_at_prod,
				   bool const is_testable_at_debug,
				   bool const is_testable_at_audit)
    : m_test_case_name(name),
      m_timeout(timeout),
      m_is_rerunable(is_rerunable)
{
    m_levels=(is_testable_at_prod ? (1<<level_prod) : 0)
	+(is_testable_at_debug ? (1<<level_debug) : 0)
	+(is_testable_at_audit ? (1<<level_audit) : 0);
}




Test_List_Result::Test_List_Result() 
    : m_test_case_name(),
      m_timeout(0),
      m_is_rerunable(0),
      m_levels(0)
{
}

Test_List_Result::Test_List_Result(Self const & other)
    : m_test_case_name(other.m_test_case_name),
      m_timeout(other.m_timeout),
      m_is_rerunable(other.m_is_rerunable),
      m_levels(other.m_levels)
{
}

Test_List_Result & Test_List_Result::operator=(Self const & other)
{
    m_test_case_name=other.m_test_case_name;
    m_timeout=other.m_timeout;
    m_is_rerunable=other.m_is_rerunable;
    m_levels=other.m_levels;
    return *this;
}    


UNITTEST_NAMESPACE_END;
DIAGNOSTICS_NAMESPACE_END;

::std::ostream & operator<<(::std::ostream & stream, ::diagnostics::unittest::Test_List_Result const & r)
{
    using namespace diagnostics;
    
    stream << r.test_case_name() 
	   << " timeout: " << r.timeout() 
	   << (r.is_rerunable() ? " is_rerunable: true" : " is_rerunable: false")
	   << " testable at: " 
	   << (r.is_testable_at(level_audit) ? "AUD " : "    ")
	   << (r.is_testable_at(level_debug) ? "DEB " : "    ")
	   << (r.is_testable_at(level_prod)  ? "PRO " : "    ")
	   << '\n';
    return stream;
}
