/**
 * @file
 * $Id: std_exception.cpp,v 1.3 2003/03/16 02:43:07 christian Exp $
 *
 * @author Christian Schallhart
 *
 * @brief Implementation of Std_Exception
 */


#include <diagnostics/std_exception.hpp>

DIAGNOSTICS_NAMESPACE_BEGIN;

Std_Exception::~Std_Exception()
    throw()
{
}

::std::string const & Std_Exception::what() const
    throw()
{
    return m_what;
}



DIAGNOSTICS_NAMESPACE_END;
