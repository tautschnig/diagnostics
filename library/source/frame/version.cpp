/**
 * @file
 * $Id: version.cpp,v 1.3 2003/04/21 00:14:04 christian Exp $
 *
 * @author Christian Schallhart
 *
 * @brief Base Exception
 */

#include <diagnostics/frame/version.hpp>

char const * diagnostics_version(bool const cvs_version)
{
    if(cvs_version)
	return "$Id: version.cpp,v 1.3 2003/04/21 00:14:04 christian Exp $";
    else
	return "0.0.0";
}

