/*
 * Diagnostics - A Framework for Program Monitoring and Diagnostics
 * Copyright (C) 2002-2005 Christian Schallhart
 *
 * For permission to use, modify, copy, or distribute this software,
 * contact the author (christian@schallhart.net). 
 */

/**
 * @file diagnostics/unittest/test_data.hpp
 *
 * @brief [LEVEL: alpha] @ref diagnostics::unittest::Test_Data Interface
 *
 * $Id: test_data.hpp,v 1.13 2005/06/10 13:39:57 schallha Exp $
 * 
 * @author Christian Schallhart
 */

#ifndef DIAGNOSTICS__UNITTEST__TESTDATA_HPP__INCLUDE_GUARD
#define DIAGNOSTICS__UNITTEST__TESTDATA_HPP__INCLUDE_GUARD

#include <diagnostics/frame/namespace.hpp>
#include <diagnostics/unittest/namespace.hpp>

// used in the interface by reference
#include <string>

DIAGNOSTICS_NAMESPACE_BEGIN;
UNITTEST_NAMESPACE_BEGIN;


/**
 * @class Test_Data diagnostics/unittest/test_data.hpp
 *
 * @brief A Test_Data Interface is supplied to each @ref Test_Case
 * when its run method is called to access test-relevant data.
 *
 * The @ref Test_Case can use this interface to obtain data by using
 * the @ref get method and to check whether some results match by
 * invoking the @ref compare method.  The handling in the case of an
 * error (non-existing entry or mismatch) depends on the underlying
 * implementation.
 *
 * @note A concrete implementation might interact with the user in the
 * case of an error and allow the user to modify the underlying
 * Test_Data. This is useful for building up Test_Data for Test_Cases.
 *
 * @test no testing -- no compliance test
 *
 * @nosubgrouping
 */
class Test_Data
{
public:
    /**
     * @brief noop
     *
     * @throw never
     */
    virtual ~Test_Data();


    ////////////////////////////////////////////////////////////////////////////////
    /**
     * @name Accessors
     * @{
     */
public:
    /**
     * @brief gives a reference to the string with @a id
     *
     * @throw Test_Exception if no string with @a id can be supplied
     * 
     * @throw Test_System_Exception if an internal error occurs (not
     * caused by the testcase but by the test environment).
     */
    virtual ::std::string const & get(::std::string const & id) const 
	=0;

    // @}

    ////////////////////////////////////////////////////////////////////////////////
    /**
     * @name Modifiers
     * @{
     */
public:
    /**
     * @brief compares @a data with the string of @a id (returns
     * true in case of a match)
     *
     * @throw Test_Exception if no string with @a id can be supplied.
     *
     * @throw Test_System_Exception if an internal error occurs (not
     * caused by the testcase but by the test environment).
     */
    virtual bool compare(::std::string const & id,::std::string const & data) 
	=0;
    // @}
};

UNITTEST_NAMESPACE_END;
DIAGNOSTICS_NAMESPACE_END;

#endif
