/**
 * @file "library/interface/frame/logging_config_exception.cpp"
 * $Id: logging_config_exception.cpp,v 1.1 2003/04/26 12:48:27 christian Exp $
 *
 * @author Christian Schallhart
 *
 * @brief [LEVEL: alpha] Implementation of @ref Logging_Config_Exception
 */

#include <diagnostics/frame/logging_config_exception.hpp>

DIAGNOSTICS_NAMESPACE_BEGIN;

char const * Logging_Config_Exception::name() const 
{
    return "Logging_Config_Exception";
}

DIAGNOSTICS_NAMESPACE_END;
