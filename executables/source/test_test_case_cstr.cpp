
#include <diagnostics/unittest.hpp>

#include "library/source/unittest/test_system/list_test_suite_traversal.hpp"

#include <sstream>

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

::std::string dump_test_suite(Test_Suite * test_suite,::std::string const & mask, Level_t const level)
{
    typedef List_Test_Suite_Traversal::Test_List_Results_t Results_t;
    Results_t results;
    List_Test_Suite_Traversal trav(results);
    trav.traverse(*test_suite,mask,level);
    Results_t::const_iterator cur(results.begin());
    Results_t::const_iterator const end(results.end());
    ::std::ostringstream stream;
    for(;cur!=end;++cur) stream << *cur << '\n';
    return stream.str();
}

    

void normal_composition(Test_Data & test_data) 
{
    // a test_suite with all variations which are offered by the macros of test_case_cstr.hpp
    TEST_INTERNAL_BUILD_TEST_SYSTEM("test_suite");
    NORMAL_TEST_CASE(Test_Function_Object(0),level_prod);
    NORMAL_TEST_CASE(Test_Function_Object(1),level_debug);
    NORMAL_TEST_CASE(Test_Function_Object(2),level_audit);
    ABNORMAL_TEST_CASE(Test_Function_Object(3),level_prod);
    ABNORMAL_TEST_CASE(Test_Function_Object(4),level_debug);
    ABNORMAL_TEST_CASE(Test_Function_Object(5),level_audit);
    NONFCT_TEST_CASE(Test_Function_Object(6),10);

    // all debug levels with all matching mask
    TEST_ASSERT(Test_Exception,test_data.compare("list_all",dump_test_suite(test_suite,"/*",level_test)));
    TEST_ASSERT(Test_Exception,test_data.compare("list_audit",dump_test_suite(test_suite,"/*",level_audit)));
    TEST_ASSERT(Test_Exception,test_data.compare("list_debug",dump_test_suite(test_suite,"/*",level_debug)));
    TEST_ASSERT(Test_Exception,test_data.compare("list_prod",dump_test_suite(test_suite,"/*",level_prod)));

    // level_test with all subbranches
    TEST_ASSERT(Test_Exception,test_data.compare("list_fct",dump_test_suite(test_suite,"/*/fct/*",level_test)));
    TEST_ASSERT(Test_Exception,test_data.compare("list_fct_normal",dump_test_suite(test_suite,"/*/fct/normal/*",level_test)));
    TEST_ASSERT(Test_Exception,test_data.compare("list_fct_abnormal",dump_test_suite(test_suite,"/*/fct/abnormal/*",level_test)));
    TEST_ASSERT(Test_Exception,test_data.compare("list_nonfct",dump_test_suite(test_suite,"/*/nonfct/*",level_test)));

    // an intersection
    TEST_ASSERT(Test_Exception,test_data.compare("list_fct_abnormal_deb",dump_test_suite(test_suite,"/*/fct/abnormal/*",level_debug)));

    // an empty intersection
    TEST_ASSERT(Test_Exception,test_data.compare("list_nonfct_deb",dump_test_suite(test_suite,"/*/nonfct/*",level_debug)));
}



TESTING_NAMESPACE_END;


TEST_SUITE_BEGIN("Test_Case_Cstr");
using namespace testing;
NORMAL_TEST_CASE(&normal_composition,level_prod);
TEST_SUITE_END;
