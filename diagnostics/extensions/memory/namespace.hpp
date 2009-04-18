/*
 * Diagnostics - a unified framework for code annotation, logging,
 * program monitoring, and unit-testing.
 *
 * Copyright (C) 2009 Christian Schallhart <christian@schallhart.net>,
 *                    Michael Tautschnig <tautschnig@forsyte.de>
 *               2008 model.in.tum.de group, FORSYTE group
 *               2006-2007 model.in.tum.de group
 *               2002-2005 Christian Schallhart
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


#ifndef DIAGNOSTICS__EXTENSIONS__MEMORY__NAMESPACE_INCLUDE_GUARD
#define DIAGNOSTICS__EXTENSIONS__MEMORY__NAMESPACE_INCLUDE_GUARD

#ifndef MEMORY_NAMESAPCE 
#  define MEMORY_NAMESAPCE memory
#  define MEMORY_NAMESAPCE_BEGIN namespace MEMORY_NAMESAPCE { void dummy_for_semicolon_do_not_use()
#  define MEMORY_NAMESAPCE_END } void dummy_for_semicolon_do_not_use()
#endif


#ifndef INTERNAL_NAMESAPCE 
#  define INTERNAL_NAMESAPCE internal
#  define INTERNAL_NAMESAPCE_BEGIN namespace INTERNAL_NAMESAPCE { void dummy_for_semicolon_do_not_use()
#  define INTERNAL_NAMESAPCE_END } void dummy_for_semicolon_do_not_use()
#endif

#ifndef UNNAMED_NAMESAPCE 
#  define UNNAMED_NAMESAPCE 
#  define UNNAMED_NAMESAPCE_BEGIN namespace UNNAMED_NAMESAPCE { void dummy_for_semicolon_do_not_use()
#  define UNNAMED_NAMESAPCE_END } void dummy_for_semicolon_do_not_use()
#endif


#endif

// vim:ts=4:sw=4
