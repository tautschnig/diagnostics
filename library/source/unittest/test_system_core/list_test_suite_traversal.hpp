
#ifndef DIAGNOSTICS__UNITTEST__TEST_SYSTEM_CORE__LIST_TEST_SUITE_TRAVERSAL_HPP__INCLUDE_GUARD
#define DIAGNOSTICS__UNITTEST__TEST_SYSTEM_CORE__LIST_TEST_SUITE_TRAVERSAL_HPP__INCLUDE_GUARD

#include "library/source/unittest/test_system_core/test_suite_traversal.hpp"

#include <iostream>

DIAGNOSTICS_NAMESPACE_BEGIN;
UNITTEST_NAMESPACE_BEGIN;

class List_Test_Suite_Traversal :
    public Test_Suite_Traversal
{
public:
    virtual ~List_Test_Suite_Traversal();
    List_Test_Suite_Traversal(::std::ostream & stream);

    inline int test_case_count() const throw() { return m_test_case_count; }

protected:
    virtual void visit_hook(Test_Suite const * const test_suite,
			    ::std::vector< ::std::string> const & path,
			    Level_t const level);
    virtual void leave_hook(Test_Suite const * const test_suite,
			    ::std::vector< ::std::string> const & path,
			    Level_t const level);
    virtual void visit_hook(Test_Case const * const test_case,
			    ::std::vector< ::std::string> const & path,
			    Level_t const level);
private:
    ::std::ostream & m_stream;
    int m_indentation;
    int m_test_case_count;
};


UNITTEST_NAMESPACE_END;
DIAGNOSTICS_NAMESPACE_END;

#endif

