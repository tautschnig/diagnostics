/*
 * Diagnostics - A Framework for Program Monitoring and Diagnostics
 * Copyright (C) 2002-2005 Christian Schallhart
 *
 * For permission to use, modify, copy, or distribute this software,
 * contact the author (christian@schallhart.net). 
 */

/**
 * @file library/interface/unittest/test_system/stream_test_data_interaction.cpp
 *
 * @brief [LEVEL: init] implementation of @ref
 * diagnostics::unittest::Stream_Test_Data_Interaction class
 *
 * $Id: stream_test_data_interaction.cpp,v 1.2 2005/06/23 09:54:31 esdentem Exp $
 * 
 * @author Christian Schallhart
 */

#include <diagnostics/unittest/test_system/stream_test_data_interaction.hpp>

#include <diagnostics/unittest/test_exception.hpp>

#include <diagnostics/unittest/test_system/test_run_result.hpp>
#include <diagnostics/unittest/test_system/test_list_result.hpp>

#include <iostream>

DIAGNOSTICS_NAMESPACE_BEGIN;
UNITTEST_NAMESPACE_BEGIN;

Stream_Test_Data_Interaction::~Stream_Test_Data_Interaction()
{
}

Stream_Test_Data_Interaction::Stream_Test_Data_Interaction(::std::istream & input,
														   ::std::ostream & output,
														   ::std::ostream & log) 
	: m_input(input),
	  m_output(output),
	  m_log(log),
	  m_interactive(true)
{
}

bool Stream_Test_Data_Interaction::is_interactive() const
{
	return m_interactive;
}

void Stream_Test_Data_Interaction::interactive(bool const val)
{
	m_interactive=val;
}


bool Stream_Test_Data_Interaction::missing_test_data(::std::string const & id, 
													 ::std::string & data)
{
	if(!m_interactive) return false;
	
	/// @todo something more sensible. Allow editing of data
	m_output << "MISSING ENTRY: ID='" << id << "'" << "proceed ?\n"
			 << data
			 << ::std::endl;
	char c;
	m_input >> c;
	return (c=='Y' || c=='y') ;
}
	
bool Stream_Test_Data_Interaction::mismatching_test_data(::std::string const & id,
														 ::std::string const & data,
														 ::std::string & new_data)
{
	if(!m_interactive) return false;

	m_output << "MISSMATCHING ENTRY: ID='" << id << "'" << "proceed ?\n"
			 << data
			 << "\n---------------------------------------------------------\n"
			 << new_data << ::std::endl;
	char c;
	m_input >> c;
	return (c=='Y' || c=='y');
}
	
UNITTEST_NAMESPACE_END;
DIAGNOSTICS_NAMESPACE_END;


// vim:ts=4:sw=4
