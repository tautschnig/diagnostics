#ifndef DIAGNOSTICS__LIBRARY__SOURCE__UTIL__DUMP_TEST_SUITE_TS_HPP__INCLUDE_GUARD
#define DIAGNOSTICS__LIBRARY__SOURCE__UTIL__DUMP_TEST_SUITE_TS_HPP__INCLUDE_GUARD

#include <diagnostics/unittest.hpp>

#include <string>

DIAGNOSTICS_NAMESPACE_BEGIN;
UNITTEST_NAMESPACE_BEGIN;
TEST_NAMESPACE_BEGIN;

::std::string dump_test_suite(::diagnostics::unittest::Test_Suite * test_suite,
			      ::std::string const & mask, 
			      ::diagnostics::Level_t const level);

TEST_NAMESPACE_END;
UNITTEST_NAMESPACE_END;
DIAGNOSTICS_NAMESPACE_END;

#endif

