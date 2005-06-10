/*
 * Diagnostics - A Framework for Program Monitoring and Diagnostics
 * Copyright (C) 2002-2005 Christian Schallhart
 *
 * For permission to use, modify, copy, or distribute this software,
 * contact the author (christian@schallhart.net). 
 */

/**
 * @file library/interface/unittest/test_system/test_data_source.ts.cpp
 *
 * @brief [LEVEL: alpha] Implementation of the compliance test for
 * @ref diagnostics::unittest::Test_Data_Source
 *
 * $Id: test_data_source.ts.cpp,v 1.4 2005/06/10 13:39:57 schallha Exp $
 * 
 * @author Christian Schallhart
 */

#include <diagnostics/unittest/test_system/test_data_source.ts.hpp>

#include <diagnostics/unittest/test_system/test_data_source.hpp>

#include <diagnostics/unittest.hpp>

DIAGNOSTICS_NAMESPACE_BEGIN;
UNITTEST_NAMESPACE_BEGIN;
TEST_NAMESPACE_BEGIN;


Test_Data_Source_Compliance::Test_Data_Source_Compliance(Test_Data_Source * const source_init,
							 Test_Data_Source * const source)
    : m_source_init(source_init),
      m_source(source)
{
}


Test_Data_Source_Compliance::Test_Data_Source_Compliance(Self const & other)
    : m_source_init(other.m_source_init),
      m_source(other.m_source)
{
}

Test_Data_Source_Compliance & Test_Data_Source_Compliance::operator=(Self const & other)
{
    m_source_init=other.m_source_init;
    m_source=other.m_source;
    return *this;
}


void Test_Data_Source_Compliance::operator()(Test_Data & test_data) const
{
    ////////////////////////////////////////////////////////////////////////////////
    // uninitialized
    TEST_ASSERT(Test_Exception,m_source->is_initialized()==false);

    TEST_THROWING_BLOCK_ENTER;
    m_source->exists_entry("x");
    TEST_THROWING_BLOCK_EXIT(Test_System_Exception);

    TEST_THROWING_BLOCK_ENTER;
    m_source->get_entry("x");
    TEST_THROWING_BLOCK_EXIT(Test_System_Exception);
    
    TEST_THROWING_BLOCK_ENTER;
    m_source->set_entry("x","y");
    TEST_THROWING_BLOCK_EXIT(Test_System_Exception);

    ////////////////////////////////////////////////////////////////////////////////
    // initilized

    TEST_ASSERT(Test_Exception,m_source_init->is_initialized()==true);

    TEST_ASSERT(Test_Exception,m_source_init->exists_entry("x")==false);
    
    TEST_THROWING_BLOCK_ENTER;
    m_source_init->get_entry("x");
    TEST_THROWING_BLOCK_EXIT(Test_System_Exception);

    // set now
    m_source_init->set_entry("x","y");
    TEST_ASSERT(Test_Exception,m_source_init->get_entry("x")=="y");
    TEST_THROWING_BLOCK_ENTER;
    m_source_init->get_entry("x1");
    TEST_THROWING_BLOCK_EXIT(Test_System_Exception);

    // set another one
    m_source_init->set_entry("x1","y1");
    TEST_ASSERT(Test_Exception,m_source_init->get_entry("x")=="y");
    TEST_ASSERT(Test_Exception,m_source_init->get_entry("x1")=="y1");
    TEST_THROWING_BLOCK_ENTER;
    m_source_init->get_entry("x2");
    TEST_THROWING_BLOCK_EXIT(Test_System_Exception);

    // overwrite
    m_source_init->set_entry("x","Y");
    TEST_ASSERT(Test_Exception,m_source_init->get_entry("x")=="Y");
    TEST_ASSERT(Test_Exception,m_source_init->get_entry("x1")=="y1");
    TEST_THROWING_BLOCK_ENTER;
    m_source_init->get_entry("x2");
    TEST_THROWING_BLOCK_EXIT(Test_System_Exception);
}


TEST_NAMESPACE_END;
UNITTEST_NAMESPACE_END;
DIAGNOSTICS_NAMESPACE_END;
