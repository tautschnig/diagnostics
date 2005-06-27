/*
 * Diagnostics - A Framework for Program Monitoring and Diagnostics
 * Copyright (C) 2002-2005 Christian Schallhart
 *
 * For permission to use, modify, copy, or distribute this software,
 * contact the author (christian@schallhart.net). 
 */

/**
 * @file library/interface/unittest/test_system/filter_test_data.cpp
 * @brief [LEVEL: alpha] implementation of @ref diagnostics::unittest::Filter_Test_Data class
 *
 * $Id: filter_test_data.cpp,v 1.9 2005/06/23 09:54:25 esdentem Exp $
 * 
 * @author Christian Schallhart
 */
#include <diagnostics/unittest/test_system/filter_test_data.hpp>

#include <diagnostics/unittest/test_exception.hpp>

DIAGNOSTICS_NAMESPACE_BEGIN;
UNITTEST_NAMESPACE_BEGIN;

Filter_Test_Data::~Filter_Test_Data()
{
}


Filter_Test_Data::Filter_Test_Data() :
    m_prefix(""),
    m_backend(NULL)
{
}


void Filter_Test_Data::attach(::std::string const & prefix, Test_Data * const test_data) 
{
    if(test_data==NULL) throw Test_System_Exception("test_data_source==NULL");
    m_prefix=prefix;
    m_backend=test_data;
}


::std::string const & Filter_Test_Data::get(::std::string const & id) const 
{
    if(m_backend==NULL) throw Test_System_Exception("test_data_source==NULL");
    return m_backend->get(m_prefix+id);
}

bool Filter_Test_Data::compare(::std::string const & id,::std::string const & data) const
{
    if(m_backend==NULL) throw Test_System_Exception("test_data_source==NULL");
    return m_backend->compare(m_prefix+id,data);
}



UNITTEST_NAMESPACE_END;
DIAGNOSTICS_NAMESPACE_END;

// vim:ts=4:sw=4
