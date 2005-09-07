/*
 * Diagnostics - A Framework for Program Monitoring and Diagnostics
 * Copyright (C) 2002-2005 Christian Schallhart
 *
 * For permission to use, modify, copy, or distribute this software,
 * contact the author (christian@schallhart.net). 
 */

/**
 * @file diagnostics/util/blind_test_run_result.ts.hpp
 *
 * $Id$
 *
 * @author Christian Schallhart
 *
 * @brief [LEVEL: beta] @ref ::diagnostics::unittest::testing::blind_test_run_result 
 *
 * @test none
 */

#ifndef DIAGNOSTICS__UTIL__BLIND_TEST_RUN_RESULT_TS_HPP__INCLUDE_GUARD
#define DIAGNOSTICS__UTIL__BLIND_TEST_RUN_RESULT_TS_HPP__INCLUDE_GUARD

#include <diagnostics/unittest.hpp>

#include <string>

DIAGNOSTICS_NAMESPACE_BEGIN;
UNITTEST_NAMESPACE_BEGIN;
TEST_NAMESPACE_BEGIN;

/**
 * @brief takes a string which contains the output of zero or more
 * Test_Run_Result (generated with operator<<) and returns a string
 * which with the same content except that all system and exeuction
 * particularities are removed, i.e., no hostname, pid, tid, or timing
 * informaion is left.
 *
 * @attention this procedure is not intelligent. To help in case of
 * trouble, each cut-point is marked by an XX.
 *
 * @attention assumes that the Test_Run_Result contains only the @ref
 * TYPE_TESTCASE_ENTER and @ref TYPE_TESTCASE_EXIT @ref Record s.
 */ 
::std::string blind_test_run_result(::std::string const & in);

TEST_NAMESPACE_END;
UNITTEST_NAMESPACE_END;
DIAGNOSTICS_NAMESPACE_END;

#endif

// vim:ts=4:sw=4
