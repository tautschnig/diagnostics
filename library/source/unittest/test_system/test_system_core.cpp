#include <diagnostics/unittest/test_system/test_system_core.hpp>

#include <diagnostics/configuration.hpp>

#include "library/source/unittest/test_system/run_test_suite_traversal.hpp"
#include "library/source/unittest/test_system/list_test_suite_traversal.hpp"

#include "library/source/unittest/test_system/test_logger.hpp"

#include <vector>

DIAGNOSTICS_NAMESPACE_BEGIN;
UNITTEST_NAMESPACE_BEGIN;

Test_System_Core::Test_System_Core(Test_Suite  * const test_suite,
				   Test_Data   * const test_data)
    : m_test_suite(test_suite),
      m_test_data(test_data)
{
}

    
Test_System_Core::~Test_System_Core()
{
}

    
void Test_System_Core::run(::std::string const & mask,
			   Level_t const level,
			   Test_Run_Results_t & results)
{
    ::std::vector< ::std::string> path;

    Test_Logger test_logger(level,results);
    
    // registering the logger
    Logging_Config::register_logger(&test_logger);

    Run_Test_Suite_Traversal traversal(m_test_data);
    traversal.traverse(m_test_suite,mask,level);

    // unregister the logger -- testing is done
    Logging_Config::unregister_logger(&test_logger);
}

void Test_System_Core::list(::std::string const & mask,
			    Level_t const level,
			    Test_List_Results_t & results)
{
//    List_Test_Suite_Traversal traversal(m_protocol_stream);
//    traversal.traverse(m_test_suite,mask,level);
//    
//    m_protocol_stream << "------------------------------------------------------------------------------" << ::std::endl
//		      << "number of testcases:     " << traversal.test_case_count() << ::std::endl 
//		      << "------------------------------------------------------------------------------" << ::std::endl;
//
}



UNITTEST_NAMESPACE_END;
DIAGNOSTICS_NAMESPACE_END;


