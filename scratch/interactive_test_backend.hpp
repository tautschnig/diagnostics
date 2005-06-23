/*
 * Diagnostics - A Framework for Program Monitoring and Diagnostics
 * Copyright (C) 2002-2005 Christian Schallhart
 *
 * For permission to use, modify, copy, or distribute this software,
 * contact the author (christian@schallhart.net). 
 */

/**
 * @file diagnostics/unittest/interactive_test_backend/interactive_test_backend.hpp
 *
 * @brief [LEVEL: init] @ref diagnostics::unittest::Interactive_Test_Backend
 * interface
 *
 * $Id: interactive_test_backend.hpp,v 1.2 2005/06/23 09:54:31 esdentem Exp $
 *
 * @todo check file
 * 
 * @author Christian Schallhart
 */
#ifndef DIAGNOSTICS__UNITTEST__TEST_SYSTEM__INTERACTIVE_TEST_BACKEND_HPP__INCLUDE_GUARD
#define DIAGNOSTICS__UNITTEST__TEST_SYSTEM__INTERACTIVE_TEST_BACKEND_HPP__INCLUDE_GUARD

#include <diagnostics/frame/namespace.hpp>
#include <diagnostics/unittest/namespace.hpp>

// used as base class
#include <diagnostics/unittest/test_system/test_backend.hpp>



DIAGNOSTICS_NAMESPACE_BEGIN;
UNITTEST_NAMESPACE_BEGIN;

// used by reference in the interface
class Test_Interface;

// used by reference in the interface
class Interactive_Test_Backend_Implementation;

/**
 * @class Interactive_Test_Backend diagnostics/unittest/test_system/interactive_test_backend.hpp
 *
 * @brief Interactive_Test_Backend is the typical implamentation of
 * @ref Test_Backend. It takes a @ref Test_Interface which provides
 * call-backs for possible user-interactions. Furthermore, it takes a
 * path to a testdata database which will be fed to the test cases. 
 *
 * @test no testing
 *
 * @nosubgrouping
 */
class Interactive_Test_Backend
	: public Test_Backend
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
	 * @todo document
	 *
     * @throw never
     */
	virtual ~Interactive_Test_Backend();

	/**
	 * @brief Constructs a new Interactive_Test_Backend. It uses a @a
	 * Test_Interface to manage all user interactions.
	 *
	 * @pre @a build_level < @ref LEVEL_TEST
	 * @pre @a test_data_file_name must be valid path
	 *
	 * @throw Test_System_Exception is any precondition is not met
     */ 
	Interactive_Test_Backend(Level_t const build_level,
							 ::std::string const & test_data_file_name,
							 Test_Interface & interface);
    // @}



    ////////////////////////////////////////////////////////////////////////////////
    /**
     * @name Test_Backend Interface Implementation
     * @{
     */
public:
	virtual void add(Test_Suite * const test_suite);
    virtual void add(Test_Case * const test_case);
    virtual int list(::std::string const & mask,Level_t const level) const;
    virtual int run(::std::string const & mask,Level_t const level,
					int & failed,int & invalid, int & successful) const;
    // @}

    ////////////////////////////////////////////////////////////////////////////////
    /**
     * @name Encapsulated State
     * @{
     */
private:
    Interactive_Test_Backend_Implementation * m_impl;
    // @}
};

UNITTEST_NAMESPACE_END;
DIAGNOSTICS_NAMESPACE_END;


#endif
// vim:ts=4:sw=4
