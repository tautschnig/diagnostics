/*
 * Diagnostics - A Framework for Program Monitoring and Diagnostics
 * Copyright (C) 2002-2005 Christian Schallhart
 *
 * For permission to use, modify, copy, or distribute this software,
 * contact the author (christian@schallhart.net). 
 */

/**
 * @file library/interface/unittest/local_test_system_backend.cpp
 *
 * @brief [LEVEL: alpha] implementation of @ref diagnostics::unittest::Local_Test_System_Backend
 *
 * $Id: local_test_system_backend.cpp,v 1.2 2005/06/23 09:54:31 esdentem Exp $
 * 
 * @author Christian Schallhart
 */

#include <diagnostics/unittest/local_test_system_backend.hpp>

#include <diagnostics/frame/logging_config.hpp>
#include <diagnostics/frame/logging_facility.hpp>
#include <diagnostics/frame/logging_config_exception.hpp>
#include <diagnostics/logger/intending_file_logger.hpp>


#include <diagnostics/unittest/build_test_suite.hpp>
#include <diagnostics/unittest/test_exception.hpp>

#include <diagnostics/unittest/test_system/local_test_system.hpp>
#include <diagnostics/unittest/test_system/test_logger_wrapper.hpp>


DIAGNOSTICS_NAMESPACE_BEGIN;
UNITTEST_NAMESPACE_BEGIN;

void Local_Test_System_Backend::set_initial_loggers(::std::vector<Logger *> & loggers) 
{ 
    Test_Logger_Wrapper * const wrapper(new Test_Logger_Wrapper);
    wrapper->attach(new Intending_File_Logger("test/diagnostic.log"));
    loggers.push_back(wrapper); 
} 


int Local_Test_System_Backend::main(int const argc,char const * const * const argv,int const debug_level) 
{
    int result(0);
    try 
	{
	    Logging_Config::init();
	    Local_Test_System test_system(static_cast<Level_t>(debug_level), 
					  argc,argv,"test/test.dat","test/result.log"); 
	    test_system.add(build_test_suite()); 
	    test_system.run(); 

	} 
    catch(::diagnostics::Exception & e) { 
		DIAGNOSTICS_PANIC_LOG(::std::string("excep.name=\"")+e.name()+"\" execp.what=\""+e.what()+"\"");
		DIAGNOSTICS_BASE_LOG(LEVEL_PROD,TYPE_UNEXPECTED_EXCEPTION,0,
							 ::std::string("excep.name=\"")+e.name()+"\" execp.what=\""+e.what()+"\"");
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
// vim:ts=4:sw=4
