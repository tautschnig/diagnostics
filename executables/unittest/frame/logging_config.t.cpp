/**
 * @file executables/unittest/frame/logging_config.t.cpp
 * @brief [LEVEL: alpha] testing @ref Logging_Config
 *
 * $Id: logging_config.t.cpp,v 1.2 2003/04/23 23:16:09 christian Exp $
 *
 * @author Christian Schallhart
 *
 * @attention If an error occurs in this test-suite, the whole thing
 * might crash away, or provoced errors (since the logging is in
 * disray) may arise.
 *
 * @attention Logging_Config::init not tested -- but not really a big problem... 
 */
#include <diagnostics/unittest.hpp>

#include <diagnostics/frame/logging_config.hpp>

#include "executables/util/test_logger.hpp"

#include <vector>

TESTING_NAMESPACE_BEGIN;
using namespace diagnostics;
using namespace unittest;

/**
 * @brief registering and unregistering a @ref Logger
 */
void register_unregister(Test_Data & test_data)
{
    Test_Logger * test_logger(new Test_Logger);
    TEST_ASSERT(Test_Exception,test_logger->is_closed()==0);
    TEST_ASSERT(Test_Exception,test_logger->records().size()==0);

    Logging_Config::register_logger(test_logger);
    TEST_ASSERT(Test_Exception,test_logger->is_closed()==0);
    TEST_ASSERT(Test_Exception,test_logger->records().size()==1);
    TEST_ASSERT(Test_Exception,test_logger->records()[0].type()==TYPE_LOG_OPEN);
    
    Logging_Config::unregister_logger(test_logger);
    TEST_ASSERT(Test_Exception,test_logger->is_closed()==0);
    TEST_ASSERT(Test_Exception,test_logger->records().size()==2);
    TEST_ASSERT(Test_Exception,test_logger->records()[1].type()==TYPE_LOG_CLOSE);
}

/**
 * @brief registering and unregistering a @ref Logger twice,
 * unregistering without registering, handing over NULL
 */
void invalid_register_unregister(Test_Data & test_data)
{
    Test_Logger * test_logger(new Test_Logger);
    TEST_ASSERT(Test_Exception,test_logger->is_closed()==0);
    TEST_ASSERT(Test_Exception,test_logger->records().size()==0);

    Logging_Config::register_logger(test_logger);
    TEST_ASSERT(Test_Exception,test_logger->is_closed()==0);
    TEST_ASSERT(Test_Exception,test_logger->records().size()==1);
    TEST_ASSERT(Test_Exception,test_logger->records()[0].type()==TYPE_LOG_OPEN);

    // same logger registered twice
    TEST_THROWING_BLOCK_ENTER;
    Logging_Config::register_logger(test_logger);    
    TEST_THROWING_BLOCK_EXIT(Logging_Config_Exception);
    // logger unchanged
    TEST_ASSERT(Test_Exception,test_logger->is_closed()==0);
    TEST_ASSERT(Test_Exception,test_logger->records().size()==1);
    TEST_ASSERT(Test_Exception,test_logger->records()[0].type()==TYPE_LOG_OPEN);

    // unregistering... ok
    Logging_Config::unregister_logger(test_logger);
    TEST_ASSERT(Test_Exception,test_logger->is_closed()==0);
    TEST_ASSERT(Test_Exception,test_logger->records().size()==2);
    TEST_ASSERT(Test_Exception,test_logger->records()[1].type()==TYPE_LOG_CLOSE);

    // unregistering a second time
    TEST_THROWING_BLOCK_ENTER;
    Logging_Config::unregister_logger(test_logger);    
    TEST_THROWING_BLOCK_EXIT(Logging_Config_Exception);
    // logger unchanged
    TEST_ASSERT(Test_Exception,test_logger->is_closed()==0);
    TEST_ASSERT(Test_Exception,test_logger->records().size()==2);
    TEST_ASSERT(Test_Exception,test_logger->records()[1].type()==TYPE_LOG_CLOSE);

    // registering a NULL pointer
    TEST_THROWING_BLOCK_ENTER;
    Logging_Config::register_logger(NULL);    
    TEST_THROWING_BLOCK_EXIT(Logging_Config_Exception);

    // unregistering a NULL pointer
    TEST_THROWING_BLOCK_ENTER;
    Logging_Config::unregister_logger(NULL);    
    TEST_THROWING_BLOCK_EXIT(Logging_Config_Exception);
}


TESTING_NAMESPACE_END;


TEST_SUITE_BEGIN("Logging_Config");
using namespace testing;
NORMAL_TEST_CASE(&register_unregister,LEVEL_PROD);
ABNORMAL_TEST_CASE(&invalid_register_unregister,LEVEL_PROD);
TEST_SUITE_END;
