/*
 * Diagnostics - a unified framework for code annotation, logging,
 * program monitoring, and unit-testing.
 *
 * Copyright (C) 2002-2005 Christian Schallhart
 *               2006-2007 model.in.tum.de group
 *  
 * This library is free software; you can redistribute it and/or
 * modify it under the terms of the GNU Lesser General Public
 * License as published by the Free Software Foundation; either
 * version 2.1 of the License, or (at your option) any later version.
 * 
 * This library is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the GNU
 * Lesser General Public License for more details.
 * 
 * You should have received a copy of the GNU Lesser General Public
 * License along with this library; if not, write to the Free Software
 * Foundation, Inc., 51 Franklin Street, Fifth Floor, Boston, MA  02110-1301  USA
 */


/**
 * @file diagnostics/frame/version.cpp
 *
 * @brief [LEVEL: beta] Implementation of @ref
 * diagnostics::diagnostics_library_version
 *
 * $Id: version.cpp,v 1.5 2005/06/23 09:54:20 esdentem Exp $
 *
 * @author Christian Schallhart
 */

#include <diagnostics/frame/version.hpp>

DIAGNOSTICS_NAMESPACE_BEGIN;

char const * diagnostics_library_version(bool const svn_version)
{
    if(svn_version)
		return "$Id: version.cpp,v 1.5 2005/06/23 09:54:20 esdentem Exp $";
    else
		return "0.0.1";
}

DIAGNOSTICS_NAMESPACE_END;

// vim:ts=4:sw=4
