/**
 * @file
 * $Id: version.hpp,v 1.2 2003/04/22 19:57:19 christian Exp $
 *
 * @author Christian Schallhart
 *
 * @brief Base Exception
 */
#ifndef DIAGNOSTICS__FRAME__VERSION_HPP__INCLUDE_GUARD
#define DIAGNOSTICS__FRAME__VERSION_HPP__INCLUDE_GUARD

#include <diagnostics/frame/namespace.hpp>

DIAGNOSTICS_NAMESPACE_BEGIN;

/**
 * @brief returns the underlying version of the diagnostic library. 
 * 
 * @param cvs_version determines which versioning is used:
 * cvs_version==true  gives the cvs-Id of version.cpp. 
 * cvs_version==false gives the overall library version.
 */
char const * diagnostics_library_version(bool const cvs_version=false);

DIAGNOSTICS_NAMESPACE_END;

#endif
