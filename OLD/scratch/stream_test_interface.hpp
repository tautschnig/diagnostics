/*
 * Diagnostics - A Framework for Program Monitoring and Diagnostics
 * Copyright (C) 2002-2005 Christian Schallhart
 *
 * For permission to use, modify, copy, or distribute this software,
 * contact the author (christian@schallhart.net). 
 */

/**
 * @file diagnostics/unittest/test_system/stream_interactive_test_data_adaptor.hpp
 *
 * @brief [LEVEL: init] @ref
 * diagnostics::unittest::Stream_Test_Data_Interaction class
 *
 * $Id: stream_test_interface.hpp,v 1.2 2005/06/23 09:54:31 esdentem Exp $
 *
 * @todo check file
 * 
 * @author Christian Schallhart
 */
#ifndef DIAGNOSTICS__UNITTEST__TEST_SYSTEM__STREAM_TEST_DATA_INTERACTION_HPP__INCLUDE_GUARD
#define DIAGNOSTICS__UNITTEST__TEST_SYSTEM__STREAM_TEST_DATA_INTERACTION_HPP__INCLUDE_GUARD

// used as base class
#include <diagnostics/unittest/test_system/interactive_test_data_adaptor.hpp>

// used by value in the interface
#include <iostream>

DIAGNOSTICS_NAMESPACE_BEGIN;
UNITTEST_NAMESPACE_BEGIN;

/**
 * @class Stream_Test_Data_Interaction diagnostics/unittest/test_system/stream_test_data_interaction.hpp
 *
 * @brief Provides stream-based user interactions.
 *
 * @test library/source/unittest/test_system/stream_interactive_test_data_adaptor.t.cpp
 *
 * @nosubgrouping
 */
class Stream_Test_Data_Interaction :
    public Interactive_Test_Data_Adaptor_Interaction
{
    ////////////////////////////////////////////////////////////////////////////////
    /**
     * @name Types
     * @{
     */
private:
    typedef Stream_Test_Data_Interaction Self;
    // @}

    ////////////////////////////////////////////////////////////////////////////////
    /**
     * @name Disabled Creation
     * @{
     */
private:
    Stream_Test_Data_Interaction(Self const & other);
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
     * reporting to the user, and @a log is used as additional log
     * stream.
	 *
	 * @post is_interactive()=true
	 *
     * @throw never
     */
    Stream_Test_Data_Interaction(::std::istream & input,
						 ::std::ostream & output,
						 ::std::ostream & log);

    /**
     * @brief noop
     *
     * @throw never
     */
    virtual ~Stream_Test_Data_Interaction();
    // @}



	////////////////////////////////////////////////////////////////////////////////
    /**
     * @name Interactive/Noninteractive mode
     * @{
     */
public:
	bool is_interactive() const;
	void interactive(bool const val);
	// @}

	////////////////////////////////////////////////////////////////////////////////
    /**
     * @name Interface of Test_Interface
     * @{
     */
public:
	virtual bool missing_test_data(::std::string const & id, 
								   ::std::string & data);
	
	virtual bool mismatching_test_data(::std::string const & id,
									   ::std::string const & data,
									   ::std::string & new_data);
	// @}

	////////////////////////////////////////////////////////////////////////////////
    /**
     * @name State
     * @{
     */
private:
	::std::istream & m_input;
	::std::ostream & m_output;
	::std::ostream & m_log;
	bool m_interactive;
	// @}
};

UNITTEST_NAMESPACE_END;
DIAGNOSTICS_NAMESPACE_END;


#endif
// vim:ts=4:sw=4
