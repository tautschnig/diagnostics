
#include <diagnostics/unittest/test_controller.hpp>

#include <diagnostics/frame/logging_config.hpp>
#include <diagnostics/macros/test_front_end.hpp>
#include <diagnostics/logger/stream_logger.hpp>

#include "library/source/unittest/test_logger.hpp"
#include "library/source/unittest/name_separators.hpp"


#include <fstream>

DIAGNOSTICS_NAMESPACE_BEGIN;
UNITTEST_NAMESPACE_BEGIN;

class Test_Controller_State
{
public:
    inline Test_Controller_State() 
    {
    }
    inline ~Test_Controller_State()	
    {
    }

};

Test_Controller::Test_Controller() :
    m_state(new Test_Controller_State)
{
}

Test_Controller::~Test_Controller()
{
    delete m_state;
}

    
void Test_Controller::run(int const argc,
			  char const * const * argv,
			  Test_Suite const & test_suite,
			  ::std::string const & default_result_log_file_name,
			  ::std::string const & default_test_data_file_name)
{
    ::std::ofstream result_log_stream("result_log");

    Stream_Logger stream_logger(result_log_stream);
    Test_Logger test_logger(&stream_logger);

    Logging_Config::register_Logger(&test_logger);

    ::std::vector< ::std::string> path;
    run(&test_suite,path, static_cast<Level_t>(DEBUG__LEVEL__) );

    result_log_stream << "COUNT " << test_logger.test_case_count() << ::std::endl 
		      << "FAILURE "  << test_logger.failed_test_case_count() << ::std::endl;
    
    Logging_Config::unregister_Logger(&test_logger);
}

void Test_Controller::run(Test_Suite const * const test_suite,::std::vector< ::std::string> & path, Level_t const level) 
    throw()
{
    path.push_back(test_suite->name());
    {
	Test_Suite::Test_Suites_t::const_iterator current(test_suite->test_suites().begin());
	Test_Suite::Test_Suites_t::const_iterator const end(test_suite->test_suites().end());
	for(;current!=end;++current) run(*current,path,level);
    }

    {
	Test_Suite::Test_Cases_t::const_iterator current(test_suite->test_cases().begin());
	Test_Suite::Test_Cases_t::const_iterator const end(test_suite->test_cases().end());
	for(;current!=end;++current) run(*current,path,level);
    }
    path.erase(path.end()-1);
}

void Test_Controller::run(Test_Case const * const test_case, ::std::vector< ::std::string> const & path, Level_t const level) 
    throw()
{
    if(test_case->test_level()!=level && level!=level_test) return;


    ::std::string test_case_path(DIAGNOSTICS_UNITTEST_TEST_CASE_NAME_SEPARATOR);
    ::std::vector< ::std::string>::const_iterator current(path.begin());
    ::std::vector< ::std::string>::const_iterator const end(path.end());
    for(;current!=end;++current) test_case_path+= (*current) + DIAGNOSTICS_UNITTEST_TEST_CASE_NAME_SEPARATOR;
    test_case_path+=test_case->name();

    Test_Data *t;

    TESTCASE_ENTER(test_case_path,"");
    TEST_EXCEPTIONLESS_BLOCK_ENTER;
    test_case->run(*t);
    TEST_EXCEPTIONLESS_BLOCK_EXIT;
    TESTCASE_EXIT;
    
}

UNITTEST_NAMESPACE_END;
DIAGNOSTICS_NAMESPACE_END;


