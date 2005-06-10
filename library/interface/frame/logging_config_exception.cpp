/*
 * Diagnostics - A Framework for Program Monitoring and Diagnostics
 * Copyright (C) 2002-2005 Christian Schallhart
 *
 * For permission to use, modify, copy, or distribute this software,
 * contact the author (christian@schallhart.net). 
 */

/**
 * @file "library/interface/frame/logging_config_exception.cpp"
 * $Id: logging_config_exception.cpp,v 1.5 2005/06/10 13:39:58 schallha Exp $
 *
 * @author Christian Schallhart
 *
 * @brief [LEVEL: alpha] Implementation of @ref diagnostics::Logging_Config_Exception
 */

#include <diagnostics/frame/logging_config_exception.hpp>

DIAGNOSTICS_NAMESPACE_BEGIN;

Logging_Config_Exception::~Logging_Config_Exception() DIAGNOSTICS_EXCEPTIONS_THROW_DECL
{
}


char const * Logging_Config_Exception::name() const 
{
    return "Logging_Config_Exception";
}

DIAGNOSTICS_NAMESPACE_END;
