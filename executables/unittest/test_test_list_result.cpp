
#include <diagnostics/unittest.hpp>

#include <diagnostics/unittest/test_system/test_list_result.hpp>

#include "library/source/util/to_string.hpp"

TESTING_NAMESPACE_BEGIN;
using namespace diagnostics;
using namespace unittest;



void cstr_copy_assign_compare(Test_Data & test_data)
{
    // cstr
    Test_List_Result t("path",2,true,true,true,true);
    TEST_ASSERT(Test_Exception,t.test_case_path()=="path");
    TEST_ASSERT(Test_Exception,t.timeout()==2);
    TEST_ASSERT(Test_Exception,t.is_rerunable()==true);
    TEST_ASSERT(Test_Exception,test_data.compare("t",internal::to_string(t)));

    // cstr
    Test_List_Result t2("path1",0,false,true,true,true);
    TEST_ASSERT(Test_Exception,t2.test_case_path()=="path1");
    TEST_ASSERT(Test_Exception,t2.timeout()==0);
    TEST_ASSERT(Test_Exception,t2.is_rerunable()==false);
    TEST_ASSERT(Test_Exception,test_data.compare("t2",internal::to_string(t2)));

    // default cstr
    Test_List_Result t3;
    TEST_ASSERT(Test_Exception,test_data.compare("t3",internal::to_string(t3)));

    // all different
    TEST_ASSERT(Test_Exception,t!=t2);
    TEST_ASSERT(Test_Exception,t!=t3);
    TEST_ASSERT(Test_Exception,t2!=t3);

    // assign
    t3=t;
    TEST_ASSERT(Test_Exception,t==t3);
    TEST_ASSERT(Test_Exception,t!=t2);
    TEST_ASSERT(Test_Exception,t2!=t3);
    TEST_ASSERT(Test_Exception,test_data.compare("t",internal::to_string(t3)));

    // copy cstr
    Test_List_Result t4(t3);
    TEST_ASSERT(Test_Exception,test_data.compare("t",internal::to_string(t4)));
    TEST_ASSERT(Test_Exception,t4==t3);
}


void all_combinations(Test_Data & test_data)
{
    int i;
    for(i=0;i<8;++i) {
	Test_List_Result t("path",2,true,i&(1<<level_prod),i&(1<<level_debug),i&(1<<level_audit));
	TEST_ASSERT(Test_Exception,t.is_testable_at(level_prod)==static_cast<bool>(i&(1<<level_prod)));
	TEST_ASSERT(Test_Exception,t.is_testable_at(level_debug)==static_cast<bool>(i&(1<<level_debug)));
	TEST_ASSERT(Test_Exception,t.is_testable_at(level_audit)==static_cast<bool>(i&(1<<level_audit)));
    }
}


TESTING_NAMESPACE_END;


TEST_SUITE_BEGIN("Test_List_Result");
using namespace testing;
NORMAL_TEST_CASE(&cstr_copy_assign_compare,level_prod);
NORMAL_TEST_CASE(&all_combinations,level_prod);
TEST_SUITE_END;
