/**
 * @file diagnostics/frame/version.hpp
 *
 * @brief [LEVEL: alpha] @ref diagnostics::diagnostics_library_version
 *
 * $Id: version.hpp,v 1.4 2003/07/28 19:28:48 christian Exp $
 *
 * @author Christian Schallhart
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
