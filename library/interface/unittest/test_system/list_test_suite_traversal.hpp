#ifndef DIAGNOSTICS__UNITTEST__TEST_SYSTEM__LIST_TEST_SUITE_TRAVERSAL_HPP__INCLUDE_GUARD
#define DIAGNOSTICS__UNITTEST__TEST_SYSTEM__LIST_TEST_SUITE_TRAVERSAL_HPP__INCLUDE_GUARD

// used as base class
#include <diagnostics/unittest/test_system/test_suite_traversal.hpp>

// used in the interface by reference
#include <vector>

// used in the interface by reference
#include <string>

DIAGNOSTICS_NAMESPACE_BEGIN;
UNITTEST_NAMESPACE_BEGIN;

// used in the interface by reference
// <diagnostics/unittest/test_system/test_list_result.hpp>
class Test_List_Result;


class List_Test_Suite_Traversal :
    public Test_Suite_Traversal
{
public:
    typedef ::std::vector<Test_List_Result> Test_List_Results_t;

    virtual ~List_Test_Suite_Traversal();
    List_Test_Suite_Traversal(Test_List_Results_t & results);

protected:
    virtual void visit_hook(Test_Suite const & test_suite,
			    ::std::vector< ::std::string> const & path,
			    Level_t const level);
    virtual void leave_hook(Test_Suite const & test_suite,
			    ::std::vector< ::std::string> const & path,
			    Level_t const level);
    virtual void visit_hook(Test_Case const & test_case,
			    ::std::vector< ::std::string> const & path,
			    Level_t const level);
private:
    Test_List_Results_t & m_results;
};


UNITTEST_NAMESPACE_END;
DIAGNOSTICS_NAMESPACE_END;

#endif

