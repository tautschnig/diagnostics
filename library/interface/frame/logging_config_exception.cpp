/**
 * @file "library/interface/frame/logging_config_exception.cpp"
 * $Id: logging_config_exception.cpp,v 1.2 2003/05/16 12:05:40 christian Exp $
 *
 * @author Christian Schallhart
 *
 * @brief [LEVEL: alpha] Implementation of @ref Logging_Config_Exception
 */

#include <diagnostics/frame/logging_config_exception.hpp>

DIAGNOSTICS_NAMESPACE_BEGIN;

Logging_Config_Exception::~Logging_Config_Exception()
{
}


char const * Logging_Config_Exception::name() const 
{
    return "Logging_Config_Exception";
}

DIAGNOSTICS_NAMESPACE_END;
