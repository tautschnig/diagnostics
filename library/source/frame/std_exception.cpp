/**
 * @file
 * $Id: std_exception.cpp,v 1.4 2003/03/18 00:11:06 christian Exp $
 *
 * @author Christian Schallhart
 *
 * @brief Implementation of Std_Exception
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
