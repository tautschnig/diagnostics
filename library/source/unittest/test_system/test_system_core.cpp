#include <diagnostics/unittest/test_system/test_system_core.hpp>
#include <diagnostics/unittest/test_system/list_test_suite_traversal.hpp>

#include "library/source/unittest/test_system/run_test_suite_traversal.hpp"


#include <vector>

DIAGNOSTICS_NAMESPACE_BEGIN;
UNITTEST_NAMESPACE_BEGIN;

Test_System_Core::Test_System_Core(Level_t const build_level,
				   Test_Suite  & test_suite,
				   Test_Data   & test_data)
    : m_build_level(build_level),
      m_test_suite(test_suite),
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
    Run_Test_Suite_Traversal traversal(m_build_level,m_test_data,results);
    traversal.traverse(m_test_suite,mask,level);
}

void Test_System_Core::list(::std::string const & mask,
			    Level_t const level,
			    Test_List_Results_t & results)
{
    List_Test_Suite_Traversal traversal(results);
    traversal.traverse(m_test_suite,mask,level);
}



UNITTEST_NAMESPACE_END;
DIAGNOSTICS_NAMESPACE_END;


