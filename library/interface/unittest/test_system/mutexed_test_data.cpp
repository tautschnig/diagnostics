/*
 * Diagnostics - A Framework for Program Monitoring and Diagnostics
 * Copyright (C) 2002-2005 Christian Schallhart
 *
 * For permission to use, modify, copy, or distribute this software,
 * contact the author (christian@schallhart.net). 
 */

/**
 * @file library/interface/unittest/test_system/mutexed_test_data.cpp
 *
 * @brief [LEVEL: alpha] implementation of @ref
 * diagnostics::unittest::Mutexed_Test_Data class
 *
 * $Id: mutexed_test_data.cpp,v 1.6 2005/06/23 09:54:26 esdentem Exp $
 * 
 * @author Christian Schallhart
 */
#include <diagnostics/unittest/test_system/mutexed_test_data.hpp>

#include <diagnostics/unittest/test_exception.hpp>

#include <diagnostics/unittest/test_system/internal_code_guard.hpp>
#include "library/source/frame/logging_mutex.hpp"

DIAGNOSTICS_NAMESPACE_BEGIN;
UNITTEST_NAMESPACE_BEGIN;

Mutexed_Test_Data::~Mutexed_Test_Data()
{
}


Mutexed_Test_Data::Mutexed_Test_Data() :
    m_backend(NULL)
{
}


void Mutexed_Test_Data::attach(Test_Data * const backend) 
{
    if(backend==NULL) throw Test_System_Exception("backend==NULL");
    m_backend=backend;
}


::std::string const & Mutexed_Test_Data::get(::std::string const & id) const 
{
    DIAGNOSTICS_LOGGING_FACILITY_LOCK_GUARD(lock_guard);
    DIAGNOSTICS_UNITTEST_INTERNAL_CODE_ENTER;
    if(m_backend==NULL) throw Test_System_Exception("backend==NULL");
    return m_backend->get(id);
    DIAGNOSTICS_UNITTEST_INTERNAL_CODE_EXIT;
}

bool Mutexed_Test_Data::compare(::std::string const & id,::std::string const & data) const
{
    DIAGNOSTICS_LOGGING_FACILITY_LOCK_GUARD(lock_guard);
    DIAGNOSTICS_UNITTEST_INTERNAL_CODE_ENTER;
    if(m_backend==NULL) throw Test_System_Exception("backend==NULL");
    return m_backend->compare(id,data);
    DIAGNOSTICS_UNITTEST_INTERNAL_CODE_EXIT;
}



UNITTEST_NAMESPACE_END;
DIAGNOSTICS_NAMESPACE_END;

// vim:ts=4:sw=4
