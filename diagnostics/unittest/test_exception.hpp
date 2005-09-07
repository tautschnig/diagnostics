/*
 * Diagnostics - A Framework for Program Monitoring and Diagnostics
 * Copyright (C) 2002-2005 Christian Schallhart
 *
 * For permission to use, modify, copy, or distribute this software,
 * contact the author (christian@schallhart.net). 
 */

/**
 * @file diagnostics/unittest/test_exception.hpp
 *
 * @brief [LEVEL: beta] @ref diagnostics::unittest::Test_Exception
 * and @ref diagnostics::unittest::Test_System_Exception classes
 *
 * $Id: test_exception.hpp,v 1.11 2005/06/23 09:54:24 esdentem Exp $
 * 
 * @author Christian Schallhart
 *
 * @test none
 */

#ifndef DIAGNOSTICS__UNITTEST__TEST_EXCEPTION_HPP__INCLUDE_GUARD
#define DIAGNOSTICS__UNITTEST__TEST_EXCEPTION_HPP__INCLUDE_GUARD

#include <diagnostics/unittest/namespace.hpp>

// used as base class
#include <diagnostics/std_exception.hpp>


DIAGNOSTICS_NAMESPACE_BEGIN;
UNITTEST_NAMESPACE_BEGIN;

/**
 * @class Test_Exception diagnostics/unittest/test_exception.hpp 
 *
 * @brief Thrown if the test system detects an error of a @ref
 * Test_Case. USe this exception for errors which are detected by the
 * test-driver.
 *
 * For example, if a @ref Test_Case tries to get a string from @ref
 * Test_Data which does not exist, @ref Test_Data will throw a
 * Test_Exception. 
 *
 * Or, as another example, @ref TEST_ASSERT throws a Test_Exception.
 *
 * @nosubgrouping 
 */
class Test_Exception :
    public Std_Exception
{
public:
    /**
     * @throw never
     */
    inline Test_Exception(::std::string const & what) :
	Std_Exception(what)
    {
    }

    /**
     * @throw never
     */
    virtual ~Test_Exception() DIAGNOSTICS_EXCEPTIONS_THROW_DECL;
    
    /**
     * @throw never
     */
    virtual char const * name() const;
};

/**
 * @class Test_System_Exception diagnostics/unittest/test_exception.hpp 
 *
 * @brief Thrown if the test system detects detects an internal error or if
 * the client tries to tries to initialize a components of the test system in 
 * an erroneous way.
 *
 * For example, if a @ref Test_Case tries to get a string from @ref Test_Data
 * but the underlying @ref Test_Data is not initialized yet. 
 *
 * @nosubgrouping 
 */
class Test_System_Exception :
    public Std_Exception
{
public:
    /**
     * @throw never
     */
    inline Test_System_Exception(::std::string const & what) :
	Std_Exception(what)
    {
    }

    /**
     * @throw never
     */
    virtual ~Test_System_Exception() DIAGNOSTICS_EXCEPTIONS_THROW_DECL;

    /**
     * @throw never
     */
    virtual char const * name() const;
};


UNITTEST_NAMESPACE_END;
DIAGNOSTICS_NAMESPACE_END;

#endif

// vim:ts=4:sw=4
