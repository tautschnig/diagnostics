/**
 * @file executables/unittest/frame/logging_config.t.cpp
 * @brief [LEVEL: alpha] testing @ref Logging_Config
 *
 * $Id: logging_config.t.cpp,v 1.5 2003/04/24 01:17:27 christian Exp $
 *
 * @author Christian Schallhart
 *
 * @attention If an error occurs in this test-suite, the whole thing
 * might crash away, or provoced errors (since the logging is in
 * disray) may arise.
 */
#include <diagnostics/unittest.hpp>

#include <diagnostics/frame/logging_config.hpp>
#include <diagnostics/frame/logging_config_exception.hpp>

#include "executables/util/test_logger.hpp"

#include <vector>

static ::testing::Test_Logger * static_test_logger=NULL;

TESTING_NAMESPACE_BEGIN;
using namespace diagnostics;
using namespace unittest;

/**
 * @brief registering and unregistering a @ref Logger
 */
void register_unregister(Test_Data & test_data)
{
    ::testing::Test_Logger * test_logger(new ::testing::Test_Logger);
    TEST_ASSERT(Test_Exception,test_logger->is_closed()==0);
    TEST_ASSERT(Test_Exception,test_logger->records().size()==0);

    Logging_Config::register_logger(test_logger);
    TEST_ASSERT(Test_Exception,test_logger->is_closed()==0);
    TEST_ASSERT(Test_Exception,test_logger->records().size()==1);
    TEST_ASSERT(Test_Exception,test_logger->records()[0].type()==TYPE_LOG_OPEN);
    // line == 1 iff logger is an initial one 
    TEST_ASSERT(Test_Exception,test_logger->records()[0].line()!=1);
    
    Logging_Config::unregister_logger(test_logger);
    TEST_ASSERT(Test_Exception,test_logger->is_closed()==0);
    TEST_ASSERT(Test_Exception,test_logger->records().size()==2);
    TEST_ASSERT(Test_Exception,test_logger->records()[1].type()==TYPE_LOG_CLOSE);
    // line == 1 iff logger is an final one 
    TEST_ASSERT(Test_Exception,test_logger->records()[0].line()!=1);
}

/**
 * @brief registering and unregistering a @ref Logger twice,
 * unregistering without registering, handing over NULL
 */
void invalid_register_unregister(Test_Data & test_data)
{
    ::testing::Test_Logger * test_logger(new ::testing::Test_Logger);
    TEST_ASSERT(Test_Exception,test_logger->is_closed()==0);
    TEST_ASSERT(Test_Exception,test_logger->records().size()==0);

    Logging_Config::register_logger(test_logger);
    TEST_ASSERT(Test_Exception,test_logger->is_closed()==0);
    TEST_ASSERT(Test_Exception,test_logger->records().size()==1);
    TEST_ASSERT(Test_Exception,test_logger->records()[0].type()==TYPE_LOG_OPEN);
    // line == 1 iff logger is an initial one 
    TEST_ASSERT(Test_Exception,test_logger->records()[0].line()!=1);

    // same logger registered twice
    TEST_THROWING_BLOCK_ENTER;
    Logging_Config::register_logger(test_logger);    
    TEST_THROWING_BLOCK_EXIT(Logging_Config_Exception);
    // logger unchanged
    TEST_ASSERT(Test_Exception,test_logger->is_closed()==0);
    TEST_ASSERT(Test_Exception,test_logger->records().size()==1);

    // unregistering... ok
    Logging_Config::unregister_logger(test_logger);
    TEST_ASSERT(Test_Exception,test_logger->is_closed()==0);
    TEST_ASSERT(Test_Exception,test_logger->records().size()==2);
    TEST_ASSERT(Test_Exception,test_logger->records()[1].type()==TYPE_LOG_CLOSE);
    // line == 1 iff logger is an final one 
    TEST_ASSERT(Test_Exception,test_logger->records()[0].line()!=1);

    // unregistering a second time
    TEST_THROWING_BLOCK_ENTER;
    Logging_Config::unregister_logger(test_logger);    
    TEST_THROWING_BLOCK_EXIT(Logging_Config_Exception);
    // logger unchanged
    TEST_ASSERT(Test_Exception,test_logger->is_closed()==0);
    TEST_ASSERT(Test_Exception,test_logger->records().size()==2);

    // registering a NULL pointer
    TEST_THROWING_BLOCK_ENTER;
    Logging_Config::register_logger(NULL);    
    TEST_THROWING_BLOCK_EXIT(Logging_Config_Exception);

    // unregistering a NULL pointer
    TEST_THROWING_BLOCK_ENTER;
    Logging_Config::unregister_logger(NULL);    
    TEST_THROWING_BLOCK_EXIT(Logging_Config_Exception);
}

/**
 * @brief checking for the registering a ::testing::Test_Logger with @ref
 * Logging_Config::init
 *
 * @note The converse cannot be checked. Even if we would have an
 * explicit shut-down method, we could not shutdown, since we would
 * kick out the ::diagnostics::unittest::Test_Logger (not the
 * ::testing::Test_Logger) -- it has to receive close(), which will
 * cause it to drop the Test_Case at hand. 
 */
void static_init(Test_Data & test_data)
{
    TEST_ASSERT(Test_Exception,static_test_logger->is_closed()==0);
    TEST_ASSERT(Test_Exception,static_test_logger->records().size()==2);

    // initial message
    TEST_ASSERT(Test_Exception,static_test_logger->records()[0].type()==TYPE_LOG_OPEN);
    // line == 1 iff logger is an initial one 
    TEST_ASSERT(Test_Exception,static_test_logger->records()[0].line()==1);
    // testcase opens...
    TEST_ASSERT(Test_Exception,static_test_logger->records()[1].type()==TYPE_TESTCASE_ENTER);
}



TESTING_NAMESPACE_END;


DIAGNOSTICS_NAMESPACE_BEGIN; 
void set_initial_loggers(::std::vector<Logger *> & loggers) 
{ 
  loggers.push_back(new File_Logger(".diagnostic.log")); 
  loggers.push_back(static_test_logger=new ::testing::Test_Logger); 
} 
DIAGNOSTICS_NAMESPACE_END;


/**
 * @brief this is just sick. 
 * 
 * I used the macros to maintain consistency as well as possible with
 * an ordinary Test_Case. I believe it will survive the very next
 * versions. Sooner or later -- it will break.
 */
int main(int argc,char ** argv) 
try 
{
    using namespace testing;

    TEST_INTERNAL_BUILD_TEST_SYSTEM("Logging_Config") ;
    // must be first
    NORMAL_TEST_CASE1(&static_init,LEVEL_PROD,3,false);
    
    NORMAL_TEST_CASE(&register_unregister,LEVEL_PROD);
    ABNORMAL_TEST_CASE(&invalid_register_unregister,LEVEL_PROD);
TEST_SUITE_END;
