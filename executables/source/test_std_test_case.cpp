
#include <diagnostics/unittest.hpp>

#include "library/source/unittest/name_separators.hpp"


#include "executables/source/test_test_case.hpp"
#include "executables/source/to_string.hpp"

TESTING_NAMESPACE_BEGIN;
using namespace diagnostics;
using namespace unittest;

void timeout_eq_0(Test_Data & test_data) 
{
    Test_Test_Case t("name",0,false,false,false,false);
    TEST_ASSERT(Test_Exception,t.name()=="name");
    TEST_ASSERT(Test_Exception,t.timeout()==0);
    TEST_ASSERT(Test_Exception,t.is_rerunable()==false);
    TEST_ASSERT(Test_Exception,t.is_testable_at(level_prod)==false);
    TEST_ASSERT(Test_Exception,t.is_testable_at(level_debug)==false);
    TEST_ASSERT(Test_Exception,t.is_testable_at(level_audit)==false);
}

void timeout_gt_0(Test_Data & test_data) 
{
    Test_Test_Case t("name1",2,true,true,false,false);
    TEST_ASSERT(Test_Exception,t.name()=="name1");
    TEST_ASSERT(Test_Exception,t.timeout()==2);
    TEST_ASSERT(Test_Exception,t.is_rerunable()==true);
    TEST_ASSERT(Test_Exception,t.is_testable_at(level_prod)==true);
    TEST_ASSERT(Test_Exception,t.is_testable_at(level_debug)==false);
    TEST_ASSERT(Test_Exception,t.is_testable_at(level_audit)==false);
}

void all_is_testable_at_combinations(Test_Data & test_data) 
{
    int i;
    for(i=0;i<8;++i) {
	Test_Test_Case t("name1",2,true,i&(1<<level_prod),i&(1<<level_debug),i&(1<<level_audit));
	TEST_ASSERT(Test_Exception,t.is_testable_at(level_prod)==static_cast<bool>(i&(1<<level_prod)));
	TEST_ASSERT(Test_Exception,t.is_testable_at(level_debug)==static_cast<bool>(i&(1<<level_debug)));
	TEST_ASSERT(Test_Exception,t.is_testable_at(level_audit)==static_cast<bool>(i&(1<<level_audit)));
    }
}

void case_seperator(Test_Data & test_data) 	
{
    // at the end
    TEST_THROWING_BLOCK_ENTER;
    Test_Test_Case t("name1" DIAGNOSTICS_UNITTEST_TEST_CASE_NAME_SEPARATOR,2,true,true,true,true);
    TEST_THROWING_BLOCK_EXIT(Test_System_Exception);
    
    // at the beginning
    TEST_THROWING_BLOCK_ENTER;
    Test_Test_Case t(DIAGNOSTICS_UNITTEST_TEST_CASE_NAME_SEPARATOR "name1",2,true,true,true,true);
    TEST_THROWING_BLOCK_EXIT(Test_System_Exception);
    
    // in the middle
    TEST_THROWING_BLOCK_ENTER;
    Test_Test_Case t("name" DIAGNOSTICS_UNITTEST_TEST_CASE_NAME_SEPARATOR "name1",2,true,true,true,true);
    TEST_THROWING_BLOCK_EXIT(Test_System_Exception);
    
    // solely the separator
    TEST_THROWING_BLOCK_ENTER;
    Test_Test_Case t(DIAGNOSTICS_UNITTEST_TEST_CASE_NAME_SEPARATOR "name1",2,true,true,true,true);
    TEST_THROWING_BLOCK_EXIT(Test_System_Exception);
}


void data_seperator(Test_Data & test_data) 	
{
    // at the end
    TEST_THROWING_BLOCK_ENTER;
    Test_Test_Case t("name1" DIAGNOSTICS_UNITTEST_TEST_DATA_NAME_SEPARATOR,2,true,true,true,true);
    TEST_THROWING_BLOCK_EXIT(Test_System_Exception);
    
    // at the beginning
    TEST_THROWING_BLOCK_ENTER;
    Test_Test_Case t(DIAGNOSTICS_UNITTEST_TEST_DATA_NAME_SEPARATOR "name1",2,true,true,true,true);
    TEST_THROWING_BLOCK_EXIT(Test_System_Exception);
    
    // in the middle
    TEST_THROWING_BLOCK_ENTER;
    Test_Test_Case t("name" DIAGNOSTICS_UNITTEST_TEST_DATA_NAME_SEPARATOR "name1",2,true,true,true,true);
    TEST_THROWING_BLOCK_EXIT(Test_System_Exception);
    
    // solely the separator
    TEST_THROWING_BLOCK_ENTER;
    Test_Test_Case t(DIAGNOSTICS_UNITTEST_TEST_DATA_NAME_SEPARATOR "name1",2,true,true,true,true);
    TEST_THROWING_BLOCK_EXIT(Test_System_Exception);
}

void timeout_lt_0(Test_Data & test_data) 	
{
    TEST_THROWING_BLOCK_ENTER;
    Test_Test_Case t("name1",-1,true,true,true,true);
    TEST_THROWING_BLOCK_EXIT(Test_System_Exception);
}

void empty_name(Test_Data & test_data) 	
{
    TEST_THROWING_BLOCK_ENTER;
    Test_Test_Case t("",0,true,true,true,true);
    TEST_THROWING_BLOCK_EXIT(Test_System_Exception);
}


TESTING_NAMESPACE_END;


TEST_SUITE_BEGIN("Std_Test_Case");
using namespace testing;
NORMAL_TEST_CASE(&timeout_eq_0,level_prod);
NORMAL_TEST_CASE(&timeout_gt_0,level_prod);
NORMAL_TEST_CASE(&all_is_testable_at_combinations,level_prod);
ABNORMAL_TEST_CASE(&case_seperator,level_prod);
ABNORMAL_TEST_CASE(&empty_name,level_prod);
ABNORMAL_TEST_CASE(&data_seperator,level_prod);
ABNORMAL_TEST_CASE(&timeout_lt_0,level_prod);
TEST_SUITE_END;
