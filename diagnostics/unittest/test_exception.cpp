/*
 * Diagnostics - A Framework for Program Monitoring and Diagnostics
 * Copyright (C) 2002-2005 Christian Schallhart
 *
 * For permission to use, modify, copy, or distribute this software,
 * contact the author (christian@schallhart.net). 
 */

/**
 * @file library/interface/unittest/test_exception.cpp
 *
 * @brief [LEVEL: alpha] implementation of @ref
 * diagnostics::unittest::Test_Exception and @ref
 * diagnostics::unittest::Test_System_Exception classes
 *
 * $Id: test_exception.cpp,v 1.8 2005/06/23 09:54:24 esdentem Exp $
 * 
 * @author Christian Schallhart
 */

#include <diagnostics/unittest/test_exception.hpp>

DIAGNOSTICS_NAMESPACE_BEGIN;
UNITTEST_NAMESPACE_BEGIN;

Test_Exception::~Test_Exception() DIAGNOSTICS_EXCEPTIONS_THROW_DECL
{
}

Test_System_Exception::~Test_System_Exception() DIAGNOSTICS_EXCEPTIONS_THROW_DECL
{
}

char const * Test_Exception::name() const
{
    return "Test_Exception";
}


char const * Test_System_Exception::name() const
{
    return "Test_System_Exception";
}


UNITTEST_NAMESPACE_END;
DIAGNOSTICS_NAMESPACE_END;
// vim:ts=4:sw=4
