/*
 * Diagnostics - A Framework for Program Monitoring and Diagnostics
 * Copyright (C) 2002-2005 Christian Schallhart
 *
 * For permission to use, modify, copy, or distribute this software,
 * contact the author (christian@schallhart.net). 
 */

/**
 * @file diagnostics/unittest/testing_namespaces.hpp
 * @brief [LEVEL: beta] the namespaces for test code
 *
 * $Id: testing_namespaces.hpp,v 1.4 2005/06/23 09:54:25 esdentem Exp $
 * 
 * @author Christian Schallhart
 */

#ifndef DIAGNOSTICS__UNITTEST__TESTING_NAMESPACES_HPP__INCLUDE_GUARD
#define DIAGNOSTICS__UNITTEST__TESTING_NAMESPACES_HPP__INCLUDE_GUARD

#ifndef TEST_NAMESPACE
/**
 * @brief general namespace for test-code: to be nested in the
 * namespace which contains the tested code
 */
#  define TEST_NAMESPACE testing
#  define TEST_NAMESPACE_BEGIN namespace TEST_NAMESPACE { void dummy_for_semicolon_do_not_use()
#  define TEST_NAMESPACE_END } void dummy_for_semicolon_do_not_use()
#endif

#define TEST_INTERNAL_CONCAT_1(A,B) A ## B
#define TEST_INTERNAL_CONCAT(A,B) TEST_INTERNAL_CONCAT_1(A,B)

/**
 * @brief the namespace for the test-code of a single component: to be
 * nested in the namespace which contains all the test code for a
 * given tested namespace.
 */
#define TEST_COMPONENT_TEST_NAMESPACE TEST_INTERNAL_CONCAT(COMPONENT_,TEST_COMPONENT_NAME)

#define TEST_COMPONENT_TEST_NAMESPACE_BEGIN namespace TEST_COMPONENT_TEST_NAMESPACE { void dummy_for_semicolon_do_not_use()
#define TEST_COMPONENT_TEST_NAMESPACE_END } void dummy_for_semicolon_do_not_use()

#endif
// vim:ts=4:sw=4
