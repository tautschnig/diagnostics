/**
 * @file
 * $Id: version.hpp,v 1.1 2003/04/21 00:13:37 christian Exp $
 *
 * @author Christian Schallhart
 *
 * @brief Base Exception
 */
#ifndef DIAGNOSTICS__FRAME__VERSION_HPP__INCLUDE_GUARD
#define DIAGNOSTICS__FRAME__VERSION_HPP__INCLUDE_GUARD

/**
 * @brief returns the underlying version of the diagnostic library. 
 * 
 * @param cvs_version determines which versioning is used:
 * cvs_version==true  gives the cvs-Id of version.cpp. 
 * cvs_version==false gives the overall library version.
 */
char const * diagnostics_version(bool const cvs_version=false);

#endif
