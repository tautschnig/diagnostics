/**
 * @file executables/unittest/unittest/test_case_cstr.t.cpp
 * @brief [LEVEL: alpha] testing test_case_cstr.hpp
 *
 * $Id: test_case_cstr.t.cpp,v 1.2 2003/04/23 20:58:14 christian Exp $
 *
 * @author Christian Schallhart
 */

#include <diagnostics/unittest.hpp>

#include "executables/util/dump_test_suite.hpp"

TESTING_NAMESPACE_BEGIN;
using namespace diagnostics;
using namespace unittest;


class Test_Function_Object
{
public:
    Test_Function_Object(int const i) 
    {
    }
    
    void operator()(Test_Data & test_data) const
    {
	// just to check for the call
	throw Test_Exception("xxx");
    }
};

void test_function(Test_Data & test_data) 
{
    // just to check for the call
    throw Test_Exception("xxx");
}

    
/**
 * @brief [PRO] fct/normal: normal composition 
 */
void normal_composition(Test_Data & test_data) 
{
    // a test_suite with all variations which are offered by the macros of test_case_cstr.hpp
    TEST_INTERNAL_BUILD_TEST_SYSTEM("test_suite");
    NORMAL_TEST_CASE(Test_Function_Object(0),LEVEL_PROD);
    NORMAL_TEST_CASE(Test_Function_Object(1),LEVEL_DEBUG);
    NORMAL_TEST_CASE(Test_Function_Object(2),LEVEL_AUDIT);
    ABNORMAL_TEST_CASE(Test_Function_Object(3),LEVEL_PROD);
    ABNORMAL_TEST_CASE(Test_Function_Object(4),LEVEL_DEBUG);
    ABNORMAL_TEST_CASE(Test_Function_Object(5),LEVEL_AUDIT);
    NONFCT_TEST_CASE(Test_Function_Object(6),10);

    // all debug levels with all matching mask
    TEST_ASSERT(Test_Exception,test_data.compare("list_all",dump_test_suite(test_suite,"/*",LEVEL_TEST)));
    TEST_ASSERT(Test_Exception,test_data.compare("list_audit",dump_test_suite(test_suite,"/*",LEVEL_AUDIT)));
    TEST_ASSERT(Test_Exception,test_data.compare("list_debug",dump_test_suite(test_suite,"/*",LEVEL_DEBUG)));
    TEST_ASSERT(Test_Exception,test_data.compare("list_prod",dump_test_suite(test_suite,"/*",LEVEL_PROD)));

    // LEVEL_TEST with all subbranches
    TEST_ASSERT(Test_Exception,test_data.compare("list_fct",dump_test_suite(test_suite,"/*/fct/*",LEVEL_TEST)));
    TEST_ASSERT(Test_Exception,test_data.compare("list_fct_normal",dump_test_suite(test_suite,"/*/fct/normal/*",LEVEL_TEST)));
    TEST_ASSERT(Test_Exception,test_data.compare("list_fct_abnormal",dump_test_suite(test_suite,"/*/fct/abnormal/*",LEVEL_TEST)));
    TEST_ASSERT(Test_Exception,test_data.compare("list_nonfct",dump_test_suite(test_suite,"/*/nonfct/*",LEVEL_TEST)));

    // an intersection
    TEST_ASSERT(Test_Exception,test_data.compare("list_fct_abnormal_deb",dump_test_suite(test_suite,"/*/fct/abnormal/*",LEVEL_DEBUG)));

    // an empty intersection
    TEST_ASSERT(Test_Exception,test_data.compare("list_nonfct_deb",dump_test_suite(test_suite,"/*/nonfct/*",LEVEL_DEBUG)));

    // adding same test twice -- but in different suites is not very sensible, but allowed.
    ABNORMAL_TEST_CASE(Test_Function_Object(0),LEVEL_PROD);
    NONFCT_TEST_CASE(Test_Function_Object(3),0);
    NORMAL_TEST_CASE(Test_Function_Object(6),LEVEL_DEBUG);

    // listing all again
    TEST_ASSERT(Test_Exception,test_data.compare("list_all_expanded",dump_test_suite(test_suite,"/*",LEVEL_TEST)));
}

/**
 * @brief [PRO] fct/abnormal: erronous composition (double names, negative timeout)
 */
void erronous_composition_attempts(Test_Data & test_data) 
{
    // a test_suite with all variations which are offered by the macros of test_case_cstr.hpp
    // same as in normal_composition.
    TEST_INTERNAL_BUILD_TEST_SYSTEM("test_suite");
    NORMAL_TEST_CASE(Test_Function_Object(0),LEVEL_PROD);
    NORMAL_TEST_CASE(Test_Function_Object(1),LEVEL_DEBUG);
    NORMAL_TEST_CASE(Test_Function_Object(2),LEVEL_AUDIT);
    ABNORMAL_TEST_CASE(Test_Function_Object(3),LEVEL_PROD);
    ABNORMAL_TEST_CASE(Test_Function_Object(4),LEVEL_DEBUG);
    ABNORMAL_TEST_CASE(Test_Function_Object(5),LEVEL_AUDIT);
    NONFCT_TEST_CASE(Test_Function_Object(6),10);

    // all debug levels with all matching mask
    TEST_ASSERT(Test_Exception,test_data.compare("list_all",dump_test_suite(test_suite,"/*",LEVEL_TEST)));

    // adding into normal again
    TEST_THROWING_BLOCK_ENTER;
    NORMAL_TEST_CASE(Test_Function_Object(0),LEVEL_PROD);
    TEST_THROWING_BLOCK_EXIT(Test_System_Exception);

    // adding into abnormal again
    TEST_THROWING_BLOCK_ENTER;
    ABNORMAL_TEST_CASE(Test_Function_Object(3),LEVEL_PROD);
    TEST_THROWING_BLOCK_EXIT(Test_System_Exception);

    // adding into nonfct again
    TEST_THROWING_BLOCK_ENTER;
    NONFCT_TEST_CASE(Test_Function_Object(6),10);
    TEST_THROWING_BLOCK_EXIT(Test_System_Exception);

    // adding with negative timeout
    TEST_THROWING_BLOCK_ENTER;
    NONFCT_TEST_CASE(Test_Function_Object(6),-1);
    TEST_THROWING_BLOCK_EXIT(Test_System_Exception);

    // all debug levels with all matching mask -- same string -- id
    TEST_ASSERT(Test_Exception,test_data.compare("list_all",dump_test_suite(test_suite,"/*",LEVEL_TEST)));
}


TESTING_NAMESPACE_END;


TEST_SUITE_BEGIN("Test_Case_Cstr");
using namespace testing;
NORMAL_TEST_CASE(&normal_composition,LEVEL_PROD);
ABNORMAL_TEST_CASE(&erronous_composition_attempts,LEVEL_PROD);
TEST_SUITE_END;
