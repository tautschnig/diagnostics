/*
 * Diagnostics - A Framework for Program Monitoring and Diagnostics
 * Copyright (C) 2002-2005 Christian Schallhart
 *
 * For permission to use, modify, copy, or distribute this software,
 * contact the author (christian@schallhart.net). 
 */

/**
 * @file library/interface/unittest/test_system/read_only_test_data_adaptor.cpp
 *
 * @brief [LEVEL: alpha] implementation of @ref
 * diagnostics::unittest::Read_Only_Test_Data_Adaptor class
 *
 * $Id: read_only_test_data_adaptor.cpp,v 1.2 2005/06/23 09:54:31 esdentem Exp $
 * 
 * @author Christian Schallhart
 */

#include <diagnostics/unittest/test_system/read_only_test_data_adaptor.hpp>

#include <diagnostics/unittest/test_exception.hpp>
#include <diagnostics/unittest/test_system/test_data_source.hpp>

DIAGNOSTICS_NAMESPACE_BEGIN;
UNITTEST_NAMESPACE_BEGIN;

Read_Only_Test_Data_Adaptor::~Read_Only_Test_Data_Adaptor()
{
}


Read_Only_Test_Data_Adaptor::Read_Only_Test_Data_Adaptor() 
    : m_backend(NULL)
{
}


void Read_Only_Test_Data_Adaptor::attach(Test_Data_Source * const test_data_source)
{
    if(test_data_source==NULL) throw Test_System_Exception("test_data_source==NULL");
    m_backend=test_data_source;
}

Test_Data_Source* Read_Only_Test_Data_Adaptor::backend() const
{
    return m_backend;
}

    
::std::string const & Read_Only_Test_Data_Adaptor::get(::std::string const & id) const 
{
    if(m_backend==NULL) throw Test_System_Exception("test_data_source==NULL");

    if(!m_backend->exists_entry(id))
	throw Test_Exception("entry of id '" + id + "' does not exist");

    return m_backend->get_entry(id);
}

bool Read_Only_Test_Data_Adaptor::compare(::std::string const & id,::std::string const & data)
{
    if(m_backend==NULL) throw Test_System_Exception("test_data_source==NULL");

    if(!m_backend->exists_entry(id))
	throw Test_Exception("entry of id '" + id + "' does not exist");

    ::std::string const & original(m_backend->get_entry(id));
    return original==data;
}


UNITTEST_NAMESPACE_END;
DIAGNOSTICS_NAMESPACE_END;


// vim:ts=4:sw=4
