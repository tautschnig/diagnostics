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
 * @file diagnostics/doc/example/list.hpp
 *
 * @brief [Level: alpha] An example class list.hpp
 *
 * $Id: logging_facility.t.cpp,v 1.16 2005/06/23 09:54:20 esdentem Exp $
 *
 * @author Christian Schallhart
 */

#ifndef DIAGNOSTICS__EXAMPLE__LIST_HPP
#define DIAGNOSTICS__EXAMPLE__LIST_HPP

#include "example.hpp"

EXAMPLE_NAMESPACE_BEGIN;
	
template<typename T>
class List
{
public:
	typedef T Value_Type_t;
private:
	typedef List Self;


public:
	List();
	List(Self const & other);
	Self & operator=(Self const & other);
	//friend bool operator==(Example_List const & left, Example_List const & right);
};


template<typename T>
bool operator==(List<T> const & left, List<T> const & right)
{
}

template<typename T>
inline bool operator!=(List<T> const & left, List<T> const & right)
{
	return !operator==(left,right);
}
 
EXAMPLE_NAMESPACE_END;

#endif
