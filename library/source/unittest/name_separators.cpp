
#include "library/source/unittest/name_separators.hpp"

DIAGNOSTICS_NAMESPACE_BEGIN;
UNITTEST_NAMESPACE_BEGIN;
INTERNAL_NAMESPACE_BEGIN;

bool name_adheres_convention(::std::string const & name)
{
    if(::std::string::npos!=name.find(DIAGNOSTICS_UNITTEST_TEST_CASE_NAME_SEPARATOR))
	return false;
    if(::std::string::npos!=name.find(DIAGNOSTICS_UNITTEST_TEST_DATA_NAME_SEPARATOR))
	return false;
    return true;
}


bool path_adheres_convention(::std::string const & path)
{
    // must begin with a '/' (DIAGNOSTICS_UNITTEST_TEST_CASE_NAME_SEPARATOR)
    if(path.find(DIAGNOSTICS_UNITTEST_TEST_CASE_NAME_SEPARATOR)!=0) 
	return false;
    
    // is not allowed to conatain '//' (DIAGNOSTICS_UNITTEST_TEST_DATA_NAME_SEPARATOR)
    if(path.find(DIAGNOSTICS_UNITTEST_TEST_DATA_NAME_SEPARATOR)!= ::std::string::npos)
	return false;

    // is not allowed to conatain '*'
    if(path.find('*')!= ::std::string::npos)
	return false;

    // is not allowed to contain a CASE_SEPERATOR directly followed by another one.
    // at the moment, that's the same as the previous check -- but who knows.... the future.
    //if(DIAGNOSTICS_UNITTEST_TEST_CASE_NAME_SEPARATOR DIAGNOSTICS_UNITTEST_TEST_CASE_NAME_SEPARATOR !=
    // DIAGNOSTICS_UNITTEST_TEST_DATA_NAME_SEPARATOR)
    //    if(path.find(DIAGNOSTICS_UNITTEST_TEST_CASE_NAME_SEPARATOR 
    //		     DIAGNOSTICS_UNITTEST_TEST_CASE_NAME_SEPARATOR)!= ::std::string::npos)
    //return false;

    return true;
}


INTERNAL_NAMESPACE_END;
UNITTEST_NAMESPACE_END;
DIAGNOSTICS_NAMESPACE_END;
