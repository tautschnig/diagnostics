/*
 * Diagnostics - A Framework for Program Monitoring and Diagnostics
 * Copyright (C) 2002-2005 Christian Schallhart
 *
 * For permission to use, modify, copy, or distribute this software,
 * contact the author (christian@schallhart.net). 
 */

/**
 * @file diagnostics/frame/version.hpp
 *
 * @brief [LEVEL: beta] @ref diagnostics::diagnostics_library_version
 *
 * $Id: version.hpp,v 1.6 2005/06/23 09:54:20 esdentem Exp $
 *
 * @author Christian Schallhart
 *
 * @test none
 */
#ifndef DIAGNOSTICS__FRAME__VERSION_HPP__INCLUDE_GUARD
#define DIAGNOSTICS__FRAME__VERSION_HPP__INCLUDE_GUARD

#include <diagnostics/frame/namespace.hpp>

DIAGNOSTICS_NAMESPACE_BEGIN;

/**
 * @brief returns the underlying version of the diagnostic library. 
 * 
 * @param svn_version determines which versioning is used:
 * svn_version==true  gives the cvs-Id of version.cpp. 
 * svn_version==false gives the overall library version.
 */
char const * diagnostics_library_version(bool const cvs_version);

DIAGNOSTICS_NAMESPACE_END;

#endif

// vim:ts=4:sw=4
