/**
 * @file library/interface/frame/version.cpp
 *
 * @brief [LEVEL: alpha] Implementation of @ref diagnostics_library_version
 *
 * $Id: version.cpp,v 1.1 2003/04/26 12:48:27 christian Exp $
 *
 * @author Christian Schallhart
 */

#include <diagnostics/frame/version.hpp>

DIAGNOSTICS_NAMESPACE_BEGIN;

char const * diagnostics_library_version(bool const cvs_version)
{
    if(cvs_version)
	return "$Id: version.cpp,v 1.1 2003/04/26 12:48:27 christian Exp $";
    else
	return "0.0.0";
}

DIAGNOSTICS_NAMESPACE_END;
