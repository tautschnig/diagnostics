/*
 * Diagnostics - A Framework for Program Monitoring and Diagnostics
 * Copyright (C) 2002-2005 Christian Schallhart
 *
 * For permission to use, modify, copy, or distribute this software,
 * contact the author (christian@schallhart.net). 
 */

/**
 * @file diagnostics/unittest/build_test_suite.hpp
 *
 * @brief [LEVEL: beta] Declaration of the @ref diagnostics::unittest::build_test_suite method.
 *
 * $Id: build_test_suite.hpp,v 1.4 2005/06/23 09:54:24 esdentem Exp $
 * 
 * @author Christian Schallhart
 *
 * @test none
 */
#ifndef DIAGNOSTICS__UNITTEST__BUILD_TEST_SUITE_HPP__INCLUDE_GUARD
#define DIAGNOSTICS__UNITTEST__BUILD_TEST_SUITE_HPP__INCLUDE_GUARD

#include <diagnostics/frame/namespace.hpp>
#include <diagnostics/unittest/namespace.hpp>

DIAGNOSTICS_NAMESPACE_BEGIN;
UNITTEST_NAMESPACE_BEGIN;

// used by reference in the interface
// diagnostics/unittest/test_suite.hpp
class Test_Suite;

/**
 * @brief This method is used by test backends to obtain the tests of
 * the current test-driver (the cpp file, which contains the unittest).
 */
Test_Suite* build_test_suite();

UNITTEST_NAMESPACE_END;
DIAGNOSTICS_NAMESPACE_END;

#endif

// vim:ts=4:sw=4
