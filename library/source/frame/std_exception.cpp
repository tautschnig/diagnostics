/**
 * @file "library/source/frame/std_exception.cpp"
 *
 * $Id: std_exception.cpp,v 1.5 2003/04/23 20:58:25 christian Exp $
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
