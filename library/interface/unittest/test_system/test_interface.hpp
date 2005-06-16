/*
 * Diagnostics - A Framework for Program Monitoring and Diagnostics
 * Copyright (C) 2002-2005 Christian Schallhart
 *
 * For permission to use, modify, copy, or distribute this software,
 * contact the author (christian@schallhart.net). 
 */

/**
 * @file diagnostics/unittest/test_interface/test_interface.hpp
 *
 * @brief [LEVEL: init] @ref diagnostics::unittest::Test_Interface
 * interface
 *
 * $Id: test_interface.hpp,v 1.1 2005/06/16 18:42:46 schallha Exp $
 * 
 * @todo check file
 *
 * @author Christian Schallhart
 */
#ifndef DIAGNOSTICS__UNITTEST__TEST_INTERFACE_HPP__INCLUDE_GUARD
#define DIAGNOSTICS__UNITTEST__TEST_INTERFACE_HPP__INCLUDE_GUARD

#include <diagnostics/frame/namespace.hpp>
#include <diagnostics/unittest/namespace.hpp>

// used by value in the interface
#include <string>

DIAGNOSTICS_NAMESPACE_BEGIN;
UNITTEST_NAMESPACE_BEGIN;

// used in the interface by reference
// <diagnostics/unittest/test_system/test_run_result.hpp>
class Test_Run_Result;

// used in the interface by reference
// <diagnostics/unittest/test_system/test_list_result.hpp>
class Test_List_Result;


/**
 * @class Test_Interface diagnostics/unittest/test_interface.hpp
 *
 * @brief The Test_Interface is encapsulates the user interactions
 * which might occur during a test run. A concrete @ref Test_Interface
 * might be used for batch runs or interactive runs. 
 *
 * @test no testing
 *
 * @nosubgrouping
 */
class Test_Interface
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
	virtual ~Test_Interface();
    // @}



	////////////////////////////////////////////////////////////////////////////////
    /**
     * @name Interaction Interface
     * @{
     */
public:
	/**
     * @brief If an entry in the testdata database is missing, this
     * method is called. @a id is the id of the missing data while @a
     * data is the proposed value.
	 *
	 * @return true if the @a id is a accepted with a possible
	 * modified value @a data
	 *
	 * @throw never
     */ 
	virtual bool missing_test_data(::std::string const & id, 
								   ::std::string & data)=0;

	/**
     * @brief If an entry in the testdata database is not matched,
     * this method is called. @a id is the id of the mismatched data
     * while @a data is the old stored value. In @a new_data the newly
     * occurring data is stored.
	 *
	 * @return true if the @a id is a accepted with a possible
	 * modified value @a new_data
	 *
	 * @throw never
     */ 
	virtual bool mismatching_test_data(::std::string const & id,
									   ::std::string const & data,
									   ::std::string & new_data)=0;
	
	/**
     * @brief A new Test_Run_Result occured while running a set of
     * Test_Cases. Log it.
	 *
	 * @throw never
     */ 
	virtual void log_test_run_result(Test_Run_Result const & result)=0;

	/**
     * @brief A new Test_List_Result occured while searching a set of
     * Test_Cases. Log it.
	 *
	 * @throw never
     */
	virtual void log_test_list_result(Test_List_Result const & result)=0;
    // @}
};

UNITTEST_NAMESPACE_END;
DIAGNOSTICS_NAMESPACE_END;


#endif
