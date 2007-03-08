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
 * @file diagnostics/doc/example/list.t.cpp
 *
 * @brief [LEVEL: alpha] An exmaple test for Example_List
 *
 * $Id: logging_facility.t.cpp,v 1.16 2005/06/23 09:54:20 esdentem Exp $
 *
 * @author Christian Schallhart
 */

#include <diagnostics/unittest.hpp>

#include "list.hpp"

#define TEST_COMPONENT_NAME List
#define TEST_COMPONENT_NAMESPACE example

EXAMPLE_NAMESPACE_BEGIN;
TEST_NAMESPACE_BEGIN;
TEST_COMPONENT_TEST_NAMESPACE_BEGIN;
using ::diagnostics::unittest::Test_Data;

void test_misc(Test_Data & test_data)
{
	List<int> int_list;
	List<int>::iterator begin(int_list.begin());
	List<int>::iterator const end(int_list.end());
	TEST_ASSERT(begin==end);
	
	int_list.push_front(5);
	begin=int_list.begin();
	TEST_ASSERT(begin!=end);
	TEST_ASSERT_RELATION(*begin,==,5);
	++begin;
	TEST_ASSERT(begin==end);

	begin=int_list.begin();
	*begin=10;
	begin=int_list.begin();
	TEST_ASSERT_RELATION(*begin,==,10);


	begin=int_list.begin();
	int_list.insert(begin,3);
	TEST_ASSERT_RELATION(*begin,==,3);
	++begin;
	TEST_ASSERT_RELATION(*begin,==,10);
	++begin;
	TEST_ASSERT(begin==end);


	begin=int_list.begin();
	++begin;
	int_list.insert(begin,4);
	begin=int_list.begin();
	TEST_ASSERT_RELATION(*begin,==,3);
	++begin;
	TEST_ASSERT_RELATION(*begin,==,4);
	++begin;
	TEST_ASSERT_RELATION(*begin,==,10);
	++begin;
	TEST_ASSERT(begin==end);

	List<int> int_list2(int_list);

	begin=int_list2.begin();
	TEST_ASSERT_RELATION(*begin,==,3);
	++begin;
	TEST_ASSERT_RELATION(*begin,==,4);
	++begin;
	TEST_ASSERT_RELATION(*begin,==,10);
	++begin;
	TEST_ASSERT(begin==end);
}


TEST_COMPONENT_TEST_NAMESPACE_END;
TEST_NAMESPACE_END;
EXAMPLE_NAMESPACE_END;

TEST_SUITE_BEGIN;
TEST_NORMAL_CASE(&test_misc,LEVEL_PROD);
//TEST_NONFCT_CASE(&log_1024_1024,30);
TEST_SUITE_END;

STREAM_TEST_SYSTEM_MAIN;

// vim:ts=4:sw=4
