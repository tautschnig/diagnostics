/*
 * Diagnostics - A Framework for Program Monitoring and Diagnostics
 * Copyright (C) 2002-2005 Christian Schallhart
 *
 * For permission to use, modify, copy, or distribute this software,
 * contact the author (christian@schallhart.net). 
 */

#ifndef DIAGNOSTICS__LIBRARY__SOURCE__UTIL__TEST_SUITES_TS_HPP__INCLUDE_GUARD
#define DIAGNOSTICS__LIBRARY__SOURCE__UTIL__TEST_SUITES_TS_HPP__INCLUDE_GUARD

#include <diagnostics/unittest.hpp>

DIAGNOSTICS_NAMESPACE_BEGIN;
UNITTEST_NAMESPACE_BEGIN;

class Test_Suite;

TEST_NAMESPACE_BEGIN;

::diagnostics::unittest::Test_Suite * simple_test_suite();
::diagnostics::unittest::Test_Suite * simple_unnamed_test_suite();
::diagnostics::unittest::Test_Suite * test_suite_all_test_case_variations();


TEST_NAMESPACE_END;
UNITTEST_NAMESPACE_END;
DIAGNOSTICS_NAMESPACE_END;


#endif
// vim:ts=4:sw=4
