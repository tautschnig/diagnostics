/**
 * @file executables/unittest/test_func_test_case.cpp
 * @brief [LEVEL: alpha] testing @ref Func_Test_Case
 *
 * $Id: test_func_test_case.cpp,v 1.3 2003/04/22 19:57:15 christian Exp $
 *
 * @author Christian Schallhart
 */

#include <diagnostics/unittest.hpp>

TESTING_NAMESPACE_BEGIN;
using namespace diagnostics;
using namespace unittest;

void test_function(Test_Data & test_data) 
{
    // just to check for the call
    throw Test_Exception("xxx");
}

class Test_Function_Object
{
public:
    void operator()(Test_Data & test_data) const
    {
	// just to check for the call
	throw Test_Exception("xxx");
    }
};


/**
 * @brief [PRO] fct/normal: testing Composition from function.
 */
void composition_from_function(Test_Data & test_data) 
{
    Test_Case *t(create_func_test_case(&test_function,
				       "test_function",
				       3,
				       true,
				       true,
				       true,
				       true));
    TEST_THROWING_BLOCK_ENTER;
    t->run(test_data);
    TEST_THROWING_BLOCK_EXIT(Test_Exception);
    delete t;
}

/**
 * @brief [PRO] fct/normal: testing Composition from function.
 */
void composition_from_object(Test_Data & test_data) 
{
    Test_Case *t(create_func_test_case(Test_Function_Object(),
				       "test_function",
				       3,
				       true,
				       true,
				       true,
				       true));
    TEST_THROWING_BLOCK_ENTER;
    t->run(test_data);
    TEST_THROWING_BLOCK_EXIT(Test_Exception);
    delete t;
}


TESTING_NAMESPACE_END;


TEST_SUITE_BEGIN("Func_Test_Case");
using namespace testing;
NORMAL_TEST_CASE(&composition_from_function,LEVEL_PROD);
NORMAL_TEST_CASE(&composition_from_object,LEVEL_PROD);
TEST_SUITE_END;
