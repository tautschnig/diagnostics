
#include <diagnostics/unittest/test_controller.hpp>
#include <diagnostics/macros/test_front_end.hpp>

#include "library/source/unittest/name_separators.hpp"


#include <fstream>

DIAGNOSTICS_NAMESPACE_BEGIN;
UNITTEST_NAMESPACE_BEGIN;

class Local_Test_Controller
{
public:
    Local_Test_Controller();
    virtual ~Local_Test_Controller();
    
    
    virtual void run(int const argc,
		     char const * const * argv,
		     Test_Suite const & test_suite,
		     ::std::string const & default_test_data_file_name);
    

protected:
    void run(Test_Suite const * const test_suite, 
	     Test_Data * const test_data,
	     ::std::vector< ::std::string> & path, 
	     Level_t const level) 
	throw();
    void run(Test_Case const * const test_case, 
	     Test_Data * const test_data,
	     ::std::vector< ::std::string> const & path, 
	     Level_t const level) 
	throw();

};


void Local_Test_Controller::run(Test_Suite const * const test_suite,
					 Test_Data * const test_data,
					 ::std::vector< ::std::string> & path, 
					 Level_t const level) 
    throw()
{
    path.push_back(test_suite->name());
    {
	Test_Suite::Test_Suites_t::const_iterator current(test_suite->test_suites().begin());
	Test_Suite::Test_Suites_t::const_iterator const end(test_suite->test_suites().end());
	for(;current!=end;++current) run(*current,test_data,path,level);
    }

    {
	Test_Suite::Test_Cases_t::const_iterator current(test_suite->test_cases().begin());
	Test_Suite::Test_Cases_t::const_iterator const end(test_suite->test_cases().end());
	for(;current!=end;++current) run(*current,test_data,path,level);
    }
    path.erase(path.end()-1);
}

void Local_Test_Controller::run(Test_Case const * const test_case,
					 Test_Data * const test_data,
					 ::std::vector< ::std::string> const & path, 
					 Level_t const level) 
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


////////////////////////////////////////////////////////////////////////////////

Local_Test_Controller::Local_Test_Controller()
{
}


Local_Test_Controller::~Local_Test_Controller()
{
}

    
void Local_Test_Controller::run(int const argc,
				char const * const * argv,
				Test_Suite const & test_suite,
				::std::string const & default_test_data_file_name)
{
    Test_Data *test_data;
    
    ::std::vector< ::std::string> path;
    run(&test_suite, test_data, path, static_cast<Level_t>(DEBUG__LEVEL__) );
}



UNITTEST_NAMESPACE_END;
DIAGNOSTICS_NAMESPACE_END;


