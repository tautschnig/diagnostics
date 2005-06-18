/*
 * Diagnostics - A Framework for Program Monitoring and Diagnostics
 * Copyright (C) 2002-2005 Christian Schallhart
 *
 * For permission to use, modify, copy, or distribute this software,
 * contact the author (christian@schallhart.net). 
 */

/**
 * @file library/interface/unittest/stream_test_system_main.cpp
 *
 * @brief [LEVEL: alpha] implementation of @ref diagnostics::unittest::Stream_Test_System_Main
 *
 * $Id: stream_test_system_main.cpp,v 1.3 2005/06/18 19:38:41 schallha Exp $
 * 
 * @author Christian Schallhart
 */

#include <diagnostics/unittest/stream_test_system_main.hpp>

#include <diagnostics/frame/logging_config.hpp>
#include <diagnostics/frame/logging_facility.hpp>
#include <diagnostics/frame/logging_config_exception.hpp>
#include <diagnostics/logger/intending_file_logger.hpp>

#include <diagnostics/unittest/test_exception.hpp>

#include <diagnostics/unittest/test_system/stream_test_system.hpp>
#include <diagnostics/unittest/test_system/test_logger_wrapper.hpp>

#include <fstream>
#include <string>

DIAGNOSTICS_NAMESPACE_BEGIN;
UNITTEST_NAMESPACE_BEGIN;

void Stream_Test_System_Main::set_initial_loggers(::std::vector<Logger *> & loggers) 
{ 
    Test_Logger_Wrapper * const wrapper(new Test_Logger_Wrapper);
    wrapper->attach(new Intending_File_Logger("test/diagnostic.log"));
    loggers.push_back(wrapper); 
} 


int Stream_Test_System_Main::main(int const argc,char const * const * const argv,int const debug_level,
								  Test_Suite* (*build_test_suite_ptr)()) 
{
    int result(0);
    try 
	{
	    Logging_Config::init();

		char const * result_log_file_name("test/result.log");
		char const * test_data_file_name("test/test.dat");

		// opening the result log
		::std::ofstream result_log_stream(result_log_file_name,::std::ios::app);
		if(!result_log_stream.good()) 
			throw Test_System_Exception(::std::string("Could not open ") + result_log_file_name);


	    Stream_Test_System test_system(static_cast<Level_t>(debug_level), 
									   argc,argv,test_data_file_name,
									   ::std::cin,
									   ::std::cout,
									   result_log_stream); 
	    test_system.add((*build_test_suite_ptr)()); 
	    test_system.run(); 

	} 
    catch(::diagnostics::Exception & e) { 
		DIAGNOSTICS_PANIC_LOG(::std::string("EXCEPTION=\"")+e.name()+"\" WHAT=\""+e.what()+"\"");
		DIAGNOSTICS_BASE_LOG(LEVEL_PROD,TYPE_UNEXPECTED_EXCEPTION,0,
							 ::std::string("EXCEPTION=\"")+e.name()+"\" WHAT=\""+e.what()+"\"");
		result=-1;
    }
    catch(...) { 
		DIAGNOSTICS_PANIC_LOG("Unknown Exception");
		DIAGNOSTICS_BASE_LOG(LEVEL_PROD,TYPE_UNEXPECTED_EXCEPTION,0,"");
		result=-1;
    }
    return result; 
}


UNITTEST_NAMESPACE_END;
DIAGNOSTICS_NAMESPACE_END;
