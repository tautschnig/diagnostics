/*
 * Diagnostics - A Framework for Program Monitoring and Diagnostics
 * Copyright (C) 2002-2005 Christian Schallhart
 *
 * For permission to use, modify, copy, or distribute this software,
 * contact the author (christian@schallhart.net). 
 */

/**
 * @file diagnostics/unittest/test_backend/test_backend.hpp
 *
 * @brief [LEVEL: init] @ref diagnostics::unittest::Test_Backend
 * interface
 *
 * $Id: test_backend.hpp,v 1.2 2005/06/23 09:54:31 esdentem Exp $
 * 
 * @author Christian Schallhart
 */
#ifndef DIAGNOSTICS__UNITTEST__TEST_SYSTEM__TEST_BACKEND_HPP__INCLUDE_GUARD
#define DIAGNOSTICS__UNITTEST__TEST_SYSTEM__TEST_BACKEND_HPP__INCLUDE_GUARD

#include <diagnostics/frame/namespace.hpp>
#include <diagnostics/unittest/namespace.hpp>

// used by value in the interface
#include <diagnostics/frame/level.hpp>

// used by value in the interface
#include <string>


DIAGNOSTICS_NAMESPACE_BEGIN;
UNITTEST_NAMESPACE_BEGIN;

// used in the interface by reference
// <diagnostics/unittest/test_suite.hpp>
class Test_Suite;

// used in the interface by reference
// <diagnostics/unittest/test_case.hpp>
class Test_Case;

// used in the interface by reference
// <diagnostics/unittest/test_interface.hpp>
class Test_Interface;


/**
 * @class Test_Backend diagnostics/unittest/test_system/test_backend.hpp
 *
 * @brief The Test_Backend is used to encapsulate the testing process
 * but WITHOUT the possibly occuring user interaction. @ref Test_Case
 * s and @ref Test_Suite s are added to the the backend to be listed
 * and run with the respective calles. What is precisely happening in
 * case of test case running and listing is left to the Test_Backend,
 * i.e., a concrete Test_Backend represents a certain configuration
 * for testing.
 *
 * More precisely, a Test_Backend must provide its Test_Cases with
 * @ref Test_Data and must log and evaluate the test case execusions.
 *
 * The purpose of the class is the encapsulation of the further
 * details of the test system. The controll loop which decides which
 * cases are to be listed and executed is left to the calling class. 
 *
 * @test no testing
 *
 * @nosubgrouping
 */
class Test_Backend
{
    ////////////////////////////////////////////////////////////////////////////////
    /**
     * @name Creation
     * @{
     */
public:
    /**
     * @brief do nothing
     *
     * @throw never
     */
	virtual ~Test_Backend();
    // @}



    ////////////////////////////////////////////////////////////////////////////////
    /**
     * @name Test Suite Building
     * @{
     */
public:
    /**
     * @brief adding a @ref Test_Suite 
     *
     * @pre @a test_suite != NULL
     * @pre @a test_suite->name() != ""
     * @pre there is no other already added Test_Suite with the same name
     *
     * @throw Test_System_Exception if a precondition is not met
     */
	virtual void add(Test_Suite * const test_suite)=0;


    /**
     * @brief adding a @ref Test_Case
     *
     * @pre @a test_case != NULL
     * @pre @a test_case->name() != ""
     * @pre there is no other already added Test_Case with the same name
     *
     * @throw Test_System_Exception if a precondition is not met
     */
    virtual void add(Test_Case * const test_case)=0;
    // @}


    ////////////////////////////////////////////////////////////////////////////////
    /**
     * @name Test Suite Listing and Running
     * @{
     */
public:
	/**
     * @brief Iterates through all test cases matched by @a mask and
     * @a level (defined according to @ref Test_Suite_Traversal). For
     * each matched @ref Test_Case, log_test_list_result of @ref
     * Test_Interface is invoked with the corresponding @ref
     * Test_List_Result.
	 *
	 * @pre @ref mask_adheres_convention(@a mask)==true
	 * @pre @a level <= @ref LEVEL_TEST
	 *
	 * @throw Test_System_Exception if any precondition fails
	 *
	 * @return the number of matched Test_Cases.
     */ 
    virtual int list(::std::string const & mask,Level_t const level) const=0;

	/**
     * @brief Iterates through all test cases matched by @a mask and
     * @a level (defined according to @ref Test_Suite_Traversal).
     * Each matched @ref Test_Case is executed and log_test_run_result
     * of @ref Test_Interface is invoked with the @ref
     * Test_Run_Result.
	 *
	 * @a failed is set to the number of failed test cases,
	 * @a invoked to the number of invalid test cases,
	 * @a successful to the number of successful test cases.
	 *
	 * @pre @ref mask_adheres_convention(@a mask)==true
	 * @pre @a level <= @ref LEVEL_TEST
	 *
	 * @throw Test_System+Exception if any precondition fails
	 *
	 * @return the number of matched Test_Cases.
     */
    virtual int run(::std::string const & mask,Level_t const level,
					int & failed,int & invalid, int & successful) const=0;
    // @}
};

UNITTEST_NAMESPACE_END;
DIAGNOSTICS_NAMESPACE_END;


#endif
// vim:ts=4:sw=4
