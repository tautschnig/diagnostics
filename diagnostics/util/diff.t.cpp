/*
 * Diagnostics - A Framework for Program Monitoring and Diagnostics
 * Copyright (C) 2002-2005 Christian Schallhart
 *
 * For permission to use, modify, copy, or distribute this software,
 * contact the author (christian@schallhart.net). 
 */

/**
 * @file diagnostics/util/diff.t.cpp
 *
 * @brief [LEVEL: alpha] testing @ref diagnostics::internal::diff_text
 *
 * $Id$
 *
 * @author Piotr Esden-Tempski
 */

#include <diagnostics/unittest.hpp>

#include <diagnostics/unittest/std_test_case.hpp>

// used components
#include <diagnostics/util/diff.hpp>

#define TEST_COMPONENT_NAME diff
#define TEST_COMPONENT_NAMESPACE diagnostics::internal

DIAGNOSTICS_NAMESPACE_BEGIN;
INTERNAL_NAMESPACE_BEGIN;
TEST_NAMESPACE_BEGIN;
TEST_COMPONENT_TEST_NAMESPACE_BEGIN;
using namespace unittest;

/**
 * @brief [PRO] fct/normal: test the call by value interface
 */
void diff_call_by_value(Test_Data & test_data)
{
    ::std::string result;
    diff_text("Blubb\nBlubber", "Blubb\nbalub\nBlubber", result, true);
    TEST_ASSERT(test_data.compare("one line added",result));
}

/**
 * @brief [PRO] fct/normal: test the return value interface
 */
void diff_return_value(Test_Data & test_data)
{
	TEST_ASSERT(test_data.compare("one line added",
				      diff_text("Blubb\nBlubber", "Blubb\nbalub\nBlubber", true)));
}

TEST_COMPONENT_TEST_NAMESPACE_END;
TEST_NAMESPACE_END;
INTERNAL_NAMESPACE_END;
DIAGNOSTICS_NAMESPACE_END;


TEST_SUITE_BEGIN;
TEST_NORMAL_CASE(&diff_call_by_value,LEVEL_PROD);
TEST_NORMAL_CASE(&diff_return_value,LEVEL_PROD);
TEST_SUITE_END;

STREAM_TEST_SYSTEM_MAIN;
// vim:ts=4:sw=4
