/**
 * @file library/interface/unittest/test_system/test_list_result.t.cpp
 * @brief [LEVEL: alpha] testing @ref Test_List_Result
 *
 * $Id: test_list_result.t.cpp,v 1.3 2003/05/07 22:51:27 christian Exp $
 *
 * @author Christian Schallhart
 */
#include <diagnostics/unittest.hpp>

#include <diagnostics/unittest/test_system/test_list_result.hpp>

// used components
#include "library/source/util/to_string.hpp"

#define TEST_COMPONENT_NAME Test_List_Result
#define TEST_COMPONENT_NAMESPACE diagnostics::unittest

DIAGNOSTICS_NAMESPACE_BEGIN;
UNITTEST_NAMESPACE_BEGIN;
TEST_NAMESPACE_BEGIN;
TEST_COMPONENT_TEST_NAMESPACE_BEGIN;

/**
 * @brief [PRO] fct/normal: default cstr
 */
void default_cstr(Test_Data & test_data)
{
    using ::diagnostics::internal::to_string;
    // cstr
    Test_List_Result t;
    TEST_ASSERT(Test_Exception,t.test_case_path()=="");
    TEST_ASSERT(Test_Exception,t.timeout()==0);
    TEST_ASSERT(Test_Exception,t.is_rerunable()==false);
    TEST_ASSERT(Test_Exception,t.is_testable_at(LEVEL_PROD)==false);
    TEST_ASSERT(Test_Exception,t.is_testable_at(LEVEL_AUDIT)==false);
    TEST_ASSERT(Test_Exception,t.is_testable_at(LEVEL_DEBUG)==false);
    TEST_ASSERT(Test_Exception,test_data.compare("t",to_string(t)));
}


/**
 * @brief [PRO] fct/abnormal: is_testable_at with LEVEL_TEST
 */
void is_testable_at(Test_Data & test_data)
{
    using ::diagnostics::internal::to_string;
    // cstr
    Test_List_Result t("/path",2,true,true,true,false);
    TEST_ASSERT(Test_Exception,t.is_testable_at(LEVEL_PROD)==true);
    TEST_ASSERT(Test_Exception,t.is_testable_at(LEVEL_DEBUG)==true);
    TEST_ASSERT(Test_Exception,t.is_testable_at(LEVEL_AUDIT)==false);

    TEST_THROWING_BLOCK_ENTER;
    t.is_testable_at(LEVEL_TEST);
    TEST_THROWING_BLOCK_EXIT(Test_System_Exception);
} 


/**
 * @brief [PRO] fct/abnormal: assembly-cstr
 */
void assembly_cstr(Test_Data & test_data)
{
    TEST_THROWING_BLOCK_ENTER;
    Test_List_Result t("path",2,true,true,true,true);
    TEST_THROWING_BLOCK_EXIT(Test_System_Exception);

    Test_List_Result t("/path",0,true,true,true,true);

    TEST_THROWING_BLOCK_ENTER;
    Test_List_Result t("/path",-1,true,true,true,true);
    TEST_THROWING_BLOCK_EXIT(Test_System_Exception);
}


/**
 * @brief [PRO] fct/normal: all cstrs, assignment, comparision
 */
void cstr_copy_assign_compare(Test_Data & test_data)
{
    using ::diagnostics::internal::to_string;
    // cstr
    Test_List_Result t("/path",2,true,true,true,true);
    TEST_ASSERT(Test_Exception,t.test_case_path()=="/path");
    TEST_ASSERT(Test_Exception,t.timeout()==2);
    TEST_ASSERT(Test_Exception,t.is_rerunable()==true);
    TEST_ASSERT(Test_Exception,test_data.compare("t",to_string(t)));
    // self cmp and assign
    TEST_ASSERT(Test_Exception,t==t);
    t=t;
    TEST_ASSERT(Test_Exception,t.test_case_path()=="/path");
    TEST_ASSERT(Test_Exception,t.timeout()==2);
    TEST_ASSERT(Test_Exception,t.is_rerunable()==true);
    TEST_ASSERT(Test_Exception,test_data.compare("t",to_string(t)));
    

    // cstr
    Test_List_Result t2("/path1",0,false,true,true,true);
    TEST_ASSERT(Test_Exception,t2.test_case_path()=="/path1");
    TEST_ASSERT(Test_Exception,t2.timeout()==0);
    TEST_ASSERT(Test_Exception,t2.is_rerunable()==false);
    TEST_ASSERT(Test_Exception,test_data.compare("t2",to_string(t2)));
    // self cmp and assign
    TEST_ASSERT(Test_Exception,t2==t2);
    t2=t2;
    TEST_ASSERT(Test_Exception,t2.test_case_path()=="/path1");
    TEST_ASSERT(Test_Exception,t2.timeout()==0);
    TEST_ASSERT(Test_Exception,t2.is_rerunable()==false);
    TEST_ASSERT(Test_Exception,test_data.compare("t2",to_string(t2)));    

    // default cstr
    Test_List_Result t3;
    TEST_ASSERT(Test_Exception,test_data.compare("t3",to_string(t3)));
    // self cmp and assign
    TEST_ASSERT(Test_Exception,t3==t3);
    t3=t3;
    TEST_ASSERT(Test_Exception,test_data.compare("t3",to_string(t3)));

    // all different
    TEST_ASSERT(Test_Exception,t!=t2);
    TEST_ASSERT(Test_Exception,t!=t3);
    TEST_ASSERT(Test_Exception,t2!=t3);

    // assign
    t3=t;
    TEST_ASSERT(Test_Exception,t==t3);
    TEST_ASSERT(Test_Exception,t!=t2);
    TEST_ASSERT(Test_Exception,t2!=t3);
    TEST_ASSERT(Test_Exception,test_data.compare("t",to_string(t3)));

    // copy cstr
    Test_List_Result t4(t3);
    TEST_ASSERT(Test_Exception,test_data.compare("t",to_string(t4)));
    TEST_ASSERT(Test_Exception,t4==t3);
}

/**
 * @brief [PRO] fct/normal: assembly cstr with all combination of is_testable_at
 */
void all_combinations(Test_Data & test_data)
{
    int i;
    for(i=0;i<8;++i) {
	Test_List_Result t("/path",2,true,i&(1<<LEVEL_PROD),i&(1<<LEVEL_DEBUG),i&(1<<LEVEL_AUDIT));
	TEST_ASSERT(Test_Exception,t.is_testable_at(LEVEL_PROD)==static_cast<bool>(i&(1<<LEVEL_PROD)));
	TEST_ASSERT(Test_Exception,t.is_testable_at(LEVEL_DEBUG)==static_cast<bool>(i&(1<<LEVEL_DEBUG)));
	TEST_ASSERT(Test_Exception,t.is_testable_at(LEVEL_AUDIT)==static_cast<bool>(i&(1<<LEVEL_AUDIT)));
    }
}

TEST_COMPONENT_TEST_NAMESPACE_END;
TEST_NAMESPACE_END;
UNITTEST_NAMESPACE_END;
DIAGNOSTICS_NAMESPACE_END;


TEST_SUITE_BEGIN;
TEST_NORMAL_CASE(&default_cstr,LEVEL_PROD);
TEST_NORMAL_CASE(&cstr_copy_assign_compare,LEVEL_PROD);
TEST_NORMAL_CASE(&all_combinations,LEVEL_PROD);
TEST_ABNORMAL_CASE(&is_testable_at,LEVEL_PROD);
TEST_ABNORMAL_CASE(&assembly_cstr,LEVEL_PROD);
TEST_SUITE_END;

TEST_SUITE_RUN;
