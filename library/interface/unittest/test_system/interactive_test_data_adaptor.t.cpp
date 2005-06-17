/*
 * Diagnostics - A Framework for Program Monitoring and Diagnostics
 * Copyright (C) 2002-2005 Christian Schallhart
 *
 * For permission to use, modify, copy, or distribute this software,
 * contact the author (christian@schallhart.net). 
 */

/**
 * @file library/interface/unittest/test_system/interactive_test_data_adaptor.t.cpp
 *
 * @brief [LEVEL: init] testing @ref diagnostics::unittest::Interactive_Test_Data_Adaptor
 *
 * $Id: interactive_test_data_adaptor.t.cpp,v 1.3 2005/06/17 01:02:11 schallha Exp $
 *
 * @author Christian Schallhart
 *
 */
#include <diagnostics/unittest.hpp>

#include <diagnostics/unittest/test_system/interactive_test_data_adaptor.hpp>

#include <diagnostics/unittest/test_system/stream_test_data_interaction.hpp>

// test support
#include "library/source/util/dummy_test_data_source.ts.hpp"
#include <diagnostics/unittest/test_system/test_data_adaptor.ts.hpp>

#define TEST_COMPONENT_NAME Interactive_Test_Data_Adaptor
#define TEST_COMPONENT_NAMESPACE diagnostics::unittest

DIAGNOSTICS_NAMESPACE_BEGIN;
UNITTEST_NAMESPACE_BEGIN;
TEST_NAMESPACE_BEGIN;
TEST_COMPONENT_TEST_NAMESPACE_BEGIN;


void get_compare(Test_Data & test_data)
{
	Stream_Test_Data_Interaction stream_test_data_interaction(::std::cin,::std::cout,::std::cerr);
    Dummy_Test_Data_Source source;
    Interactive_Test_Data_Adaptor adaptor(stream_test_data_interaction);

    // copy for later comparision
    Dummy_Test_Data_Source::Data_t const data(source.data());
    
    // backend()==NULL after construction
    TEST_ASSERT(Test_Exception,adaptor.backend()==NULL);

    // get throws if backend()==NULL
    TEST_THROWING_BLOCK_ENTER;
    adaptor.get("1");
    TEST_THROWING_BLOCK_EXIT(Test_System_Exception);

    // compare throws if backend()==NULL
    TEST_THROWING_BLOCK_ENTER;
    adaptor.compare("1","XX");
    TEST_THROWING_BLOCK_EXIT(Test_System_Exception);

    // attach and check backend()
    adaptor.attach(&source);
    TEST_ASSERT(Test_Exception,adaptor.backend()==&source);

    // get of an existing entry
    TEST_ASSERT(Test_Exception,adaptor.get("1")=="A");
    TEST_ASSERT(Test_Exception,adaptor.get("2")=="B");

    // get of an non-existing entry
    TEST_THROWING_BLOCK_ENTER;
    adaptor.get("DOES NOT EXIST");
    TEST_THROWING_BLOCK_EXIT(Test_Exception);

    // compare of an existing entry
    TEST_ASSERT(Test_Exception,adaptor.compare("1","A"));
    TEST_ASSERT(Test_Exception,!adaptor.compare("1","XXX"));

    TEST_ASSERT(Test_Exception,adaptor.compare("2","B"));
    TEST_ASSERT(Test_Exception,!adaptor.compare("2","XXX"));

    // compare of an non-existing entry
    TEST_THROWING_BLOCK_ENTER;
    adaptor.compare("DOES NOT EXIST","bla");
    TEST_THROWING_BLOCK_EXIT(Test_Exception);

    // compare data of Test_Data_Source
    TEST_ASSERT(Test_Exception,data==source.data());
}



TEST_COMPONENT_TEST_NAMESPACE_END;
TEST_NAMESPACE_END;
UNITTEST_NAMESPACE_END;
DIAGNOSTICS_NAMESPACE_END;

TEST_SUITE_BEGIN;
// well, we will not clean up the Stream_Test_Data_Interaction at the end.
TEST_NORMAL_CASE2(Test_Data_Adaptor_Compliance
				  (new Interactive_Test_Data_Adaptor
				   (*new Stream_Test_Data_Interaction(::std::cin,
											  ::std::cout,
											  ::std::cerr))),
				  LEVEL_PROD,3,true,"Test_Data_Adaptor_Compliance");
//TEST_NORMAL_CASE(&get_compare,LEVEL_PROD);
TEST_SUITE_END;

STREAM_TEST_SYSTEM_MAIN;
