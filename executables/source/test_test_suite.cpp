
#include <diagnostics/configuration.hpp>
#include <diagnostics/unittest.hpp>

#include <diagnostics/unittest/test_suite.hpp>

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
    public Test_Case
{
    typedef Test_Case Super;
public:
    Interface_Test_Case() 
	: Super("Interface_Test_Case",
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

    }
    
};

TESTING_NAMESPACE_END;

int main()
{
    Logging_Config::init();

    Test_Suite* test_suite=new Test_Suite("Test_Suite");
    test_suite->add(new ::testing::Interface_Test_Case);

    Local_Test_System test_system(0,NULL,"test_data","result_log");
    test_system.add(test_suite);
    test_system.run();

    return 0;
}
