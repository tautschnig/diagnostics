
#include <diagnostics/unittest/local_test_system.hpp>
#include <diagnostics/unittest/test_suite.hpp>

#include <diagnostics/macros/test_front_end.hpp>
#include <diagnostics/configuration.hpp>

#include "library/source/unittest/forwarding_test_logger.hpp"
#include "library/source/unittest/simple_test_logger.hpp"
#include "library/source/unittest/name_separators.hpp"
#include "library/source/unittest/file_test_data_source.hpp"
#include "library/source/unittest/read_only_test_data_adaptor.hpp"
#include "library/source/unittest/stdio_interactive_test_data_adaptor.hpp"
#include "library/source/unittest/filter_test_data.hpp"

#include <fstream>

DIAGNOSTICS_NAMESPACE_BEGIN;
UNITTEST_NAMESPACE_BEGIN;

class Local_Test_System_Implementation
{
public:
    Local_Test_System_Implementation(int const argc,
				     char const * const * argv,
				     ::std::string const & default_test_data_file_name,
				     ::std::string const & default_result_log_file_name)
	throw(Test_System_Exception);
    
    ~Local_Test_System_Implementation();

    void add(Test_Suite * const test_suite)
	throw(Test_System_Exception);
    void run()
	throw(Test_System_Exception);
    

private:
    void run(Test_Case const * const test_case,
	     ::std::vector< ::std::string> const & path, 
	     Level_t const level)
	throw();
    
    void run(Test_Suite const * const test_suite,
	     ::std::vector< ::std::string> & path, 
	     Level_t const level) 
	throw();


    Test_Suite m_suite;
    ::std::string m_test_data_file_name;
    ::std::string m_result_log_file_name;
    File_Test_Data_Source m_test_data_source;
    Test_Data_Adaptor * m_test_data_adaptor;
    ::std::ofstream m_result_log_stream;
    Test_Logger * m_result_logger;
};

Local_Test_System_Implementation::
Local_Test_System_Implementation(int const argc,
				 char const * const * argv,
				 ::std::string const & default_test_data_file_name,
				 ::std::string const & default_result_log_file_name) 
    throw(Test_System_Exception)
    : m_suite(""),
      m_test_data_file_name(default_test_data_file_name),
      m_result_log_file_name(default_result_log_file_name)    
{

    // opening the result log
    m_result_log_stream.open(m_result_log_file_name.c_str());
    if(!m_result_log_stream.good()) throw Test_System_Exception("Could not open " + m_result_log_file_name);
    
    // loading test_data
    try {
	m_test_data_source.load(m_test_data_file_name);
    }
    catch(Test_System_Exception & e){
	::std::ifstream s(m_test_data_file_name.c_str());
	if(s.good()) throw;
	m_test_data_source.init(m_test_data_file_name);
    }
    

    // preparing the logger
    //m_result_logger=new Forwarding_Test_Logger(new Stream_Logger(m_result_log_stream),true);
    m_result_logger=new Simple_Test_Logger(m_result_log_stream);

    //m_test_data_adaptor=new Read_Only_Test_Data_Adaptor;
    m_test_data_adaptor=new Stdio_Interactive_Test_Data_Adaptor;
    m_test_data_adaptor->attatch(&m_test_data_source);
}

Local_Test_System_Implementation::~Local_Test_System_Implementation()
{
    m_test_data_source.save(m_test_data_file_name);
    delete m_test_data_adaptor;
}

void Local_Test_System_Implementation::add(Test_Suite * const test_suite)
    throw(Test_System_Exception)
{
    m_suite.add(test_suite);
}




void Local_Test_System_Implementation::run(Test_Suite const * const test_suite,
					   ::std::vector< ::std::string> & path, 
					   Level_t const level) 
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


void Local_Test_System_Implementation::run(Test_Case const * const test_case,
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
    ::std::string const test_data_filter(test_case_path+DIAGNOSTICS_UNITTEST_TEST_DATA_NAME_SEPARATOR);

    Filter_Test_Data test_data;
    test_data.attatch(test_data_filter,m_test_data_adaptor);

    TESTCASE_ENTER(test_case_path,"");
    TEST_EXCEPTIONLESS_BLOCK_ENTER;
    test_case->run(test_data);
    TEST_EXCEPTIONLESS_BLOCK_EXIT;
    TESTCASE_EXIT;
    
}

    
void Local_Test_System_Implementation::run()
    throw(Test_System_Exception)
{
    ::std::vector< ::std::string> path;
    
    // registering the logger
    Logging_Config::register_Logger(m_result_logger);

    // run
    Test_Suite::Test_Suites_t::const_iterator current(m_suite.test_suites().begin());
    Test_Suite::Test_Suites_t::const_iterator const end(m_suite.test_suites().end());
    for(;current!=end;++current) run(*current,path, static_cast<Level_t>(DEBUG__LEVEL__));

    // unregister the logger -- testing is done
    Logging_Config::unregister_Logger(m_result_logger);
    
    
    // process the results
    m_result_log_stream << "------------------------------------------------------------------------------" << ::std::endl
			<< "NUMBER OF TESTCASES: " << m_result_logger->test_case_count() << ::std::endl 
			<< "NUMBER OF FAILURES:  " << m_result_logger->failed_test_case_count() << ::std::endl;
}


////////////////////////////////////////////////////////////////////////////////

Local_Test_System::Local_Test_System(int const argc,
				     char const * const * argv,
				     ::std::string const & default_test_data_file_name,
				     ::std::string const & default_result_log_file_name) 
    throw(Test_System_Exception)
    : m_impl(new Local_Test_System_Implementation(argc,
						  argv,
						  default_test_data_file_name,
						  default_result_log_file_name))
{
}

    
Local_Test_System::~Local_Test_System() 
{
    delete m_impl;
}

    
void Local_Test_System::add(Test_Suite * const test_suite) 
    throw(Test_System_Exception)
{
    m_impl->add(test_suite);
}

void Local_Test_System::run() 
    throw(Test_System_Exception)
{
    m_impl->run();
}


UNITTEST_NAMESPACE_END;
DIAGNOSTICS_NAMESPACE_END;


