/**
 * @file "library/source/frame/logging_config.hpp"
 * $Id: logging_config.cpp,v 1.1 2003/04/23 20:58:25 christian Exp $
 *
 * @author Christian Schallhart
 *
 * @brief [LEVEL: alpha] Implementation of @ref Logging_Config and
 * @ref Logging_Config_Exception
 */

#include <diagnostics/frame/logging_config.hpp>

#include "library/source/frame/logging_implementation.hpp"
#include "library/source/frame/logging_mutex.hpp"

DIAGNOSTICS_NAMESPACE_BEGIN;

char const * Logging_Config_Exception::name() const 
{
    return "Logging_Config_Exception";
}


void Logging_Config::register_logger(Logger * const logger)
{
    DIAGNOSTICS_LOGGING_FACILITY_LOCK_GUARD;
    if(DIAGNOSTICS_LOGGING_FACILITY_LOCK_IS_NESTED)
	throw Logging_Config_Exception("Recursive Lock: in Logging_Config::register_logger");

    // Aborts if instance fails (precisely, the internal cstr).
    // Throws Logging_Config_Exception if the logger is not registered.
    // If the logger throws, the exception is going through and is, indeed, unexpected. 
    INTERNAL_NAMESPACE::Logging_Implementation::instance()->register_logger(logger);
}



void Logging_Config::unregister_logger(Logger * const logger)
{
    DIAGNOSTICS_LOGGING_FACILITY_LOCK_GUARD;
    if(DIAGNOSTICS_LOGGING_FACILITY_LOCK_IS_NESTED)
	throw Logging_Config_Exception("Recursive Lock: in Logging_Config::unregister_logger");

    // Aborts if instance fails (precisely, the internal cstr).
    // Throws Logging_Config_Exception if the logger is not registered.
    // If the logger throws, the exception is going through and is, indeed, unexpected. 
    INTERNAL_NAMESPACE::Logging_Implementation::instance()->unregister_logger(logger);
}


void Logging_Config::init()
{
    DIAGNOSTICS_LOGGING_FACILITY_LOCK_GUARD;
    if(DIAGNOSTICS_LOGGING_FACILITY_LOCK_IS_NESTED)
	throw Logging_Config_Exception("Recursive Lock: in Logging_Config::init");

    // Aborts if instance fails (precisely, the internal cstr).
    INTERNAL_NAMESPACE::Logging_Implementation::instance();
}


DIAGNOSTICS_NAMESPACE_END;
