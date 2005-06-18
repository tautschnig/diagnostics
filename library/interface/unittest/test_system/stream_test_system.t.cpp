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
 * @brief [LEVEL: alpha] testing @ref diagnostics::unittest::Interactive_Test_Data_Adaptor
 *
 * $Id: stream_test_system.t.cpp,v 1.2 2005/06/18 21:00:14 schallha Exp $
 *
 * @author Christian Schallhart
 *
 */
#include <diagnostics/unittest.hpp>

#include <diagnostics/unittest/test_system/stream_test_system.hpp>

#include <sstream>

#define TEST_COMPONENT_NAME Stream_Test_System
#define TEST_COMPONENT_NAMESPACE diagnostics::unittest

DIAGNOSTICS_NAMESPACE_BEGIN;
UNITTEST_NAMESPACE_BEGIN;
TEST_NAMESPACE_BEGIN;
TEST_COMPONENT_TEST_NAMESPACE_BEGIN;

/**
 * @brief Testing is_interactive and interactive
 */ 
void incorrect_construction(Test_Data & test_data)
{
	char const * argv[5];
	
	
	// a correct one to begin with
	{
		::std::istringstream in;
		::std::ostringstream out;
		argv[0]="NAME";
		Stream_Test_System(LEVEL_PROD,
						   1,
						   argv,
						   "test/scratch/blub.dat",
						   "test/scratch/result_log_file",
						   in,
						   out);
	}

	
	// wrong build level //////////////////////////////////////
	TEST_THROWING_BLOCK_ENTER;
	::std::istringstream in;
	::std::ostringstream out;
	argv[0]="NAME";
	Stream_Test_System(LEVEL_TEST, // <-
					   1,
					   argv,
					   "test/scratch/blub.dat",
					   "test/scratch/result_log_file",
					   in,
					   out);
	TEST_THROWING_BLOCK_EXIT(Test_System_Exception);

	TEST_THROWING_BLOCK_ENTER;
	::std::istringstream in;
	::std::ostringstream out;
	argv[0]="NAME";
	Stream_Test_System(LEVEL_SYSTEM, // <-
					   1,
					   argv,
					   "test/scratch/blub.dat",
					   "test/scratch/result_log_file",
					   in,
					   out);
	TEST_THROWING_BLOCK_EXIT(Test_System_Exception);

	// invalid test_data file name ///////////////////////////////////
	TEST_THROWING_BLOCK_ENTER;
	::std::istringstream in;
	::std::ostringstream out;
	argv[0]="NAME";
	Stream_Test_System(LEVEL_AUDIT,
					   1,
					   argv,
					   "A_DIRECTORY_THAT_DOES_NOT_EXIST/AND_A_FILE_YOU_CANNOT_OPEN", // <-
					   "test/scratch/result_log_file",
					   in,
					   out);
	TEST_THROWING_BLOCK_EXIT(Test_System_Exception);

	// invalid result_log_file file name ///////////////////////////////////
	TEST_THROWING_BLOCK_ENTER;
	::std::istringstream in;
	::std::ostringstream out;
	argv[0]="NAME";
	Stream_Test_System(LEVEL_AUDIT,
					   1,
					   argv,
					   "test/scratch/blub.dat",
					   "A_DIRECTORY_THAT_DOES_NOT_EXIST/AND_A_FILE_YOU_CANNOT_OPEN", // <-
					   in,
					   out);
	TEST_THROWING_BLOCK_EXIT(Test_System_Exception);

	
	// a working one
	{
		::std::istringstream in;
		::std::ostringstream out;
		argv[0]="NAME";
		argv[1]="run";
		argv[2]="/*";
		argv[3]="2";
		Stream_Test_System(LEVEL_AUDIT,
						   4,
						   argv,
						   "test/scratch/blub.dat",
						   "test/scratch/result_log_file",
						   in,
						   out);
	}
	
	// wronge number of arguments /////////////////////////////////////////

	TEST_THROWING_BLOCK_ENTER;
	::std::istringstream in;
	::std::ostringstream out;
	argv[0]="NAME";
	argv[1]="run";
	argv[2]="/*";
	argv[3]="2";
	Stream_Test_System(LEVEL_AUDIT,
					   2, // <-
					   argv,
					   "test/scratch/blub.dat",
					   "test/scratch/result_log_file",
					   in,
					   out);
	TEST_THROWING_BLOCK_EXIT(Test_System_Exception);

	TEST_THROWING_BLOCK_ENTER;
	::std::istringstream in;
	::std::ostringstream out;
	argv[0]="NAME";
	argv[1]="run";
	argv[2]="/*";
	argv[3]="2";
	Stream_Test_System(LEVEL_AUDIT,
					   3, // <-
					   argv,
					   "test/scratch/blub.dat",
					   "test/scratch/result_log_file",
					   in,
					   out);
	TEST_THROWING_BLOCK_EXIT(Test_System_Exception);

	// unknown argument /////////////////////////////////////////////////////

	TEST_THROWING_BLOCK_ENTER;
	::std::istringstream in;
	::std::ostringstream out;
	argv[0]="NAME";
	argv[1]="run1"; // <-
	argv[2]="/*";
	argv[3]="2";
	Stream_Test_System(LEVEL_AUDIT,
					   4,
					   argv,
					   "test/scratch/blub.dat",
					   "test/scratch/result_log_file",
					   in,
					   out);
	TEST_THROWING_BLOCK_EXIT(Test_System_Exception);

	TEST_THROWING_BLOCK_ENTER;
	::std::istringstream in;
	::std::ostringstream out;
	argv[0]="NAME";
	argv[1]="bla"; // <-
	argv[2]="/*";
	argv[3]="2";
	Stream_Test_System(LEVEL_AUDIT,
					   4,
					   argv,
					   "test/scratch/blub.dat",
					   "test/scratch/result_log_file",
					   in,
					   out);
	TEST_THROWING_BLOCK_EXIT(Test_System_Exception);

	
	// invalid mask //////////////////////////////////////////////////

	TEST_THROWING_BLOCK_ENTER;
	::std::istringstream in;
	::std::ostringstream out;
	argv[0]="NAME";
	argv[1]="run"; 
	argv[2]="----"; // <-
	argv[3]="2";
	Stream_Test_System(LEVEL_AUDIT,
					   4,
					   argv,
					   "test/scratch/blub.dat",
					   "test/scratch/result_log_file",
					   in,
					   out);
	TEST_THROWING_BLOCK_EXIT(Test_System_Exception);

	// invalid level for the command 

	TEST_THROWING_BLOCK_ENTER;
	::std::istringstream in;
	::std::ostringstream out;
	argv[0]="NAME";
	argv[1]="run"; 
	argv[2]="/*";
 	argv[3]="10"; // <-
	Stream_Test_System(LEVEL_AUDIT,
					   4,
					   argv,
					   "test/scratch/blub.dat",
					   "test/scratch/result_log_file",
					   in,
					   out);
	TEST_THROWING_BLOCK_EXIT(Test_System_Exception);
	
}


TEST_COMPONENT_TEST_NAMESPACE_END;
TEST_NAMESPACE_END;
UNITTEST_NAMESPACE_END;
DIAGNOSTICS_NAMESPACE_END;

TEST_SUITE_BEGIN;
TEST_NORMAL_CASE(&incorrect_construction,LEVEL_PROD);
TEST_SUITE_END;

STREAM_TEST_SYSTEM_MAIN;
