/**
 * @file "library/interface/frame/logging_facility.t.cpp"
 * @brief [LEVEL: alpha] testing @ref Logging_Facility
 *
 * $Id: logging_facility.t.cpp,v 1.9 2003/06/09 23:21:15 christian Exp $
 *
 * @author Christian Schallhart
 *
 * @attention If an error occurs in this test-suite, the whole thing
 * might crash away, or provoced errors (since the logging is in
 * disray) may arise.
 */
#include <diagnostics/unittest.hpp>

#include <diagnostics/frame/logging_facility.hpp>

// used components
#include <diagnostics/frame/logging_config.hpp>
#include <diagnostics/frame/record.hpp>

// test support
#include "library/source/util/dummy_logger.ts.hpp"

#include <vector>

#define TEST_COMPONENT_NAME Logging_Facility
#define TEST_COMPONENT_NAMESPACE diagnostics

DIAGNOSTICS_NAMESPACE_BEGIN;
TEST_NAMESPACE_BEGIN;
TEST_COMPONENT_TEST_NAMESPACE_BEGIN;
using namespace unittest;

/**
 * @brief registering, two log messages, and unregistering a @ref Logger
 */
void register_send_unregister(Test_Data & test_data)
{
    Dummy_Logger * dummy_logger(new Dummy_Logger);
    TEST_ASSERT(Test_Exception,dummy_logger->is_closed()==0);
    TEST_ASSERT(Test_Exception,dummy_logger->records().size()==0);

    Logging_Facility::log(LEVEL_DEBUG,TYPE_TRACE_BINARY,0,"name2","what2","base2","file2",3);
    TEST_ASSERT(Test_Exception,dummy_logger->records().size()==0);

    Logging_Config::register_logger(dummy_logger);
    TEST_ASSERT(Test_Exception,dummy_logger->is_closed()==0);
    TEST_ASSERT(Test_Exception,dummy_logger->records().size()==1);
    TEST_ASSERT(Test_Exception,dummy_logger->records()[0].type()==TYPE_LOG_OPEN);
    
    Logging_Facility::log(LEVEL_AUDIT,TYPE_TRACE,0,"name","what","base","file",1);
    TEST_ASSERT(Test_Exception,dummy_logger->records().size()==2);
    {
	Record const & r(dummy_logger->records()[1]);
	TEST_ASSERT(Test_Exception,r.level()==LEVEL_AUDIT);
	TEST_ASSERT(Test_Exception,r.type()==TYPE_TRACE);
	TEST_ASSERT(Test_Exception,r.custom()==0);
	TEST_ASSERT(Test_Exception,r.name()=="name");
	TEST_ASSERT(Test_Exception,r.what()== "what");
	TEST_ASSERT(Test_Exception,r.base_file_name()=="base");
	TEST_ASSERT(Test_Exception,r.file_name()=="file");
	TEST_ASSERT(Test_Exception,r.line()==1);
    }
    

    Logging_Facility::log(LEVEL_DEBUG,TYPE_TRACE_BINARY,1,"name1","what1","base1","file1",2);
    TEST_ASSERT(Test_Exception,dummy_logger->records().size()==3);
    {
	Record const & r(dummy_logger->records()[2]);
	TEST_ASSERT(Test_Exception,r.level()==LEVEL_DEBUG);
	TEST_ASSERT(Test_Exception,r.type()==TYPE_TRACE_BINARY);
	TEST_ASSERT(Test_Exception,r.custom()==1);
	TEST_ASSERT(Test_Exception,r.name()=="name1");
	TEST_ASSERT(Test_Exception,r.what()== "what1");
	TEST_ASSERT(Test_Exception,r.base_file_name()=="base1");
	TEST_ASSERT(Test_Exception,r.file_name()=="file1");
	TEST_ASSERT(Test_Exception,r.line()==2);
    }

    Logging_Config::unregister_logger(dummy_logger);
    TEST_ASSERT(Test_Exception,dummy_logger->is_closed()==0);
    TEST_ASSERT(Test_Exception,dummy_logger->records().size()==4);
    TEST_ASSERT(Test_Exception,dummy_logger->records()[3].type()==TYPE_LOG_CLOSE);

    Logging_Facility::log(LEVEL_DEBUG,TYPE_TRACE_BINARY,0,"name2","what2","base2","file2",3);
    TEST_ASSERT(Test_Exception,dummy_logger->records().size()==4);
}


void log_1024_1024(Test_Data & data)
{
    for(int i=0;i<1024*1024;++i)
	DIAGNOSTICS_BASE_LOG(LEVEL_PROD,TYPE_TRACE,0,"xxx","YY");
}


TEST_COMPONENT_TEST_NAMESPACE_END;
TEST_NAMESPACE_END;
DIAGNOSTICS_NAMESPACE_END;

TEST_SUITE_BEGIN;
TEST_NORMAL_CASE(&register_send_unregister,LEVEL_PROD);
TEST_NONFCT_CASE(&log_1024_1024,30);
TEST_SUITE_END;

LOCAL_TEST_SYSTEM_BACKEND;
