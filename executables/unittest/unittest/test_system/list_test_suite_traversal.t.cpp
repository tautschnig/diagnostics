/**
 * @file executables/unittest/unittest/test_system/list_test_suite_traversal.t.cpp
 * @brief [LEVEL: alpha] testing @ref List_Test_Suite_Traversal
 *
 * $Id: list_test_suite_traversal.t.cpp,v 1.1 2003/04/23 20:58:16 christian Exp $
 *
 * @author Christian Schallhart
 *
 * @todo add cases
 */
#include <diagnostics/unittest.hpp>

#include <diagnostics/unittest/test_system/list_test_suite_traversal.hpp>

#include "executables/util/dump_test_suite.hpp"
#include "executables/util/test_test_suite_traversal.hpp"
#include "executables/util/test_suites.hpp"


#include <sstream>
TESTING_NAMESPACE_BEGIN;
using namespace diagnostics;
using namespace unittest;

void dump_simple_test_suite(Test_Data & test_data)
{
    
    Test_Suite *s1(simple_test_suite());

    test_data.compare("A",dump_test_suite(s1,"/*",LEVEL_TEST));

    delete s1;
}


TESTING_NAMESPACE_END;


TEST_SUITE_BEGIN("List_Test_Suite_Traversal");
using namespace testing;
NORMAL_TEST_CASE(&dump_simple_test_suite,LEVEL_PROD);
//ABNORMAL_TEST_CASE(Incorrect_Trace_Processing<Trace_With_Two_Test_Case_Enter_Msgs>(),LEVEL_PROD);
TEST_SUITE_END;

