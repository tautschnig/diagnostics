
#include "library/source/unittest/test_system/run_test_suite_traversal.hpp"

#include <diagnostics/macros/test_front_end.hpp>

#include "library/source/unittest/name_separators.hpp"
#include "library/source/unittest/test_data_handling/filter_test_data.hpp"


DIAGNOSTICS_NAMESPACE_BEGIN;
UNITTEST_NAMESPACE_BEGIN;

Run_Test_Suite_Traversal::~Run_Test_Suite_Traversal()
{
}

Run_Test_Suite_Traversal::Run_Test_Suite_Traversal(Test_Data * const test_data) 
    : m_test_data(test_data)
{
}

void Run_Test_Suite_Traversal::visit_hook(Test_Suite const * const test_suite,
					  ::std::vector< ::std::string> const & path,
					  Level_t const level)
{
}

void Run_Test_Suite_Traversal::leave_hook(Test_Suite const * const test_suite,
					  ::std::vector< ::std::string> const & path,
					  Level_t const level)
{
}


void Run_Test_Suite_Traversal::visit_hook(Test_Case const * const test_case,
					  ::std::vector< ::std::string> const & path,
					  Level_t const level)
{
    ::std::string test_case_path;
    ::std::vector< ::std::string>::const_iterator current(path.begin());
    ::std::vector< ::std::string>::const_iterator const end(path.end());
    for(;current!=end;++current) test_case_path+= (*current) + DIAGNOSTICS_UNITTEST_TEST_CASE_NAME_SEPARATOR;
    test_case_path+=test_case->name();
    ::std::string const test_data_filter(test_case_path+DIAGNOSTICS_UNITTEST_TEST_DATA_NAME_SEPARATOR);

    Filter_Test_Data test_data;
    test_data.attatch(test_data_filter,m_test_data);

    TESTCASE_ENTER(test_case_path);
    TEST_EXCEPTIONLESS_BLOCK_ENTER;
    test_case->run(test_data);
    TEST_EXCEPTIONLESS_BLOCK_EXIT;
    TESTCASE_EXIT;
}


UNITTEST_NAMESPACE_END;
DIAGNOSTICS_NAMESPACE_END;
