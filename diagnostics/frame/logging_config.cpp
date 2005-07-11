/*
 * Diagnostics - A Framework for Program Monitoring and Diagnostics
 * Copyright (C) 2002-2005 Christian Schallhart
 *
 * For permission to use, modify, copy, or distribute this software,
 * contact the author (christian@schallhart.net). 
 */

/**
 * @file diagnostics/frame/logging_config.cpp
 *
 * $Id: logging_config.cpp,v 1.6 2005/06/23 09:54:19 esdentem Exp $
 *
 * @author Christian Schallhart
 *
 * @brief [LEVEL: beta] Implementation of @ref diagnostics::Logging_Config
 */

#include <diagnostics/frame/logging_config.hpp>

#include <diagnostics/frame/logging_config_exception.hpp>

#include <diagnostics/frame/logging_implementation.hpp>
#include <diagnostics/frame/logging_mutex.hpp>

DIAGNOSTICS_NAMESPACE_BEGIN;

void Logging_Config::register_logger(Logger * const logger)
{
    DIAGNOSTICS_LOGGING_FACILITY_LOCK_GUARD(guard);
    if(DIAGNOSTICS_LOGGING_FACILITY_LOCK_IS_NESTED(guard))
		throw Logging_Config_Exception("Recursive Lock: in Logging_Config::register_logger");
    INTERNAL_NAMESPACE::Logging_Implementation::instance()->register_logger(logger);
}



void Logging_Config::unregister_logger(Logger * const logger)
{
    DIAGNOSTICS_LOGGING_FACILITY_LOCK_GUARD(guard);
    if(DIAGNOSTICS_LOGGING_FACILITY_LOCK_IS_NESTED(guard))
		throw Logging_Config_Exception("Recursive Lock: in Logging_Config::unregister_logger");
    INTERNAL_NAMESPACE::Logging_Implementation::instance()->unregister_logger(logger);
}


void Logging_Config::init()
{
    DIAGNOSTICS_LOGGING_FACILITY_LOCK_GUARD(guard);
    if(DIAGNOSTICS_LOGGING_FACILITY_LOCK_IS_NESTED(guard))
		throw Logging_Config_Exception("Recursive Lock: in Logging_Config::init");
    INTERNAL_NAMESPACE::Logging_Implementation::instance();
}


DIAGNOSTICS_NAMESPACE_END;

// vim:ts=4:sw=4
