/**
 * @file library/interface/macros/block_annotation.t.cpp @brief
 * [LEVEL: alpha] testing @ref DIAGNOSTICS_BASE_BLOCK_ENTER and @ref
 * DIAGNOSTICS_BASE_BLOCK_EXIT
 *
 * $Id: block_annotation.t.cpp,v 1.6 2003/06/09 23:21:24 christian Exp $
 *
 * @author Christian Schallhart
 */

#include <diagnostics/unittest.hpp>

// component
#include <diagnostics/macros/block_annotation.hpp>

// used component
#include <diagnostics/frame/logging_config.hpp>

// backdoor
#include "library/source/unittest/test_system/current_test_logger.hpp"

// test support
#include "library/source/util/dummy_logger.ts.hpp"
#include "library/source/util/assert_record.ts.hpp"

#define TEST_COMPONENT_NAME block_annotation
#define TEST_COMPONENT_NAMESPACE diagnostics


DIAGNOSTICS_NAMESPACE_BEGIN;
TEST_NAMESPACE_BEGIN;
TEST_COMPONENT_TEST_NAMESPACE_BEGIN;
using namespace unittest;
using ::diagnostics::unittest::internal::Current_Test_Logger;


#define AC_THROW(LEVEL,NAME,WHAT) throw NAME(WHAT)
#define AC_NOOP(LEVEL,NAME,WHAT) ((void)0)

void block_guard(Test_Data & data)
{
    // never mind the leak 
    Dummy_Logger * logger=new Dummy_Logger;
    Dummy_Logger::Records_t & records(logger->records());
    typedef Dummy_Logger::Records_t::iterator Iter_t;

    Logging_Config::register_logger(logger);


    TEST_NO_IMPLICIT_LOGGING_ENTER;
    using ::diagnostics::internal::Block_Guard;
    {
	Block_Guard<TYPE_TRACE,TYPE_TRACE_BINARY,LEVEL_PROD,0,1> guard("name","what","base","file");
    }
    {
	Block_Guard<TYPE_BLOCK_ENTER,TYPE_BLOCK_EXIT,LEVEL_DEBUG,0,2> guard("name1","what1","base1","file1");
    }

    {
	Block_Guard<TYPE_TRACE,TYPE_TRACE_BINARY,LEVEL_PROD,0,1> guard("name","what","base","file");
	Block_Guard<TYPE_BLOCK_ENTER,TYPE_BLOCK_EXIT,LEVEL_DEBUG,0,2> guard1("name1","what1","base1","file1");
    }
    TEST_NO_IMPLICIT_LOGGING_EXIT;

    Logging_Config::unregister_logger(logger);

    // checking
    Iter_t current(records.begin()); 
    TEST_ASSERT(Test_Exception,current->type()==TYPE_LOG_OPEN);
    ++current;

    TEST_ASSERT_RECORD(LEVEL_PROD,TYPE_TRACE,"name","what","base","file",1);
    ++current;
    TEST_ASSERT_RECORD(LEVEL_PROD,TYPE_TRACE_BINARY,"name","what","base","file",1);
    ++current;

    TEST_ASSERT_RECORD(LEVEL_DEBUG,TYPE_BLOCK_ENTER,"name1","what1","base1","file1",2);
    ++current;
    TEST_ASSERT_RECORD(LEVEL_DEBUG,TYPE_BLOCK_EXIT,"name1","what1","base1","file1",2);
    ++current;

    TEST_ASSERT_RECORD(LEVEL_PROD,TYPE_TRACE,"name","what","base","file",1);
    ++current;
    TEST_ASSERT_RECORD(LEVEL_DEBUG,TYPE_BLOCK_ENTER,"name1","what1","base1","file1",2);
    ++current;
    TEST_ASSERT_RECORD(LEVEL_DEBUG,TYPE_BLOCK_EXIT,"name1","what1","base1","file1",2);
    ++current;
    TEST_ASSERT_RECORD(LEVEL_PROD,TYPE_TRACE_BINARY,"name","what","base","file",1);
    ++current;

    TEST_ASSERT(Test_Exception,current->type()==TYPE_LOG_CLOSE);
    TEST_ASSERT(Test_Exception,current+1==records.end()); 
    delete logger;

}


void block_guard_macro(Test_Data & data)
{
    // never mind the leak 
    Dummy_Logger * logger=new Dummy_Logger;
    Dummy_Logger::Records_t & records(logger->records());
    typedef Dummy_Logger::Records_t::iterator Iter_t;

    Logging_Config::register_logger(logger);


    TEST_NO_IMPLICIT_LOGGING_ENTER;
    using ::diagnostics::internal::Block_Guard;
    {
	DIAGNOSTICS_BASE_BLOCK_GUARD(LEVEL_PROD,TYPE_TRACE,TYPE_TRACE_BINARY,10,"name","what");
    }
    {
	DIAGNOSTICS_BASE_BLOCK_GUARD(LEVEL_DEBUG,TYPE_BLOCK_ENTER,TYPE_BLOCK_EXIT,1000,"name1","what1");
    }

    {
	DIAGNOSTICS_BASE_BLOCK_GUARD(LEVEL_PROD,TYPE_TRACE,TYPE_TRACE_BINARY,10,"name","what"); 
	{
	    DIAGNOSTICS_BASE_BLOCK_GUARD(LEVEL_DEBUG,TYPE_BLOCK_ENTER,TYPE_BLOCK_EXIT,1000,"name1","what1");
	}
    }
    TEST_NO_IMPLICIT_LOGGING_EXIT;

    Logging_Config::unregister_logger(logger);

    // checking
    Iter_t current(records.begin()); 
    TEST_ASSERT(Test_Exception,current->type()==TYPE_LOG_OPEN);
    ++current;

    TEST_ASSERT_RECORD1(LEVEL_PROD,TYPE_TRACE,"name","what");
    ++current;
    TEST_ASSERT_RECORD1(LEVEL_PROD,TYPE_TRACE_BINARY,"name","what");
    ++current;

    TEST_ASSERT_RECORD1(LEVEL_DEBUG,TYPE_BLOCK_ENTER,"name1","what1");
    ++current;
    TEST_ASSERT_RECORD1(LEVEL_DEBUG,TYPE_BLOCK_EXIT,"name1","what1");
    ++current;

    TEST_ASSERT_RECORD1(LEVEL_PROD,TYPE_TRACE,"name","what");
    ++current;
    TEST_ASSERT_RECORD1(LEVEL_DEBUG,TYPE_BLOCK_ENTER,"name1","what1");
    ++current;
    TEST_ASSERT_RECORD1(LEVEL_DEBUG,TYPE_BLOCK_EXIT,"name1","what1");
    ++current;
    TEST_ASSERT_RECORD1(LEVEL_PROD,TYPE_TRACE_BINARY,"name","what");
    ++current;

    TEST_ASSERT(Test_Exception,current->type()==TYPE_LOG_CLOSE);
    TEST_ASSERT(Test_Exception,current+1==records.end()); 
    delete logger;

}


void block_enter_exit(Test_Data & data)
{
    // never mind the leak 
    Dummy_Logger * logger=new Dummy_Logger;
    Dummy_Logger::Records_t & records(logger->records());
    typedef Dummy_Logger::Records_t::iterator Iter_t;

    Logging_Config::register_logger(logger);

    TEST_NO_IMPLICIT_LOGGING_ENTER;
    DIAGNOSTICS_BASE_BLOCK_ENTER(LEVEL_AUDIT,TYPE_BLOCK_ENTER,TYPE_BLOCK_EXIT,10,"name","what");
    DIAGNOSTICS_BASE_BLOCK_ENTER(LEVEL_DEBUG,TYPE_METHOD_ENTER,TYPE_METHOD_EXIT,1000,"name1","what1");
    DIAGNOSTICS_BASE_BLOCK_EXIT;
    DIAGNOSTICS_BASE_BLOCK_EXIT;
    TEST_NO_IMPLICIT_LOGGING_EXIT;

    Logging_Config::unregister_logger(logger);

    // checking
    Iter_t current(records.begin()); 
    TEST_ASSERT(Test_Exception,current->type()==TYPE_LOG_OPEN);
    ++current;

    TEST_ASSERT_RECORD1(LEVEL_AUDIT,TYPE_BLOCK_ENTER,"name","what");
    ++current;
    TEST_ASSERT_RECORD1(LEVEL_DEBUG,TYPE_METHOD_ENTER,"name1","what1");
    ++current;
    TEST_ASSERT_RECORD1(LEVEL_DEBUG,TYPE_METHOD_EXIT,"name1","what1");
    ++current;
    TEST_ASSERT_RECORD1(LEVEL_AUDIT,TYPE_BLOCK_EXIT,"name","what");
    ++current;


    TEST_ASSERT(Test_Exception,current->type()==TYPE_LOG_CLOSE);
    TEST_ASSERT(Test_Exception,current+1==records.end()); 
    	    
    delete logger;

}

TEST_COMPONENT_TEST_NAMESPACE_END;
TEST_NAMESPACE_END;
DIAGNOSTICS_NAMESPACE_END;

TEST_SUITE_BEGIN;
TEST_NORMAL_CASE(&block_guard,LEVEL_PROD);
TEST_NORMAL_CASE(&block_guard_macro,LEVEL_PROD);
TEST_NORMAL_CASE(&block_enter_exit,LEVEL_PROD);
TEST_SUITE_END;

LOCAL_TEST_SYSTEM_BACKEND;

