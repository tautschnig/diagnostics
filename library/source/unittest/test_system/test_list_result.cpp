
#include <diagnostics/unittest/test_system/test_list_result.hpp>

#include <iomanip>

DIAGNOSTICS_NAMESPACE_BEGIN;
UNITTEST_NAMESPACE_BEGIN;

Test_List_Result::Test_List_Result(::std::string const & path,
				   int const timeout,
				   bool const is_rerunable,
				   bool const is_testable_at_prod,
				   bool const is_testable_at_debug,
				   bool const is_testable_at_audit)
    : m_test_case_path(path),
      m_timeout(timeout),
      m_is_rerunable(is_rerunable),
      m_levels((is_testable_at_prod ? (1<<level_prod) : 0)
	       |(is_testable_at_debug ? (1<<level_debug) : 0)
	       |(is_testable_at_audit ? (1<<level_audit) : 0))
{
}




Test_List_Result::Test_List_Result() 
    : m_test_case_path(),
      m_timeout(0),
      m_is_rerunable(0),
      m_levels(0)
{
}

Test_List_Result::Test_List_Result(Self const & other)
    : m_test_case_path(other.m_test_case_path),
      m_timeout(other.m_timeout),
      m_is_rerunable(other.m_is_rerunable),
      m_levels(other.m_levels)
{
}

Test_List_Result & Test_List_Result::operator=(Self const & other) 
{
    m_test_case_path=other.m_test_case_path;
    m_timeout=other.m_timeout;
    m_is_rerunable=other.m_is_rerunable;
    m_levels=other.m_levels;
    return *this;
}    

bool Test_List_Result::operator==(Self const & r) const
{
    return m_test_case_path==r.m_test_case_path
	&& m_timeout==r.m_timeout
	&& m_is_rerunable==r.m_is_rerunable
	&& m_levels==r.m_levels;
}


UNITTEST_NAMESPACE_END;
DIAGNOSTICS_NAMESPACE_END;



::std::ostream & operator<<(::std::ostream & stream, ::diagnostics::unittest::Test_List_Result const & r)
{
    using namespace diagnostics;
    
    stream << ::std::setw(4) << r.timeout() 
	   << (r.is_rerunable() ? " REPEAT " : " SINGLE ")
	   << (r.is_testable_at(level_audit) ? "AUD " : "    ")
	   << (r.is_testable_at(level_debug) ? "DEB " : "    ")
	   << (r.is_testable_at(level_prod)  ? "PRO " : "    ")
	   << r.test_case_path();
    return stream;
}
