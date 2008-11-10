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

#include <diagnostics/util/to_string.hpp>

#include "list.hpp"


#define TEST_COMPONENT_NAME List
#define TEST_COMPONENT_NAMESPACE example

EXAMPLE_NAMESPACE_BEGIN;
TEST_NAMESPACE_BEGIN;
TEST_COMPONENT_TEST_NAMESPACE_BEGIN;
using ::diagnostics::unittest::Test_Data;
using ::diagnostics::internal::to_string;


/**
 * @brief Test of Default Constructor
 */ 
void test_default_cstr(Test_Data & test_data)
{
	List<int> l1;
	::std::ostringstream out;
	out << l1;
	TEST_ASSERT(test_data.compare("empty",out.str()));
	TEST_ASSERT_RELATION(l1.size(),==,0);
	TEST_ASSERT(l1.begin()==l1.end());
	List<int> const * l1_ptr(&l1);
	TEST_ASSERT(l1.begin()==l1.end()); // testing const iterators
}


/**
 * @brief Test of push_front (and iterators to check the contents)
 */ 
void test_push_front(Test_Data & test_data)
{
	List<int> l1;
	List<int> const * l1_ptr(&l1);
	::std::ostringstream out;

	out << l1;
	TEST_ASSERT(test_data.compare("empty",out.str()));
	
	for(int i=0;i<11;++i) {
		out.str("");
		l1.push_front(i);
		out << l1;
		TEST_ASSERT(test_data.compare(to_string(i),out.str()));
		
		TEST_ASSERT_RELATION(l1.size(),==,i+1);

		{
			List<int>::iterator begin(l1.begin());
			List<int>::iterator const end(l1.end());
			for(int j=i;j>=0;--j) {
				TEST_ASSERT(begin!=end);
				TEST_ASSERT_RELATION(*begin,==,j);
				++begin;
			}
			TEST_ASSERT(begin==end);
		}
		

		{
			List<int>::const_iterator begin(l1_ptr->begin());
			List<int>::const_iterator const end(l1_ptr->end());
			for(int j=i;j>=0;--j) {
				TEST_ASSERT(begin!=end);
				TEST_ASSERT_RELATION(*begin,==,j);
				++begin;
			}
			TEST_ASSERT(begin==end);
		}
	}
}

/**
 * @brief Test of copy constructor, assignment, and comparision
 */ 
void test_copy_cstr_assignment_cmp(Test_Data & test_data)
{
	List<int> l1;

	for(int i=0;i<11;++i) l1.push_front(i);

	List<int> l2(l1);

	TEST_ASSERT(test_data.compare("l1",to_string(l1)));
	TEST_ASSERT(test_data.compare("l1",to_string(l2)));
	
	TEST_ASSERT_RELATION(l1,==,l2);

	List<int> l3;
	for(int i=0;i<11;++i) {
		TEST_ASSERT_RELATION(l1,!=,l3);
		l3.push_front(i);
	}
	TEST_ASSERT_RELATION(l1,==,l3);

	List<int> l4;
	l3=l4;
	TEST_ASSERT_RELATION(l4,==,l3);
	TEST_ASSERT(l3.begin()==l3.end());
	TEST_ASSERT(test_data.compare("empty",to_string(l3)));
	l3=l1;
	TEST_ASSERT(test_data.compare("l1",to_string(l3)));
	TEST_ASSERT_RELATION(l1,==,l3);
}

/**
 * @brief
 */ 
void test_iterator_access(Test_Data & test_data)
{
	List< ::std::string> l1;
	int i;

	for(int i=0;i<11;++i) l1.push_front(to_string(static_cast<char>('A'+i)));
	TEST_ASSERT(test_data.compare("l1",to_string(l1)));
	
	{ // read with const_iterator
		List< ::std::string> const * const l1_ptr(&l1);
		List< ::std::string>::const_iterator begin(l1_ptr->begin());
		List< ::std::string>::const_iterator const end(l1_ptr->end());
		for(int j=10;j>=0;--j) {
			TEST_ASSERT(begin!=end);
			TEST_ASSERT_RELATION(*begin,==,to_string(static_cast<char>('A'+j)));
			++begin;
		}
		TEST_ASSERT(begin==end);
	}
	

	{ // read with iterator
		List< ::std::string>::iterator begin(l1.begin());
		List< ::std::string>::iterator const end(l1.end());
		for(int j=10;j>=0;--j) {
			TEST_ASSERT(begin!=end);
			TEST_ASSERT_RELATION(*begin,==,to_string(static_cast<char>('A'+j)));
			++begin;
		}
		TEST_ASSERT(begin==end);
	}

	{ // change with iterator
		List< ::std::string>::iterator begin(l1.begin());
		List< ::std::string>::iterator const end(l1.end());
		for(int j=10;j>=0;--j) {
			TEST_ASSERT(begin!=end);
			TEST_ASSERT_RELATION(*begin,==,to_string(static_cast<char>('A'+j)));
			*begin=to_string(static_cast<char>('A'+10-j));
			TEST_ASSERT_RELATION(*begin,==,to_string(static_cast<char>('A'+10-j)));
			++begin;
		}
		TEST_ASSERT(begin==end);
	}
	TEST_ASSERT(test_data.compare("changed",to_string(l1)));

	{ // read with iterator
		List< ::std::string>::iterator begin(l1.begin());
		List< ::std::string>::iterator const end(l1.end());
		for(int j=0;j<11;++j) {
			TEST_ASSERT(begin!=end);
			TEST_ASSERT_RELATION(*begin,==,to_string(static_cast<char>('A'+j)));
			++begin;
		}
		TEST_ASSERT(begin==end);
	}
	
	{ // change with iterator -- one element at a time, do a compare
		List< ::std::string> const l2(l1);
		List< ::std::string>::iterator begin(l1.begin());
		List< ::std::string>::iterator const end(l1.end());
		for(int j=0;j<11;++j) {
			TEST_ASSERT(begin!=end);
			TEST_ASSERT_RELATION(*begin,==,to_string(static_cast<char>('A'+j)));
			TEST_ASSERT_RELATION(l1,==,l2);
			
			*begin=to_string(static_cast<char>('A'+10-j));
			if(j!=10-j) 
				TEST_ASSERT_RELATION(l1,!=,l2);
			else
				TEST_ASSERT_RELATION(l1,==,l2);
			TEST_ASSERT_RELATION(*begin,==,to_string(static_cast<char>('A'+10-j)));

			*begin=to_string(static_cast<char>('A'+j));
			TEST_ASSERT_RELATION(l1,==,l2);
			TEST_ASSERT_RELATION(*begin,==,to_string(static_cast<char>('A'+j)));
			++begin;
		}
		TEST_ASSERT(begin==end);
	}
	TEST_ASSERT(test_data.compare("changed",to_string(l1)));
}

void test_insert(Test_Data & test_data)
{
	List<int> l1;
	int i;
	
	for(i=0;i<11;++i) l1.push_front(i);
	TEST_ASSERT(test_data.compare("10",to_string(l1)));
	TEST_ASSERT_RELATION(l1.size(),==,11);

	List<int>::iterator begin(l1.begin());
	List<int>::iterator const end(l1.end());
	TEST_ASSERT(begin!=end);
	TEST_ASSERT_RELATION(*begin,==,10);


	for(i=12;begin!=end;) {
		l1.insert(begin,i);

		TEST_ASSERT(begin!=end);

		TEST_ASSERT(test_data.compare(to_string(i),to_string(l1)));
		TEST_ASSERT_RELATION(*begin,==,i);
		TEST_ASSERT_RELATION(l1.size(),==,i);	

		++begin; 
		TEST_ASSERT(begin!=end);
		++begin; 
		++i;
	}
}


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
	TEST_ASSERT(begin==int_list2.end());
}


TEST_COMPONENT_TEST_NAMESPACE_END;
TEST_NAMESPACE_END;
EXAMPLE_NAMESPACE_END;

TEST_SUITE_BEGIN;
TEST_NORMAL_CASE(&test_default_cstr,LEVEL_PROD);
TEST_NORMAL_CASE(&test_push_front,LEVEL_PROD);
TEST_NORMAL_CASE(&test_copy_cstr_assignment_cmp,LEVEL_PROD);
TEST_NORMAL_CASE(&test_iterator_access,LEVEL_PROD);
TEST_NORMAL_CASE(&test_insert,LEVEL_PROD);
TEST_NORMAL_CASE(&test_misc,LEVEL_PROD);
//TEST_NONFCT_CASE(&log_1024_1024,30);
TEST_SUITE_END;

STREAM_TEST_SYSTEM_MAIN;

// vim:ts=4:sw=4
