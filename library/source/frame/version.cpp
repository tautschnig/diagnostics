/**
 * @file
 * $Id: version.cpp,v 1.4 2003/04/22 19:57:31 christian Exp $
 *
 * @author Christian Schallhart
 *
 * @brief Base Exception
 */

#include <diagnostics/frame/version.hpp>

DIAGNOSTICS_NAMESPACE_BEGIN;

char const * diagnostics_library_version(bool const cvs_version)
{
    if(cvs_version)
	return "$Id: version.cpp,v 1.4 2003/04/22 19:57:31 christian Exp $";
    else
	return "0.0.0";
}

DIAGNOSTICS_NAMESPACE_END;
