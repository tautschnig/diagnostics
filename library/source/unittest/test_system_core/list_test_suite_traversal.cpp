
#include "library/source/unittest/test_system_core/list_test_suite_traversal.hpp"

DIAGNOSTICS_NAMESPACE_BEGIN;
UNITTEST_NAMESPACE_BEGIN;

List_Test_Suite_Traversal::~List_Test_Suite_Traversal()
{
}

List_Test_Suite_Traversal::List_Test_Suite_Traversal(::std::ostream & stream)
    : m_stream(stream),
      m_indentation(0),
      m_test_case_count(0)
{
}

void List_Test_Suite_Traversal::visit_hook(Test_Suite const * const test_suite,
					  ::std::vector< ::std::string> const & path,
					  Level_t const level)
{
    for(int i=0;i<m_indentation;++i) m_stream << ' ';
    m_stream << "Suite " << test_suite->name() << ::std::endl;
    m_indentation+=2;
}

void List_Test_Suite_Traversal::leave_hook(Test_Suite const * const test_suite,
					   ::std::vector< ::std::string> const & path,
					   Level_t const level)
{
    m_indentation-=2;
}


void List_Test_Suite_Traversal::visit_hook(Test_Case const * const test_case,
					  ::std::vector< ::std::string> const & path,
					  Level_t const level)
{
    for(int i=0;i<m_indentation;++i) m_stream << ' ';
    m_stream << "Case " << test_case->name() 
	     << " (timeout: " << test_case->timeout() 
	     << (test_case->is_rerunable() ? " is_rerunable: yes)" : " is_rerunable: no)") 
	     << ::std::endl;
    ++m_test_case_count;
}


UNITTEST_NAMESPACE_END;
DIAGNOSTICS_NAMESPACE_END;
