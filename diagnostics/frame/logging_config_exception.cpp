/*
 * Diagnostics - A Framework for Program Monitoring and Diagnostics
 * Copyright (C) 2002-2005 Christian Schallhart
 *
 * For permission to use, modify, copy, or distribute this software,
 * contact the author (christian@schallhart.net). 
 */

/**
 * @file diagnostics/frame/logging_config_exception.cpp
 * $Id: logging_config_exception.cpp,v 1.6 2005/06/23 09:54:19 esdentem Exp $
 *
 * @author Christian Schallhart
 *
 * @brief [LEVEL: beta] Implementation of @ref diagnostics::Logging_Config_Exception
 */

#include <diagnostics/frame/logging_config_exception.hpp>

DIAGNOSTICS_NAMESPACE_BEGIN;

Logging_Config_Exception::Logging_Config_Exception(::std::string const & what) 
	: Super(what)
{
}

Logging_Config_Exception::Logging_Config_Exception(Self const & other) 
	: Super(other)
{
}



Logging_Config_Exception::~Logging_Config_Exception() DIAGNOSTICS_EXCEPTIONS_THROW_DECL
{
}


char const * Logging_Config_Exception::name() const 
{
    return "Logging_Config_Exception";
}

DIAGNOSTICS_NAMESPACE_END;

// vim:ts=4:sw=4
