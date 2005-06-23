/*
 * Diagnostics - A Framework for Program Monitoring and Diagnostics
 * Copyright (C) 2002-2005 Christian Schallhart
 *
 * For permission to use, modify, copy, or distribute this software,
 * contact the author (christian@schallhart.net). 
 */

/**
 * @file library/interface/unittest/test_system/test_logger_wrapper.cpp
 *
 * @brief [LEVEL: alpha] Implementation of @ref
 * diagnostics::unittest::Test_Logger_Wrapper Class
 *
 * $Id: test_logger_wrapper.cpp,v 1.5 2005/06/23 09:54:27 esdentem Exp $
 * 
 * @author Christian Schallhart
 */

#include <diagnostics/unittest/test_system/test_logger_wrapper.hpp>

#include <diagnostics/unittest/test_system/internal_code_guard.hpp>
#include <diagnostics/unittest/test_exception.hpp>

// for DIAGNOSTICS_PANIC_LOG
#include <diagnostics/frame/logging_facility.hpp>

DIAGNOSTICS_NAMESPACE_BEGIN;
UNITTEST_NAMESPACE_BEGIN;

Test_Logger_Wrapper::Test_Logger_Wrapper()
    : m_backend(NULL)
{
}

Test_Logger_Wrapper::~Test_Logger_Wrapper()
{
}

void Test_Logger_Wrapper::attach(Logger * const backend) 
{
    if(backend==NULL) throw Test_System_Exception("backend==NULL");
    m_backend=backend;
}


void Test_Logger_Wrapper::log(Record const & record)
{
    DIAGNOSTICS_UNITTEST_INTERNAL_CODE_ENTER;
    if(m_backend!=NULL)
	m_backend->log(record);
    else 
	DIAGNOSTICS_PANIC_LOG("backend==NULL in Test_Logger_Wrapper::log");
    DIAGNOSTICS_UNITTEST_INTERNAL_CODE_EXIT;
}

void Test_Logger_Wrapper::close()
{
    DIAGNOSTICS_UNITTEST_INTERNAL_CODE_ENTER;
    if(m_backend!=NULL)
	m_backend->close();
    else 
	DIAGNOSTICS_PANIC_LOG("backend==NULL in Test_Logger_Wrapper::close()");
    DIAGNOSTICS_UNITTEST_INTERNAL_CODE_EXIT;
}


UNITTEST_NAMESPACE_END;
DIAGNOSTICS_NAMESPACE_END;
// vim:ts=4:sw=4
