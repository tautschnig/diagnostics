/*
 * Diagnostics - A Framework for Program Monitoring and Diagnostics
 * Copyright (C) 2002-2005 Christian Schallhart
 *
 * For permission to use, modify, copy, or distribute this software,
 * contact the author (christian@schallhart.net). 
 */

#include <diagnostics/configuration.hpp>
#include <diagnostics/extensions/memory.hpp>
#include <diagnostics/unittest/stream_test_system_main.hpp>

#include <diagnostics/macros/test_front_end.hpp>

#include <iostream>
#include <vector>

#include <diagnostics/util/to_string.hpp>

using namespace std;
using namespace diagnostics;
using namespace memory;
using namespace memory::internal;

using ::diagnostics::internal::to_string;


DIAGNOSTICS_NAMESPACE_BEGIN;
void set_initial_loggers(::std::vector<Logger *> & loggers)
{
    ::diagnostics::unittest::Stream_Test_System_Main::set_initial_loggers(loggers);
}

DIAGNOSTICS_NAMESPACE_END;

int main()
{
    TEST_MEMORY_LOG_ENTER;
    TEST_MEMORY_BALANCE_ENTER(TYPE_FAILED_ASSERTION);
    int * p(new int);
    int * q(new int[40]);
    p=new(int[2]);
    delete[] p;
	p=q; // to avoid a warning on not using q
    TEST_MEMORY_BALANCE_EXIT;
    TEST_MEMORY_LOG_EXIT;

    TEST_TRACE("*************");

    TEST_MEMORY_BALANCE_ENTER(TYPE_FAILED_ASSERTION);
    int * p(new int);
    int * q(new int[40]);
    p=new(int[2]);
    delete[] p;
	p=q; // to avoid a warning on not using q
    TEST_MEMORY_BALANCE_EXIT;

    TEST_TRACE("*************");

    TEST_MEMORY_LOG_ENTER;
    TEST_BLOCK_ENTER("xyz"+to_string(5));
    int * p(new int);
    int * q(new int[40]);
    p=new(int[2]);
    delete[] p;
	p=q; // to avoid a warning on not using q
    TEST_BLOCK_EXIT;
    TEST_MEMORY_LOG_EXIT;

    TEST_TRACE("*******************************");

    TEST_MEMORY_LOG_ENTER;

    int *p(new int);
    
    TEST_MEMORY_BALANCE_ENTER(TYPE_FAILED_ASSERTION);
    TEST_MEMORY_LOG_BALANCE;
	int *q1;
    int *q(new int[20]);
	q1=q; // to avoid a warning on not using q
    TEST_MEMORY_LOG_BALANCE;
    delete p;
    TEST_MEMORY_BALANCE_EXIT;

    TEST_MEMORY_LOG_EXIT;

    TEST_TRACE("*******************************");

    TEST_MEMORY_BALANCE_ENTER(TYPE_FAILED_ASSERTION);
    int *p(new int);
    TEST_MEMORY_BALANCE_ENTER(TYPE_FAILED_ASSERTION);
    TEST_MEMORY_LOG_BALANCE;
	int *q1;
    int *q(new int[20]);
	q1=q; // to avoid a warning on not using q
    TEST_MEMORY_LOG_BALANCE;
    TEST_MEMORY_LOG_TOTAL_BALANCE;
    delete p;
    TEST_MEMORY_BALANCE_EXIT;
    TEST_MEMORY_BALANCE_EXIT;

    TEST_TRACE("*******************************");

    TEST_MEMORY_ANALYSIS_ENTER;
    TEST_MEMORY_LOG_BALANCE;
    TEST_MEMORY_ASSERT_BALANCE;
    int *p=new int;
    TEST_MEMORY_LOG_BALANCE;
    TEST_MEMORY_ASSERT_BALANCE;
    delete p;
    TEST_MEMORY_LOG_BALANCE;
    TEST_MEMORY_ASSERT_BALANCE;
    TEST_MEMORY_ANALYSIS_EXIT;

    TEST_TRACE("*******************************");

    TEST_MEMORY_LOG_ENTER;
    TEST_MEMORY_BALANCE_ENTER(TYPE_FAILED_ASSERTION);

    TEST_TRACE("hola"+to_string(1));
    

    TEST_MEMORY_BALANCE_EXIT;
    TEST_MEMORY_LOG_EXIT;



    TEST_MEMORY_LOG_ENTER;
    TEST_MEMORY_BALANCE_ENTER(TYPE_FAILED_ASSERTION);

	::std::vector<int> v;
	
	for(int i=0;i<1000;++i)
		v.push_back(i);
	
    TEST_MEMORY_BALANCE_EXIT;
    TEST_MEMORY_LOG_EXIT;


    TEST_MEMORY_BALANCE_ENTER(TYPE_FAILED_ASSERTION);

	::std::vector<int> v;
	
	for(int i=0;i<1000;++i)
		v.push_back(i);
	
    TEST_MEMORY_BALANCE_EXIT;


    
    return 0;
}

// vim:ts=4:sw=4
