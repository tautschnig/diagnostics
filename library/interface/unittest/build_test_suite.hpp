/**
 * @file diagnostics/unittest/build_test_suite.hpp
 *
 * @brief [LEVEL: alpha] Declaration of the @ref build_test_suite method.
 *
 * $Id: build_test_suite.hpp,v 1.1 2003/05/20 20:05:54 christian Exp $
 * 
 * @author Christian Schallhart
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
 * the current test-driver.
 */
Test_Suite* build_test_suite();

UNITTEST_NAMESPACE_END;
DIAGNOSTICS_NAMESPACE_END;

#endif
