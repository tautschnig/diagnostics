#include "library/source/unittest/test_system_core/test_system_core.hpp"

#include <diagnostics/configuration.hpp>

#include "library/source/unittest/test_system_core/run_test_suite_traversal.hpp"
#include "library/source/unittest/test_system_core/list_test_suite_traversal.hpp"

#include <vector>

DIAGNOSTICS_NAMESPACE_BEGIN;
UNITTEST_NAMESPACE_BEGIN;

Test_System_Core::Test_System_Core(::std::ostream & protocol_stream,
				   Test_Suite  * const test_suite,
				   Test_Data   * const test_data,
				   Test_Logger * const test_logger) 
    throw(Test_System_Exception)
    : m_protocol_stream(protocol_stream), 
      m_test_suite(test_suite),
      m_test_data(test_data),
      m_test_logger(test_logger)
{
}

    
Test_System_Core::~Test_System_Core()
{
}

    
void Test_System_Core::run(::std::string const & mask,
			   Level_t const level)
    throw(Test_System_Exception)
{
    m_protocol_stream << "------------------------------------------------------------------------------" << ::std::endl
		      << "RUN with mask " << mask 
		      << " at level " << level_to_string(level) << ::std::endl
		      << "------------------------------------------------------------------------------" << ::std::endl;

    ::std::vector< ::std::string> path;
    
    // registering the logger
    Logging_Config::register_Logger(m_test_logger);

    Run_Test_Suite_Traversal traversal(m_test_data);
    traversal.traverse(m_test_suite,mask,level);

    // unregister the logger -- testing is done
    Logging_Config::unregister_Logger(m_test_logger);
    
    
    // process the results
    m_protocol_stream << "------------------------------------------------------------------------------" << ::std::endl
		      << "number of testcases:     " << m_test_logger->test_case_count() << ::std::endl 
		      << "         (successful):   " << (m_test_logger->test_case_count()
							 -m_test_logger->failed_test_case_count()
							 -m_test_logger->invalid_test_case_count()) << ::std::endl
		      << "         (failed):       " << m_test_logger->failed_test_case_count() << ::std::endl
		      << "         (invalidated):  " << m_test_logger->invalid_test_case_count() << ::std::endl
		      << "------------------------------------------------------------------------------" << ::std::endl;

}

void Test_System_Core::list(::std::string const & mask,
			    Level_t const level)
    throw(Test_System_Exception)
{
    m_protocol_stream << "------------------------------------------------------------------------------" << ::std::endl
		      << "LIST with mask " << mask 
		      << " at level " << level_to_string(level) << ::std::endl
		      << "------------------------------------------------------------------------------" << ::std::endl;


    List_Test_Suite_Traversal traversal(m_protocol_stream);
    traversal.traverse(m_test_suite,mask,level);
    
    m_protocol_stream << "------------------------------------------------------------------------------" << ::std::endl
		      << "number of testcases:     " << traversal.test_case_count() << ::std::endl 
		      << "------------------------------------------------------------------------------" << ::std::endl;

}

void Test_System_Core::info()
    throw(Test_System_Exception)
{
}



UNITTEST_NAMESPACE_END;
DIAGNOSTICS_NAMESPACE_END;


