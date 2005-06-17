/*
 * Diagnostics - A Framework for Program Monitoring and Diagnostics
 * Copyright (C) 2002-2005 Christian Schallhart
 *
 * For permission to use, modify, copy, or distribute this software,
 * contact the author (christian@schallhart.net). 
 */

/**
 * @file library/interface/unittest/test_system/interactive_test_data_adaptor.cpp
 *
 * @brief [LEVEL: init] implementation of @ref
 * diagnostics::unittest::Interactive_Test_Data_Adaptor class
 *
 * $Id: interactive_test_data_adaptor.cpp,v 1.2 2005/06/17 01:02:11 schallha Exp $
 * 
 * @author Christian Schallhart
 */

#include <diagnostics/unittest/test_system/interactive_test_data_adaptor.hpp>

#include <diagnostics/unittest/test_system/test_data_source.hpp>
#include <diagnostics/unittest/test_exception.hpp>

#include <iostream>

DIAGNOSTICS_NAMESPACE_BEGIN;
UNITTEST_NAMESPACE_BEGIN;

Interactive_Test_Data_Adaptor::~Interactive_Test_Data_Adaptor()
{
}


Interactive_Test_Data_Adaptor::Interactive_Test_Data_Adaptor(Interactive_Test_Data_Adaptor_Interaction & interaction) 
    : m_interaction(&interaction),
	  m_test_data_source(NULL)
{
}


Test_Data_Source* Interactive_Test_Data_Adaptor::backend() const
{
    return m_test_data_source;
}


void Interactive_Test_Data_Adaptor::attach(Test_Data_Source * const test_data_source)
{
    if(test_data_source==NULL) throw Test_System_Exception("test_data_source==NULL");
    m_test_data_source=test_data_source;
}

    
::std::string const & Interactive_Test_Data_Adaptor::get(::std::string const & id) const 
{
    if(m_test_data_source==NULL) throw Test_System_Exception("test_data_source==NULL");
 
	if(m_test_data_source->exists_entry(id)) 
		return m_test_data_source->get_entry(id);

	::std::string initial;
	if(m_interaction->missing_test_data(id,initial)){
		m_test_data_source->set_entry(id,initial);
		return m_test_data_source->get_entry(id);
	}
	
	throw Test_Exception("Entry with ID: "+id+" does not exist");
}

bool Interactive_Test_Data_Adaptor::compare(::std::string const & id,::std::string const & data)
{
    if(m_test_data_source==NULL) throw Test_System_Exception("test_data_source==NULL");

	::std::string new_data(data);

    if(!m_test_data_source->exists_entry(id)) {
		if(m_interaction->missing_test_data(id,new_data)){
			m_test_data_source->set_entry(id,new_data);
			return true;
		}
		throw Test_Exception("Entry with ID: "+id+" does not exist");
    }
    else {
		::std::string const & original(get(id));
		if(original==data) 
			return true;
		else {
			if(m_interaction->mismatching_test_data(id,original,new_data)){
				m_test_data_source->set_entry(id,new_data);
				return true;
			}
			return false;
		}
    }
}


Interactive_Test_Data_Adaptor_Interaction::~Interactive_Test_Data_Adaptor_Interaction()
{
}


UNITTEST_NAMESPACE_END;
DIAGNOSTICS_NAMESPACE_END;


