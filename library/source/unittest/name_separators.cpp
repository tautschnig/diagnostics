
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


INTERNAL_NAMESPACE_END;
UNITTEST_NAMESPACE_END;
DIAGNOSTICS_NAMESPACE_END;
