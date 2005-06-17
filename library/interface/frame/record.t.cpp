/*
 * Diagnostics - A Framework for Program Monitoring and Diagnostics
 * Copyright (C) 2002-2005 Christian Schallhart
 *
 * For permission to use, modify, copy, or distribute this software,
 * contact the author (christian@schallhart.net). 
 */

/**
 * @file "library/interface/frame/record.t.cpp"
 *
 * @brief [LEVEL: alpha] testing @ref diagnostics::Record
 *
 * $Id: record.t.cpp,v 1.11 2005/06/17 20:33:05 schallha Exp $
 *
 * @author Christian Schallhart
 */
#include <diagnostics/unittest.hpp>

#include <diagnostics/frame/record.hpp>

// used components
#include "library/source/util/to_string.hpp"

// test support
#include "library/source/util/system_calls_enabled_str.ts.hpp"

#define TEST_COMPONENT_NAME Record
#define TEST_COMPONENT_NAMESPACE diagnostics

DIAGNOSTICS_NAMESPACE_BEGIN;
TEST_NAMESPACE_BEGIN;
TEST_COMPONENT_TEST_NAMESPACE_BEGIN;
using namespace unittest;

/**
 * @brief two records to play with -- assembly_cstr
 */
#if DIAGNOSTICS_SWITCH_SYSTEM_CALLS_ENABLED == 1
#  define RECORD_1 \
    Record r1(LEVEL_TEST,TYPE_TESTCASE_ENTER,0,"what","base","file",1,2,3,4,5,"host")
#  define RECORD_2 \
    Record r2(LEVEL_AUDIT,TYPE_TESTCASE_EXIT,1,"what1","base1","file1",2,3,4,5,6,"host1")
#else 
#  define RECORD_1 \
    Record r1(LEVEL_TEST,TYPE_TESTCASE_ENTER,0,"what","base","file",1)
#  define RECORD_2 \
    Record r2(LEVEL_AUDIT,TYPE_TESTCASE_EXIT,1,"what1","base1","file1",2)
#endif

/**
 * @brief two different parameter sets into the assembly cstr (all accessors)
 */
void assembly_cstr(Test_Data & test_data)
{
    RECORD_1;
    TEST_ASSERT(Test_Exception,r1.level()==LEVEL_TEST);
    TEST_ASSERT(Test_Exception,r1.type()==TYPE_TESTCASE_ENTER);
    TEST_ASSERT(Test_Exception,r1.nr_what()==0);
    TEST_ASSERT(Test_Exception,r1.str_what()=="what");
    TEST_ASSERT(Test_Exception,r1.base_file_name()=="base");
    TEST_ASSERT(Test_Exception,r1.file_name()=="file");
    TEST_ASSERT(Test_Exception,r1.line()==1);
#if DIAGNOSTICS_SWITCH_SYSTEM_CALLS_ENABLED == 1
    TEST_ASSERT(Test_Exception,r1.pid()==2);
    TEST_ASSERT(Test_Exception,r1.tid()==3);
    TEST_ASSERT(Test_Exception,r1.sec()==4);
    TEST_ASSERT(Test_Exception,r1.usec()==5);
    TEST_ASSERT(Test_Exception,r1.hostname()=="host");
#endif

    ////////////////////////////////////////////////////////////////////////////////
    
    RECORD_2;
    TEST_ASSERT(Test_Exception,r2.level()==LEVEL_AUDIT);
    TEST_ASSERT(Test_Exception,r2.type()==TYPE_TESTCASE_EXIT);
    TEST_ASSERT(Test_Exception,r2.nr_what()==1);
    TEST_ASSERT(Test_Exception,r2.str_what()=="what1");
    TEST_ASSERT(Test_Exception,r2.base_file_name()=="base1");
    TEST_ASSERT(Test_Exception,r2.file_name()=="file1");
    TEST_ASSERT(Test_Exception,r2.line()==2);
#if DIAGNOSTICS_SWITCH_SYSTEM_CALLS_ENABLED == 1
    TEST_ASSERT(Test_Exception,r2.pid()==3);
    TEST_ASSERT(Test_Exception,r2.tid()==4);
    TEST_ASSERT(Test_Exception,r2.sec()==5);
    TEST_ASSERT(Test_Exception,r2.usec()==6);
    TEST_ASSERT(Test_Exception,r2.hostname()=="host1");
#endif
}


/**
 * @brief two different parameter sets -- output is complete, i.e.,
 * all fields are reflected
 */
void stream_operator(Test_Data & test_data)
{
    using ::diagnostics::internal::to_string;
    RECORD_1;
    TEST_ASSERT(Test_Exception,test_data.compare
		(DIAGNOSTICS_SWITCH_SYSTEM_CALLS_ENABLED_STR "r1",to_string(r1)));
    
    RECORD_2;
    TEST_ASSERT(Test_Exception,test_data.compare
		(DIAGNOSTICS_SWITCH_SYSTEM_CALLS_ENABLED_STR "r2",to_string(r2)));
}


/**
 * @brief using the output as reference -- we check the copy cstr and assignment
 */
void copy_cstr_and_assignment(Test_Data & test_data)
{
    using ::diagnostics::internal::to_string;
    RECORD_1;
    TEST_ASSERT(Test_Exception,test_data.compare
		(DIAGNOSTICS_SWITCH_SYSTEM_CALLS_ENABLED_STR "r1",to_string(r1)));
    
    RECORD_2;
    TEST_ASSERT(Test_Exception,test_data.compare
		(DIAGNOSTICS_SWITCH_SYSTEM_CALLS_ENABLED_STR "r2",to_string(r2)));

    // copy r1->r3
    Record r3(r1);
    TEST_ASSERT(Test_Exception,test_data.compare
		(DIAGNOSTICS_SWITCH_SYSTEM_CALLS_ENABLED_STR "r1",to_string(r3)));

    // copy r2->r4
    Record r4(r2);
    TEST_ASSERT(Test_Exception,test_data.compare
		(DIAGNOSTICS_SWITCH_SYSTEM_CALLS_ENABLED_STR "r2",to_string(r4)));    

    // assign r2->r3
    r3=r2;
    TEST_ASSERT(Test_Exception,test_data.compare
		(DIAGNOSTICS_SWITCH_SYSTEM_CALLS_ENABLED_STR "r2",to_string(r3)));

    // assign r1->r4
    r3=r2;
    TEST_ASSERT(Test_Exception,test_data.compare
		(DIAGNOSTICS_SWITCH_SYSTEM_CALLS_ENABLED_STR "r1",to_string(r4)));
}

/**
 * @brief r1 and r2 are different....  use that
 */
void comparison(Test_Data & test_data)
{
    using ::diagnostics::internal::to_string;
    RECORD_1;
    RECORD_2;

    TEST_ASSERT(Test_Exception,r1!=r2);

    Record r3(r1);
    TEST_ASSERT(Test_Exception,r1==r3);
    TEST_ASSERT(Test_Exception,r2!=r3);

    Record r4(r2);
    TEST_ASSERT(Test_Exception,r2==r4);
    TEST_ASSERT(Test_Exception,r1!=r4);
    TEST_ASSERT(Test_Exception,r3!=r4);
}


TEST_COMPONENT_TEST_NAMESPACE_END;
TEST_NAMESPACE_END;
DIAGNOSTICS_NAMESPACE_END;

TEST_SUITE_BEGIN;
TEST_NORMAL_CASE(&assembly_cstr,LEVEL_PROD);
TEST_NORMAL_CASE(&stream_operator,LEVEL_PROD);
TEST_NORMAL_CASE(&comparison,LEVEL_PROD);
TEST_SUITE_END;

STREAM_TEST_SYSTEM_MAIN;
