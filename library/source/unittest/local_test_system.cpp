
#include <diagnostics/unittest/local_test_system.hpp>
#include <diagnostics/unittest/test_suite.hpp>

#include <diagnostics/configuration.hpp>

#include "library/source/unittest/test_logging/forwarding_test_logger.hpp"
#include "library/source/unittest/test_logging/simple_test_logger.hpp"
#include "library/source/unittest/name_separators.hpp"
#include "library/source/unittest/test_data_handling/file_test_data_source.hpp"
#include "library/source/unittest/test_data_handling/read_only_test_data_adaptor.hpp"
#include "library/source/unittest/test_data_handling/stdio_interactive_test_data_adaptor.hpp"
#include "library/source/unittest/test_system_core/run_test_suite_traversal.hpp"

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
    void add(Test_Case * const test_case)
	throw(Test_System_Exception);
    void run()
	throw(Test_System_Exception);
    

private:
    void run_all(::std::string const & mask,
		 Level_t const level)
	throw(Test_System_Exception);
    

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

void Local_Test_System_Implementation::add(Test_Case * const test_case)
    throw(Test_System_Exception)
{
    m_suite.add(test_case);
}



void Local_Test_System_Implementation::run_all(::std::string const & mask,Level_t const level)
    throw(Test_System_Exception)
{
    m_result_log_stream << "------------------------------------------------------------------------------" << ::std::endl
			<< "Starting run with mask " << mask << ::std::endl
			<< "              at level " << level_to_string(level) << ::std::endl
			<< "------------------------------------------------------------------------------" << ::std::endl;

    ::std::vector< ::std::string> path;
    
    // registering the logger
    Logging_Config::register_Logger(m_result_logger);

    //run_all(&m_suite,path, static_cast<Level_t>(DEBUG__LEVEL__),mask);

    Run_Test_Suite_Traversal traversal(m_test_data_adaptor);
    traversal.traverse(&m_suite,mask,level);

    // unregister the logger -- testing is done
    Logging_Config::unregister_Logger(m_result_logger);
    
    
    // process the results
    m_result_log_stream << "------------------------------------------------------------------------------" << ::std::endl
			<< "number of testcases:     " << m_result_logger->test_case_count() << ::std::endl 
			<< "         (successful):   " << (m_result_logger->test_case_count()
							   -m_result_logger->failed_test_case_count()
							   -m_result_logger->invalid_test_case_count()) << ::std::endl
			<< "         (failed):       " << m_result_logger->failed_test_case_count() << ::std::endl
			<< "         (invalidated):  " << m_result_logger->invalid_test_case_count() << ::std::endl
			<< "------------------------------------------------------------------------------" << ::std::endl;
}


void Local_Test_System_Implementation::run()
    throw(Test_System_Exception)
{
    ::std::string mask;
    int level;
    cin >> mask;
    cin >> level;
    
    run_all(mask,static_cast<Level_t>(level));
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

void Local_Test_System::add(Test_Case * const test_case) 
    throw(Test_System_Exception)
{
    m_impl->add(test_case);
}


void Local_Test_System::run() 
    throw(Test_System_Exception)
{
    m_impl->run();
}


UNITTEST_NAMESPACE_END;
DIAGNOSTICS_NAMESPACE_END;


