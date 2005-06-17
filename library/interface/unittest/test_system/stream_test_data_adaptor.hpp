
/*
 * Diagnostics - A Framework for Program Monitoring and Diagnostics
 * Copyright (C) 2002-2005 Christian Schallhart
 *
 * For permission to use, modify, copy, or distribute this software,
 * contact the author (christian@schallhart.net). 
 */

/**
 * @file diagnostics/unittest/test_system/stream_test_data_adaptor.hpp
 *
 * @brief [LEVEL: init] @ref
 * diagnostics::unittest::Stream_Test_Data_Adaptor class
 *
 * $Id: stream_test_data_adaptor.hpp,v 1.2 2005/06/17 12:33:44 schallha Exp $
 *
 * @todo check file
 * 
 * @author Christian Schallhart
 */
#ifndef DIAGNOSTICS__UNITTEST__TEST_SYSTEM__STREAM_TEST_DATA_ADAPTOR_HPP__INCLUDE_GUARD
#define DIAGNOSTICS__UNITTEST__TEST_SYSTEM__STREAM_TEST_DATA_ADAPTOR_HPP__INCLUDE_GUARD

// used as base class
#include <diagnostics/unittest/test_system/interactive_test_data_adaptor.hpp>

// used by value in the interface
#include <iostream>

DIAGNOSTICS_NAMESPACE_BEGIN;
UNITTEST_NAMESPACE_BEGIN;

/**
 * @class Stream_Test_Data_Adaptor diagnostics/unittest/test_system/stream_test_data_adaptor.hpp
 *
 * @brief Adapts a @ref Test_Data_Source to a @ref Test_Data while
 * using stream-based user-interaction to optionally update the
 * testdata database in case of missing entries or mismachtes.
 *
 * The user-interaction can be switched on/off using the calls
 * is_interactive() and interactive(bool).
 *
 * @test library/source/unittest/test_system/stream_test_data_adaptor.t.cpp
 *
 * @nosubgrouping
 */
class Stream_Test_Data_Adaptor :
    public Interactive_Test_Data_Adaptor
{
    ////////////////////////////////////////////////////////////////////////////////
    /**
     * @name Types
     * @{
     */
private:
    typedef Stream_Test_Data_Adaptor Self;
    // @}

    ////////////////////////////////////////////////////////////////////////////////
    /**
     * @name Disabled Creation
     * @{
     */
private:
    Stream_Test_Data_Adaptor(Self const & other);
    Self & operator=(Self const & other);

    // @}

    ////////////////////////////////////////////////////////////////////////////////
    /**
     * @name Creation
     * @{
     */
public:
    /**
     * @brief @a input is used for user input, @a output is used for
     * reporting to the user.
	 *
	 * @post is_interactive()=true
	 *
     * @throw never
     */
    Stream_Test_Data_Adaptor(::std::istream & input,
							 ::std::ostream & output);

    /**
     * @brief noop
     *
     * @throw never
     */
    virtual ~Stream_Test_Data_Adaptor();
    // @}



	////////////////////////////////////////////////////////////////////////////////
    /**
     * @name Interactive/Noninteractive mode
     * @{
     */
public:
	/**
     * @brief returns true iff this is currently in interactive mode.
	 *
	 * throw never
     */ 
	bool is_interactive() const;

	/**
     * @brief allows to switch the interactive mode on/off
	 *
	 * post is_interactive()==@a val
	 *
	 * throw never
     */
	void interactive(bool const val);
	// @}

	////////////////////////////////////////////////////////////////////////////////
    /**
     * @name Interface of Interactive_Test_Data_Adaptor
     * @{
     */
protected:
	/**
     * @brief if is_interactive()==false, it returns false. Otherwise,
     * the user asked whether to accept @a id / @a data as new entry. 
	 *
	 * @throw never
     */ 
	virtual bool p_missing_test_data(::std::string const & id, 
									 ::std::string & data) const;
	
	/**
     * @brief if is_interactive()==false, it returns false. Otherwise,
     * the user asked whether to accept @a new_data as new value for
     * @a id instead of @a data. @a new_data can be modified too.
	 *
	 * @throw never
     */
	virtual bool p_mismatching_test_data(::std::string const & id,
										 ::std::string const & data,
										 ::std::string & new_data) const;
	// @}

	////////////////////////////////////////////////////////////////////////////////
    /**
     * @name State
     * @{
     */
private:
	::std::istream & m_input;
	::std::ostream & m_output;
	bool m_interactive;
	// @}
};

UNITTEST_NAMESPACE_END;
DIAGNOSTICS_NAMESPACE_END;


#endif
