
#include <diagnostics/configuration.hpp>
#include <diagnostics/unittest.hpp>

#include <diagnostics/unittest/test_case.hpp>

#include "library/source/unittest/name_separators.hpp"

#include "executables/source/test_test_case.hpp"
#include "executables/source/to_string.hpp"

using namespace diagnostics;
using namespace unittest;
using namespace std;




DIAGNOSTICS_NAMESPACE_BEGIN;
void Logging_Config::set_initial_logger(::std::vector<Logger *> & loggers)
{
}
DIAGNOSTICS_NAMESPACE_END;


TESTING_NAMESPACE_BEGIN;

class Interface_Test_Case :
    public Std_Test_Case
{
    typedef Std_Test_Case Super;
public:
    Interface_Test_Case() 
	: Super("Interface",
		0,
		true,
		true,
		true,
		true)
    {
    }

    virtual void run(Test_Data & test_data) const
    {
	using namespace internal;
	
	////////////////////////////////////////////////////////////////////////////////
	
	// Test normal usage

	// Testing normal usage -- with timeout 0
	TEST_EXCEPTIONLESS_BLOCK_ENTER;
	Test_Test_Case t("name",0,false,false,false,false);
	TEST_ASSERT(Test_Exception,t.name()=="name");
	TEST_ASSERT(Test_Exception,t.timeout()==0);
	TEST_ASSERT(Test_Exception,t.is_rerunable()==false);
	TEST_ASSERT(Test_Exception,t.is_testable_at(level_prod)==false);
	TEST_ASSERT(Test_Exception,t.is_testable_at(level_debug)==false);
	TEST_ASSERT(Test_Exception,t.is_testable_at(level_audit)==false);
	TEST_EXCEPTIONLESS_BLOCK_EXIT;

	// Testing normal usage -- with timeout > 0
	TEST_EXCEPTIONLESS_BLOCK_ENTER;
	Test_Test_Case t("name1",2,true,true,false,false);
	TEST_ASSERT(Test_Exception,t.name()=="name1");
	TEST_ASSERT(Test_Exception,t.timeout()==2);
	TEST_ASSERT(Test_Exception,t.is_rerunable()==true);
	TEST_ASSERT(Test_Exception,t.is_testable_at(level_prod)==true);
	TEST_ASSERT(Test_Exception,t.is_testable_at(level_debug)==false);
	TEST_ASSERT(Test_Exception,t.is_testable_at(level_audit)==false);
	TEST_EXCEPTIONLESS_BLOCK_EXIT;

	// Testing normal usage -- all is_testable_at combinations
	TEST_EXCEPTIONLESS_BLOCK_ENTER;
	int i;
	for(i=0;i<8;++i) {
	    Test_Test_Case t("name1",2,true,i&(1<<level_prod),i&(1<<level_debug),i&(1<<level_audit));
	    TEST_ASSERT(Test_Exception,t.is_testable_at(level_prod)==static_cast<bool>(i&(1<<level_prod)));
	    TEST_ASSERT(Test_Exception,t.is_testable_at(level_debug)==static_cast<bool>(i&(1<<level_debug)));
	    TEST_ASSERT(Test_Exception,t.is_testable_at(level_audit)==static_cast<bool>(i&(1<<level_audit)));
	}
	TEST_EXCEPTIONLESS_BLOCK_EXIT;

	////////////////////////////////////////////////////////////////////////////////

	// Testing abnormal usage -- invalid name containing DIAGNOSTICS_UNITTEST_TEST_CASE_NAME_SEPARATOR
	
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

	
	////////////////////////////////////////////////////////////////////////////////

	// Testing abnormal usage -- invalid name containing DIAGNOSTICS_UNITTEST_TEST_DATA_NAME_SEPARATOR
	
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

	////////////////////////////////////////////////////////////////////////////////

	// Test abnormal usage -- timeout < 0
	TEST_THROWING_BLOCK_ENTER;
	Test_Test_Case t("name1",-1,true,true,true,true);
	TEST_THROWING_BLOCK_EXIT(Test_System_Exception);

    }
    
};

TESTING_NAMESPACE_END;

int main()
{
    Logging_Config::init();

    Test_Suite* test_suite=new Test_Suite("Std_Test_Case");
    test_suite->add(new ::testing::Interface_Test_Case);

    Local_Test_System test_system(0,NULL,"test_data","result_log");
    test_system.add(test_suite);
    test_system.run();

    return 0;
}
