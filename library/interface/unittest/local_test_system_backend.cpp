/**
 * @file library/interface/unittest/local_test_system_backend.cpp
 *
 * @brief [LEVEL: alpha] implementation of
 * diagnostics/unittest/local_test_system_backend.hpp methods
 *
 * $Id: local_test_system_backend.cpp,v 1.2 2003/05/20 20:40:13 christian Exp $
 * 
 * @author Christian Schallhart
 */

#include <diagnostics/unittest/local_test_system_backend.hpp>

#include <diagnostics/frame/logging_config.hpp>
#include <diagnostics/frame/logging_config_exception.hpp>
#include <diagnostics/logger/file_logger.hpp>

#include <diagnostics/unittest/test_exception.hpp>

#include <diagnostics/unittest/test_system/local_test_system.hpp>


DIAGNOSTICS_NAMESPACE_BEGIN;
UNITTEST_NAMESPACE_BEGIN;
INTERNAL_NAMESPACE_BEGIN;

void local_test_system_backend_set_initial_loggers(::std::vector<Logger *> & loggers) 
{ 
    loggers.push_back(new File_Logger("test/diagnostic.log")); 
} 


int local_test_system_backend_main(int argc,char ** argv,int const debug_level,Test_Suite *const suite)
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

INTERNAL_NAMESPACE_END;
UNITTEST_NAMESPACE_END;
DIAGNOSTICS_NAMESPACE_END;
