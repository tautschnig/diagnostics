/*
 * Diagnostics - A Framework for Program Monitoring and Diagnostics
 * Copyright (C) 2002-2005 Christian Schallhart
 *
 * For permission to use, modify, copy, or distribute this software,
 * contact the author (christian@schallhart.net). 
 */

/**
 * @file library/interface/unittest/test_system/stdio_interactive_test_data_adaptor.cpp
 *
 * @brief [LEVEL: alpha] implementation of @ref
 * diagnostics::unittest::Stdio_Interactive_Test_Data_Adaptor class
 *
 * $Id: stdio_interactive_test_data_adaptor.cpp,v 1.2 2005/06/23 09:54:31 esdentem Exp $
 * 
 * @author Christian Schallhart
 */

#include <diagnostics/unittest/test_system/stdio_interactive_test_data_adaptor.hpp>

#include <diagnostics/unittest/test_system/test_data_source.hpp>
#include <diagnostics/unittest/test_exception.hpp>

#include <iostream>

DIAGNOSTICS_NAMESPACE_BEGIN;
UNITTEST_NAMESPACE_BEGIN;

Stdio_Interactive_Test_Data_Adaptor::~Stdio_Interactive_Test_Data_Adaptor()
{
}


Stdio_Interactive_Test_Data_Adaptor::Stdio_Interactive_Test_Data_Adaptor() 
    : m_test_data_source(NULL)
{
}


Test_Data_Source* Stdio_Interactive_Test_Data_Adaptor::backend() const
{
    return m_test_data_source;
}


void Stdio_Interactive_Test_Data_Adaptor::attach(Test_Data_Source * const test_data_source)
{
    if(test_data_source==NULL) throw Test_System_Exception("test_data_source==NULL");
    m_test_data_source=test_data_source;
}

    
::std::string const & Stdio_Interactive_Test_Data_Adaptor::get(::std::string const & id) const 
{
    if(m_test_data_source==NULL) throw Test_System_Exception("test_data_source==NULL");
 
   if(m_test_data_source->exists_entry(id)) 
	return m_test_data_source->get_entry(id);

    ::std::cout << "MISSING ENTRY: ID='" << id << "'" << "proceed ?" << ::std::endl;
    char c;
    ::std::cin >> c;
    if(c=='Y' || c=='y') {
	::std::string initial;
	::std::cin >> initial;
	m_test_data_source->set_entry(id,initial);
	return m_test_data_source->get_entry(id);
    }
    else 
	throw Test_Exception("Entry with ID: "+id+" does not exist");
}

bool Stdio_Interactive_Test_Data_Adaptor::compare(::std::string const & id,::std::string const & data)
{
    if(m_test_data_source==NULL) throw Test_System_Exception("test_data_source==NULL");

    if(!m_test_data_source->exists_entry(id)) {
	::std::cout << "MISSING ENTRY: ID='" << id << "'" << "proceed ?\n"
		    << data
		    << ::std::endl;
	char c;
	::std::cin >> c;
	if(c=='Y' || c=='y') {
	    m_test_data_source->set_entry(id,data);
	    return true;
	}
	else 
	    throw Test_Exception("Entry with ID: "+id+" does not exist");
    }
    else {
	::std::string const & original(get(id));
	if(original==data) 
	    return true;
	else {
	    ::std::cout << "MISSMATCHING ENTRY: ID='" << id << "'" << "proceed ?\n"
			<< original 
			<< "\n---------------------------------------------------------\n"
			<< data << ::std::endl;
	    char c;
	    ::std::cin >> c;
	    if(c=='Y' || c=='y') {
		m_test_data_source->set_entry(id,data);
		return true;
	    }
	    return false;
	}
    }
	
}


UNITTEST_NAMESPACE_END;
DIAGNOSTICS_NAMESPACE_END;


// vim:ts=4:sw=4
