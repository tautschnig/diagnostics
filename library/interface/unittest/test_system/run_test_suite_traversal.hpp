/**
 * @file diagnostics/unittest/test_system/run_test_suite_traversal.hpp
 * @brief [LEVEL: pre-alpha] @ref Run_Test_Suite_Traversal class
 *
 * $Id: run_test_suite_traversal.hpp,v 1.6 2003/05/10 18:28:37 christian Exp $
 * 
 * @author Christian Schallhart
 *
 * @todo test and document
 */
#ifndef DIAGNOSTICS__UNITTEST__TEST_SYSTEM__RUN_TEST_SUITE_TRAVERSAL_HPP__INCLUDE_GUARD
#define DIAGNOSTICS__UNITTEST__TEST_SYSTEM__RUN_TEST_SUITE_TRAVERSAL_HPP__INCLUDE_GUARD

#include <diagnostics/unittest/test_system/test_suite_traversal.hpp>


DIAGNOSTICS_NAMESPACE_BEGIN;
UNITTEST_NAMESPACE_BEGIN;

// used in the interface by reference
class Test_Data;

// diagnostics/unittest/test_system/test_run_result.hpp
// used in the interface by reference
class Test_Run_Result;

// used in the interface by reference
// diagnostics/unittest/test_system/test_logger.hpp
class Test_Logger;


/**
 * long distance friend of @ref Current_Test_Logger (DfT)
 */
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

protected:
    virtual void enter_hook(Test_Suite const & test_suite,
			    ::std::string const & mask,
			    Level_t const level);
    virtual void exit_hook(Test_Suite const & test_suite,
			   ::std::string const & mask,
			    Level_t const level,
			   bool const exception_going_through);
    virtual void visit_hook(Test_Case const & test_case,
			    Path_t const & path,
			    Level_t const level);
private:
    Level_t const m_build_level;
    Test_Data & m_test_data;
    Test_Run_Results_t & m_results;
    Test_Logger * m_logger;
};


UNITTEST_NAMESPACE_END;
DIAGNOSTICS_NAMESPACE_END;

#endif

