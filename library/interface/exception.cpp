/**
 * @file "library/interface/exception.cpp"
 *
 * $Id: exception.cpp,v 1.3 2003/08/03 18:56:12 christian Exp $
 *
 * @author Christian Schallhart
 *
 * @brief [LEVEL: alpha] Implementation of @ref diagnostics::Exception
 */

#include <diagnostics/exception.hpp>

DIAGNOSTICS_NAMESPACE_BEGIN;

Exception::~Exception() DIAGNOSTICS_EXCEPTIONS_THROW_DECL
{
}


DIAGNOSTICS_NAMESPACE_END;
