/*
 * Diagnostics - A Framework for Program Monitoring and Diagnostics
 * Copyright (C) 2002-2005 Christian Schallhart
 *
 * For permission to use, modify, copy, or distribute this software,
 * contact the author (christian@schallhart.net). 
 */

/**
 * @file library/interface/unittest/test_system/stream_test_data_adaptor.cpp
 *
 * @brief [LEVEL: alpha] implementation of @ref
 * diagnostics::unittest::Stream_Test_Data_Adaptor class
 *
 * $Id: stream_test_data_adaptor.cpp,v 1.6 2005/06/23 09:54:26 esdentem Exp $
 * 
 * @author Christian Schallhart
 */

#include <diagnostics/unittest/test_system/stream_test_data_adaptor.hpp>

#include <diagnostics/unittest/test_exception.hpp>
#include <diagnostics/unittest/test_system/diff.hpp>

DIAGNOSTICS_NAMESPACE_BEGIN;
UNITTEST_NAMESPACE_BEGIN;

Stream_Test_Data_Adaptor::~Stream_Test_Data_Adaptor()
{
}

Stream_Test_Data_Adaptor::Stream_Test_Data_Adaptor(::std::istream & input,
												   ::std::ostream & output) 
	: m_input(input),
	  m_output(output),
	  m_mode(MODE_INTERACTIVE)
{
}

Stream_Test_Data_Adaptor::Mode_t Stream_Test_Data_Adaptor::mode() const
{
	return m_mode;
}

void Stream_Test_Data_Adaptor::mode(Mode_t const mode)
{
	m_mode=mode;
}


bool Stream_Test_Data_Adaptor::p_missing_test_data(::std::string const & id, 
												   ::std::string & data) const
{
	if(m_mode==MODE_ACCEPT) return true;
	if(m_mode==MODE_REJECT) return false;
		
	m_output << "MISSING ENTRY: ID='" << id << "'" << "proceed ?\n"
			 << data
			 << ::std::endl;
	char c;
	m_input >> c;
	return (c=='Y' || c=='y') ;
}
	
bool Stream_Test_Data_Adaptor::p_mismatching_test_data(::std::string const & id,
													   ::std::string const & data,
													   ::std::string & new_data) const
{
	Diff diff;
	if(m_mode==MODE_ACCEPT) return true;
	if(m_mode==MODE_REJECT) return false;

	m_output << "MISSMATCHING ENTRY: ID='" << id << "'" << "proceed ?\n" 
			 << diff.diff(data, new_data, true) << ::std::endl;

	char c;
	m_input >> c;
	return (c=='Y' || c=='y');
}
	
UNITTEST_NAMESPACE_END;
DIAGNOSTICS_NAMESPACE_END;


// vim:ts=4:sw=4
