
#include <diagnostics/unittest/test_controller.hpp>
//#include "library/source/testing/moduletest/testdata.hpp"
#include <diagnostics/macros/test_front_end.hpp>

DIAGNOSTICS_NAMESPACE_BEGIN;


Test_Controller::Test_Controller()
{
}

Test_Controller::~Test_Controller()
{
}

    
void Test_Controller::run(int const argc,
			  char const * const * argv,
			  Test_Suite const & test_suite,
			  ::std::string const & default_result_log_file_name,
			  ::std::string const & default_test_data_file_name)
{
    ::std::vector< ::std::string> path;
    run(&test_suite,path);
}

void Test_Controller::run(Test_Suite const * const test_suite,::std::vector< ::std::string> & path) 
    throw()
{
    path.push_back(test_suite->name());
    {
	Test_Suite::Test_Suites_t::const_iterator current(test_suite->test_suites().begin());
	Test_Suite::Test_Suites_t::const_iterator const end(test_suite->test_suites().end());
	for(;current!=end;++current) run(*current,path);
    }

    {
	Test_Suite::Test_Cases_t::const_iterator current(test_suite->test_cases().begin());
	Test_Suite::Test_Cases_t::const_iterator const end(test_suite->test_cases().end());
	for(;current!=end;++current) run(*current,path);
    }
    path.erase(path.end()-1);
}

void Test_Controller::run(Test_Case const * const test_case, ::std::vector< ::std::string> const & path) 
    throw()
{
    ::std::string test_case_path("::");
    ::std::vector< ::std::string>::const_iterator current(path.begin());
    ::std::vector< ::std::string>::const_iterator const end(path.end());
    for(;current!=end;++current) test_case_path+= (*current) + "::";
    test_case_path+=test_case->name();

    Test_Data *t;

    TESTCASE_ENTER(test_case_path,"");
    TEST_EXCEPTIONLESS_BLOCK_ENTER;
    test_case->run(*t);
    TEST_EXCEPTIONLESS_BLOCK_EXIT;
    TESTCASE_EXIT;
    
}


DIAGNOSTICS_NAMESPACE_END;


