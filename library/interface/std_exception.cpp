/*
 * Diagnostics - A Framework for Program Monitoring and Diagnostics
 * Copyright (C) 2002-2005 Christian Schallhart
 *
 * For permission to use, modify, copy, or distribute this software,
 * contact the author (christian@schallhart.net). 
 */

/**
 * @file "library/interface/std_exception.cpp"
 *
 * $Id: std_exception.cpp,v 1.5 2005/06/10 13:39:58 schallha Exp $
 *
 * @author Christian Schallhart
 *
 * @brief [LEVEL: alpha] Implementation of @ref diagnostics::Std_Exception
 */


#include <diagnostics/std_exception.hpp>

DIAGNOSTICS_NAMESPACE_BEGIN;

Std_Exception::~Std_Exception() DIAGNOSTICS_EXCEPTIONS_THROW_DECL
{
}

char const * Std_Exception::what() const DIAGNOSTICS_EXCEPTIONS_THROW_DECL
{
    return m_what.c_str();
}


DIAGNOSTICS_NAMESPACE_END;
