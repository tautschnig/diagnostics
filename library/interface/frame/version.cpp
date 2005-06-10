/*
 * Diagnostics - A Framework for Program Monitoring and Diagnostics
 * Copyright (C) 2002-2005 Christian Schallhart
 *
 * For permission to use, modify, copy, or distribute this software,
 * contact the author (christian@schallhart.net). 
 */

/**
 * @file "library/interface/frame/version.cpp"
 *
 * @brief [LEVEL: alpha] Implementation of @ref
 * diagnostics::diagnostics_library_version
 *
 * $Id: version.cpp,v 1.4 2005/06/10 13:39:57 schallha Exp $
 *
 * @author Christian Schallhart
 */

#include <diagnostics/frame/version.hpp>

DIAGNOSTICS_NAMESPACE_BEGIN;

char const * diagnostics_library_version(bool const cvs_version)
{
    if(cvs_version)
	return "$Id: version.cpp,v 1.4 2005/06/10 13:39:57 schallha Exp $";
    else
	return "0.0.0";
}

DIAGNOSTICS_NAMESPACE_END;
