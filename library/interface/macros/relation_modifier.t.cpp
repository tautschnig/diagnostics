/*
 * Diagnostics - A Framework for Program Monitoring and Diagnostics
 * Copyright (C) 2002-2005 Christian Schallhart
 *
 * For permission to use, modify, copy, or distribute this software,
 * contact the author (christian@schallhart.net). 
 */

/**
 * @file library/interface/macros/relation_modifier.t.cpp
 * @brief [LEVEL: alpha] testing lib_front_end.hpp
 *
 * $Id: relation_modifier.t.cpp,v 1.2 2005/06/23 09:54:22 esdentem Exp $
 *
 * @author Christian Schallhart
 *
 * @todo add testcases
 */

#include <diagnostics/unittest.hpp>

// component
#include <diagnostics/macros/relation_modifier.hpp>

// contains the component again -- but also macros required for testing.
#include <diagnostics/macros/front_end.hpp>

// backdoor
#include "library/source/unittest/test_system/current_test_logger.hpp"

// used component
#include <diagnostics/frame/logging_config.hpp>
#include <diagnostics/util/to_string.hpp>

// test support
#include "library/source/util/dummy_logger.ts.hpp"
#include "library/source/util/assert_record.ts.hpp"

#include <string>

#define TEST_COMPONENT_NAME relation_modifier
#define TEST_COMPONENT_NAMESPACE diagnostics


DIAGNOSTICS_NAMESPACE_BEGIN;
TEST_NAMESPACE_BEGIN;
TEST_COMPONENT_TEST_NAMESPACE_BEGIN;
using namespace unittest;
using ::diagnostics::unittest::internal::Current_Test_Logger;

/**
 * @brief test a success and a failing assert. Check the Exception and
 * the log message.
 */ 
void test_successful_and_failing_assert(Test_Data & data)
{
    Dummy_Logger * logger=new Dummy_Logger; 
    Dummy_Logger::Records_t & records(logger->records()); 
    typedef Dummy_Logger::Records_t::iterator Iter_t;
    Logging_Config::register_logger(logger);

	int min(0);
	int max(5);
	::std::string const recrod_what_base("CONDITION=\"((min) <= (max))\" EXCEPTION=\"Test_Exception\" WHAT=\"");


	TEST_ASSERT_RELATION(records.size(),==,1);

	// no error 0<=5 //////////////////////////////////////////////////
	TEST_EXCEPTIONLESS_BLOCK_ENTER;
	TEST_NO_IMPLICIT_LOGGING_ENTER;
	DIAGNOSTICS_RELATION(DIAGNOSTICS_PROD_ASSERT1,Test_Exception,min,<=,max);
	TEST_NO_IMPLICIT_LOGGING_EXIT;
	TEST_EXCEPTIONLESS_BLOCK_EXIT;

	TEST_ASSERT_RELATION(records.size(),==,1);

	// error: 10<=5 ///////////////////////////////////////////////////
	min=10;
	::std::string const e_10_le_5("(min)<=(max) EVALUATES TO (10)<=(5)");
	::std::string const r_10_le_5(recrod_what_base+e_10_le_5+"\"");

	TEST_THROWING_BLOCK_ENTER;
	TEST_NO_IMPLICIT_LOGGING_ENTER;
	DIAGNOSTICS_RELATION(DIAGNOSTICS_PROD_ASSERT1,Test_Exception,min,<=,max);
	TEST_NO_IMPLICIT_LOGGING_EXIT;
	TEST_THROWING_BLOCK_EXIT1(Test_Exception,e_10_le_5);

	TEST_ASSERT_RELATION(records.size(),==,2);
	

	// check all records //////////////////////////////////////////////

    Iter_t current(records.begin()); 
    TEST_ASSERT(current->type()==TYPE_LOG_OPEN);
    ++current;
	TEST_ASSERT_RECORD1(LEVEL_PROD,TYPE_FAILED_ASSERTION,0,r_10_le_5);
}


TEST_COMPONENT_TEST_NAMESPACE_END;
TEST_NAMESPACE_END;
DIAGNOSTICS_NAMESPACE_END;

TEST_SUITE_BEGIN;
TEST_NORMAL_CASE(&test_successful_and_failing_assert,LEVEL_PROD);
TEST_SUITE_END;

STREAM_TEST_SYSTEM_MAIN;

// vim:ts=4:sw=4
