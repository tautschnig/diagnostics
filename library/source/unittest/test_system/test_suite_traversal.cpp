
#include <diagnostics/unittest/test_system/test_suite_traversal.hpp>

#include <diagnostics/unittest/test_suite.hpp>
#include <diagnostics/unittest/test_case.hpp>

#include "library/source/unittest/name_separators.hpp"

DIAGNOSTICS_NAMESPACE_BEGIN;
UNITTEST_NAMESPACE_BEGIN;

Test_Suite_Traversal::Test_Suite_Traversal()
{
}

Test_Suite_Traversal::~Test_Suite_Traversal()
{
}


void Test_Suite_Traversal::traverse(Test_Suite const & test_suite,
				    ::std::string mask,
				    Level_t const level)
{
    ::std::vector< ::std::string> path;
    traverse(test_suite,mask,path,level);
}


void Test_Suite_Traversal::traverse(Test_Suite const & test_suite,
				    ::std::string mask,
				    ::std::vector< ::std::string> & path,
				    Level_t const level)
{
    if(test_suite.name().size()!=0) {
	// test_suite has a name
	if(mask.find(DIAGNOSTICS_UNITTEST_TEST_CASE_NAME_SEPARATOR "*")==0) {
	    // there is an asterisk for this level
	    if(mask.size()!=sizeof(DIAGNOSTICS_UNITTEST_TEST_CASE_NAME_SEPARATOR "*")-1) {
		// asterisk is only for this level -- mask has to change
		mask.erase(0,sizeof(DIAGNOSTICS_UNITTEST_TEST_CASE_NAME_SEPARATOR "*")-1);
	    }
	}
	else {
	    ::std::string const prefix(DIAGNOSTICS_UNITTEST_TEST_CASE_NAME_SEPARATOR+test_suite.name());
	    if(mask.find(prefix)==0) {
		// the name of the suite is matched
		mask.erase(0,prefix.size());     
	    }
	}
    }
    

    visit_hook(test_suite,path,level);
    path.push_back(test_suite.name());
    {
	Test_Suite::Test_Cases_t::const_iterator current(test_suite.test_cases().begin());
	Test_Suite::Test_Cases_t::const_iterator const end(test_suite.test_cases().end());
	for(;current!=end;++current) traverse(**current,mask,path,level);
    }

    {
	Test_Suite::Test_Suites_t::const_iterator current(test_suite.test_suites().begin());
	Test_Suite::Test_Suites_t::const_iterator const end(test_suite.test_suites().end());
	for(;current!=end;++current) traverse(**current,mask,path,level);
    }
    path.erase(path.end()-1);
    leave_hook(test_suite,path,level);
}


void Test_Suite_Traversal::traverse(Test_Case const & test_case,
				    ::std::string const & mask,
				    ::std::vector< ::std::string> const & path,
				    Level_t const level)
{
    if(!test_case.is_testable_at(level) && level!=LEVEL_TEST) return;

    // asterisk or name matches
    if(mask==DIAGNOSTICS_UNITTEST_TEST_CASE_NAME_SEPARATOR "*" || 
       mask==DIAGNOSTICS_UNITTEST_TEST_CASE_NAME_SEPARATOR+test_case.name())
	visit_hook(test_case,path,level);
}



UNITTEST_NAMESPACE_END;
DIAGNOSTICS_NAMESPACE_END;
