#ifndef DIAGNOSTICS__UNITTEST__TEST_SYSTEM__RUN_TEST_SUITE_TRAVERSAL_HPP__INCLUDE_GUARD
#define DIAGNOSTICS__UNITTEST__TEST_SYSTEM__RUN_TEST_SUITE_TRAVERSAL_HPP__INCLUDE_GUARD

#include <diagnostics/frame/namespace.hpp>
#include <diagnostics/unittest/namespace.hpp>

#include <diagnostics/unittest/test_system/test_suite_traversal.hpp>
#include <diagnostics/unittest/test_system/test_run_result.hpp>


DIAGNOSTICS_NAMESPACE_BEGIN;
UNITTEST_NAMESPACE_BEGIN;

// used in the interface by reference
class Test_Data;

class Run_Test_Suite_Traversal :
    public Test_Suite_Traversal
{
    typedef Test_Suite_Traversal Super;
public:
    typedef ::std::vector<Test_Run_Result> Test_Run_Results_t;

    virtual ~Run_Test_Suite_Traversal();
    Run_Test_Suite_Traversal(Level_t const build_level,
			     Test_Data & test_data,
			     Test_Run_Results_t & results);
    /**
     * @throw anything
     */
    virtual void traverse(Test_Suite const & test_suite,
			  ::std::string mask,
			  Level_t const level);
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
    Level_t const m_build_level;
    Test_Data & m_test_data;
    Test_Run_Results_t & m_results;
};


UNITTEST_NAMESPACE_END;
DIAGNOSTICS_NAMESPACE_END;

#endif

