/**
 * @file "library/interface/std_exception.cpp"
 *
 * $Id: std_exception.cpp,v 1.1 2003/04/26 12:48:25 christian Exp $
 *
 * @author Christian Schallhart
 *
 * @brief [LEVEL: alpha] Implementation of @ref Std_Exception
 */


#include <diagnostics/std_exception.hpp>

DIAGNOSTICS_NAMESPACE_BEGIN;

Std_Exception::~Std_Exception()
{
}

::std::string const & Std_Exception::what() const
{
    return m_what;
}



DIAGNOSTICS_NAMESPACE_END;
