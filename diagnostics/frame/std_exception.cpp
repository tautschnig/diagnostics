/*
 * Diagnostics - A Framework for Program Monitoring and Diagnostics
 * Copyright (C) 2002-2005 Christian Schallhart
 *
 * For permission to use, modify, copy, or distribute this software,
 * contact the author (christian@schallhart.net). 
 */

/**
 * @file diagnostics/frame/std_exception.cpp
 *
 * $Id: std_exception.cpp,v 1.6 2005/06/23 09:54:18 esdentem Exp $
 *
 * @author Christian Schallhart
 *
 * @brief [LEVEL: beta] Implementation of @ref diagnostics::Std_Exception
 */


#include <diagnostics/frame/std_exception.hpp>

DIAGNOSTICS_NAMESPACE_BEGIN;

Std_Exception::Std_Exception() 
{
}

Std_Exception::Std_Exception(::std::string const & what) 
	: m_what(what) 
{
}

Std_Exception::Std_Exception(Std_Exception const & other)
	: m_what(other.m_what)
{
}


Std_Exception::~Std_Exception() DIAGNOSTICS_EXCEPTIONS_THROW_DECL
{
}

char const * Std_Exception::what() const DIAGNOSTICS_EXCEPTIONS_THROW_DECL
{
    return m_what.c_str();
}


DIAGNOSTICS_NAMESPACE_END;

// vim:ts=4:sw=4
