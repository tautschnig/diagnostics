
#ifndef DIAGNOSTICS__UNITTEST__TEST_SYSTEM_CORE__RUN_TEST_SUITE_TRAVERSAL_HPP__INCLUDE_GUARD
#define DIAGNOSTICS__UNITTEST__TEST_SYSTEM_CORE__RUN_TEST_SUITE_TRAVERSAL_HPP__INCLUDE_GUARD

#include "library/source/unittest/test_system_core/test_suite_traversal.hpp"


DIAGNOSTICS_NAMESPACE_BEGIN;
UNITTEST_NAMESPACE_BEGIN;

class Run_Test_Suite_Traversal :
    public Test_Suite_Traversal
{
public:
    virtual ~Run_Test_Suite_Traversal();
    Run_Test_Suite_Traversal(Test_Data * const test_data);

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
    Test_Data * const m_test_data;
};


UNITTEST_NAMESPACE_END;
DIAGNOSTICS_NAMESPACE_END;

#endif

