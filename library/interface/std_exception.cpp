/**
 * @file "library/interface/std_exception.cpp"
 *
 * $Id: std_exception.cpp,v 1.2 2003/07/28 19:28:47 christian Exp $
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

::std::string const & Std_Exception::what() const
{
    return m_what;
}



DIAGNOSTICS_NAMESPACE_END;
