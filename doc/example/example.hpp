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
 * @file diagnostics/doc/example/example.hpp
 *
 * @brief [LEVEL: beta] Namespace and Annotations for the example code
 *
 * $Id: namespace.hpp,v 1.7 2005/06/23 09:54:20 esdentem Exp $
 *
 * @author Christian Schallhart
 *
 * @test none
 */

#ifndef DIAGNOSTICS__EXAMPLE_HPP
#define DIAGNOSTICS__EXAMPLE_HPP

#include <diagnostics/lib_annotations.hpp>

#define EXAMPLE_NAMESPACE example
#define EXAMPLE_NAMESPACE_BEGIN namespace EXAMPLE_NAMESPACE { void dummy_for_semicolon_do_not_use()
#define EXAMPLE_NAMESPACE_END } void dummy_for_semicolon_do_not_use()

#endif
