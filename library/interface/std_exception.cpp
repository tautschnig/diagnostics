/**
 * @file "library/interface/std_exception.cpp"
 *
 * $Id: std_exception.cpp,v 1.4 2003/08/03 18:56:14 christian Exp $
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
