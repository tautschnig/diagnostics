/**
 * @file library/interface/unittest/local_test_system_backend.cpp
 *
 * @brief [LEVEL: alpha] implementation of @ref Local_Test_System_Backend
 *
 * $Id: local_test_system_backend.cpp,v 1.4 2003/05/21 11:37:14 christian Exp $
 * 
 * @author Christian Schallhart
 */

#include <diagnostics/unittest/local_test_system_backend.hpp>

#include <diagnostics/frame/logging_config.hpp>
#include <diagnostics/frame/logging_config_exception.hpp>
#include <diagnostics/logger/file_logger.hpp>

#include <diagnostics/unittest/test_exception.hpp>

#include <diagnostics/unittest/test_system/local_test_system.hpp>
#include <diagnostics/unittest/test_system/test_logger_wrapper.hpp>


DIAGNOSTICS_NAMESPACE_BEGIN;
UNITTEST_NAMESPACE_BEGIN;

void Local_Test_System_Backend::set_initial_loggers(::std::vector<Logger *> & loggers) 
{ 
    Test_Logger_Wrapper * const wrapper(new Test_Logger_Wrapper);
    wrapper->attach(new File_Logger("test/diagnostic.log"));
    loggers.push_back(wrapper); 
} 


int Local_Test_System_Backend::main(int argc,char ** argv,int const debug_level,Test_Suite *const suite)
try 
   { 
       Logging_Config::init();
       Local_Test_System test_system(static_cast<Level_t>(debug_level), 
				     argc,argv,"test/test.dat","test/result.log"); 
       test_system.add(suite); 
       test_system.run(); 
       return 0; 
   } 
catch(::diagnostics::unittest::Test_System_Exception & e) 
{ 
    ::std::cerr << "An Error occurred -- caught Test_System_Exception with what '" 
		<< e.what() 
		<< "'" << ::std::endl; 
    return -1;
}
catch(::diagnostics::Logging_Config_Exception & e) 
{ 
    ::std::cerr << "An Error occurred -- caught Logging_Config_Exception with what '" 
		<< e.what() 
		<< "'" << ::std::endl; 
    return -1;
}
catch(...) 
{ 
    ::std::cerr << "An Error occurred -- caught an unknown exception" << ::std::endl; 
    return -1;
}

UNITTEST_NAMESPACE_END;
DIAGNOSTICS_NAMESPACE_END;
