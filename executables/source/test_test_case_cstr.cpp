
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

void normal_composition(Test_Data & test_data) 
{
    TEST_INTERNAL_BUILD_TEST_SYSTEM("test_suite");
    NORMAL_TEST_CASE(Test_Function_Object(0),level_prod);
    NORMAL_TEST_CASE(Test_Function_Object(1),level_debug);
    NORMAL_TEST_CASE(Test_Function_Object(2),level_audit);
    ABNORMAL_TEST_CASE(Test_Function_Object(3),level_prod);
    ABNORMAL_TEST_CASE(Test_Function_Object(4),level_debug);
    ABNORMAL_TEST_CASE(Test_Function_Object(5),level_audit);
    NONFCT_TEST_CASE(Test_Function_Object(6),10);

    typedef List_Test_Suite_Traversal::Test_List_Results_t Results_t;
    Results_t results;
    List_Test_Suite_Traversal trav(results);
    trav.traverse(*test_suite,"/*",level_test);
    Results_t::const_iterator cur(results.begin());
    Results_t::const_iterator const end(results.end());

    ::std::ostringstream stream;
    for(;cur!=end;++cur) stream << *cur;

    TEST_ASSERT(Test_Exception,test_data.compare("normal_composition",stream.str()));
}



TESTING_NAMESPACE_END;


TEST_SUITE_BEGIN("Test_Case_Cstr");
using namespace testing;
NORMAL_TEST_CASE(&normal_composition,level_prod);
TEST_SUITE_END;
