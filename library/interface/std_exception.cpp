/**
 * @file "library/interface/std_exception.cpp"
 *
 * $Id: std_exception.cpp,v 1.3 2003/08/03 18:25:42 christian Exp $
 *
 * @author Christian Schallhart
 *
 * @brief [LEVEL: alpha] Implementation of @ref diagnostics::Std_Exception
 */


#include <diagnostics/std_exception.hpp>

DIAGNOSTICS_NAMESPACE_BEGIN;

Std_Exception::~Std_Exception()
{
}

char const * Std_Exception::what() const
{
    return m_what.c_str();
}


DIAGNOSTICS_NAMESPACE_END;
