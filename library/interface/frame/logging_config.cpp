/*
 * Diagnostics - A Framework for Program Monitoring and Diagnostics
 * Copyright (C) 2002-2005 Christian Schallhart
 *
 * For permission to use, modify, copy, or distribute this software,
 * contact the author (christian@schallhart.net). 
 */

/**
 * @file "library/interface/frame/logging_config.cpp"
 * $Id: logging_config.cpp,v 1.6 2005/06/23 09:54:19 esdentem Exp $
 *
 * @author Christian Schallhart
 *
 * @brief [LEVEL: alpha] Implementation of @ref diagnostics::Logging_Config
 */

#include <diagnostics/frame/logging_config.hpp>

#include <diagnostics/frame/logging_config_exception.hpp>

#include "library/source/frame/logging_implementation.hpp"
#include "library/source/frame/logging_mutex.hpp"

DIAGNOSTICS_NAMESPACE_BEGIN;

void Logging_Config::register_logger(Logger * const logger)
{
    DIAGNOSTICS_LOGGING_FACILITY_LOCK_GUARD(guard);
    if(DIAGNOSTICS_LOGGING_FACILITY_LOCK_IS_NESTED(guard))
	throw Logging_Config_Exception("Recursive Lock: in Logging_Config::register_logger");

    // Aborts if instance fails (precisely, the internal cstr).
    // Throws Logging_Config_Exception if the logger is already registered.
    // If the logger throws, the exception is going through and is, indeed, unexpected. 
    INTERNAL_NAMESPACE::Logging_Implementation::instance()->register_logger(logger);
}



void Logging_Config::unregister_logger(Logger * const logger)
{
    DIAGNOSTICS_LOGGING_FACILITY_LOCK_GUARD(guard);
    if(DIAGNOSTICS_LOGGING_FACILITY_LOCK_IS_NESTED(guard))
	throw Logging_Config_Exception("Recursive Lock: in Logging_Config::unregister_logger");

    // Aborts if instance fails (precisely, the internal cstr).
    // Throws Logging_Config_Exception if the logger is not registered.
    // If the logger throws, the exception is going through and is, indeed, unexpected. 
    INTERNAL_NAMESPACE::Logging_Implementation::instance()->unregister_logger(logger);
}


void Logging_Config::init()
{
    DIAGNOSTICS_LOGGING_FACILITY_LOCK_GUARD(guard);
    if(DIAGNOSTICS_LOGGING_FACILITY_LOCK_IS_NESTED(guard))
	throw Logging_Config_Exception("Recursive Lock: in Logging_Config::init");

    // Aborts if instance fails (precisely, the internal cstr).
    INTERNAL_NAMESPACE::Logging_Implementation::instance();
}


DIAGNOSTICS_NAMESPACE_END;

// vim:ts=4:sw=4
