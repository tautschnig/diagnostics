/**
 * @file library/interface/macros/check_annotation.t.cpp
 * @brief [LEVEL: alpha] testing @ref DIAGNOSTICS_BASE_CHECK
 *
 * $Id: check_annotation.t.cpp,v 1.6 2003/06/09 23:21:26 christian Exp $
 *
 * @author Christian Schallhart
 */

#include <diagnostics/unittest.hpp>

// component
#include <diagnostics/macros/check_annotation.hpp>

// used component
#include <diagnostics/frame/logging_config.hpp>

// backdoor
#include "library/source/unittest/test_system/current_test_logger.hpp"

// test support
#include "library/source/util/dummy_logger.ts.hpp"
#include "library/source/util/assert_record.ts.hpp"

#define TEST_COMPONENT_NAME check_annotation
#define TEST_COMPONENT_NAMESPACE diagnostics


DIAGNOSTICS_NAMESPACE_BEGIN;
TEST_NAMESPACE_BEGIN;
TEST_COMPONENT_TEST_NAMESPACE_BEGIN;
using namespace unittest;
using ::diagnostics::unittest::internal::Current_Test_Logger;


#define AC_THROW(LEVEL,CUSTOM,NAME,WHAT) throw NAME(WHAT)
#define AC_NOOP(LEVEL,CUSTOM,NAME,WHAT) ((void)0)

void use_check_throw(bool const succeed,
		      ::std::string const what)
{
    Dummy_Logger * logger=new Dummy_Logger; 
    Dummy_Logger::Records_t & records(logger->records()); 
    typedef Dummy_Logger::Records_t::iterator Iter_t;

    Logging_Config::register_logger(logger);
    if(succeed) {
	TEST_EXCEPTIONLESS_BLOCK_ENTER;
	TEST_NO_IMPLICIT_LOGGING_ENTER;
	DIAGNOSTICS_BASE_CHECK(LEVEL_PROD,0,Test_Exception,succeed,what,AC_THROW);
	DIAGNOSTICS_BASE_CHECK(LEVEL_DEBUG,1,Test_Exception,succeed,what,AC_THROW);
	DIAGNOSTICS_BASE_CHECK(LEVEL_AUDIT,2,Test_Exception,succeed,what,AC_THROW);
	DIAGNOSTICS_BASE_CHECK(LEVEL_TEST,3,Test_Exception,succeed,what,AC_THROW);
	TEST_NO_IMPLICIT_LOGGING_EXIT;
	TEST_EXCEPTIONLESS_BLOCK_EXIT;
    }
    else {
	TEST_THROWING_BLOCK_ENTER;
	TEST_NO_IMPLICIT_LOGGING_ENTER;
	DIAGNOSTICS_BASE_CHECK(LEVEL_PROD,0,Test_Exception,succeed,what,AC_THROW);
	TEST_NO_IMPLICIT_LOGGING_EXIT;
	TEST_THROWING_BLOCK_EXIT1(Test_Exception,what);

	TEST_THROWING_BLOCK_ENTER;
	TEST_NO_IMPLICIT_LOGGING_ENTER;
	DIAGNOSTICS_BASE_CHECK(LEVEL_DEBUG,1,Test_Exception,succeed,what,AC_THROW);
	TEST_NO_IMPLICIT_LOGGING_EXIT;
	TEST_THROWING_BLOCK_EXIT1(Test_Exception,what);

	TEST_THROWING_BLOCK_ENTER;
	TEST_NO_IMPLICIT_LOGGING_ENTER;
	DIAGNOSTICS_BASE_CHECK(LEVEL_AUDIT,2,Test_Exception,succeed,what,AC_THROW);
	TEST_NO_IMPLICIT_LOGGING_EXIT;
	TEST_THROWING_BLOCK_EXIT1(Test_Exception,what);

	TEST_THROWING_BLOCK_ENTER;
	TEST_NO_IMPLICIT_LOGGING_ENTER;
	DIAGNOSTICS_BASE_CHECK(LEVEL_TEST,3,Test_Exception,succeed,what,AC_THROW);
	TEST_NO_IMPLICIT_LOGGING_EXIT;
	TEST_THROWING_BLOCK_EXIT1(Test_Exception,what);
    }
    Logging_Config::unregister_logger(logger);
    
    // checking
    Iter_t current(records.begin()); 
    TEST_ASSERT(Test_Exception,current->type()==TYPE_LOG_OPEN);
    ++current;
    if(!succeed) {
	TEST_ASSERT_RECORD1(LEVEL_PROD,TYPE_FAILED_CHECK,"Test_Exception",what);
	++current;
	TEST_ASSERT_RECORD1(LEVEL_DEBUG,TYPE_FAILED_CHECK,"Test_Exception",what);
	++current;
	TEST_ASSERT_RECORD1(LEVEL_AUDIT,TYPE_FAILED_CHECK,"Test_Exception",what);
	++current;
	TEST_ASSERT_RECORD1(LEVEL_TEST,TYPE_FAILED_CHECK,"Test_Exception",what);
	++current;
    }
    TEST_ASSERT(Test_Exception,current->type()==TYPE_LOG_CLOSE);
    TEST_ASSERT(Test_Exception,current+1==records.end()); 
    
    delete logger;
}


void use_check_nothrow(bool const succeed,
			::std::string const what)
{
    Dummy_Logger * logger=new Dummy_Logger; 
    Dummy_Logger::Records_t & records(logger->records()); 
    typedef Dummy_Logger::Records_t::iterator Iter_t;

    Logging_Config::register_logger(logger);
    TEST_EXCEPTIONLESS_BLOCK_ENTER;
    TEST_NO_IMPLICIT_LOGGING_ENTER;
    DIAGNOSTICS_BASE_CHECK(LEVEL_PROD,0,Test_Exception,succeed,what,AC_NOOP);
    DIAGNOSTICS_BASE_CHECK(LEVEL_DEBUG,1,Test_Exception,succeed,what,AC_NOOP);
    DIAGNOSTICS_BASE_CHECK(LEVEL_AUDIT,2,Test_Exception,succeed,what,AC_NOOP);
    DIAGNOSTICS_BASE_CHECK(LEVEL_TEST,3,Test_Exception,succeed,what,AC_NOOP);
    TEST_NO_IMPLICIT_LOGGING_EXIT;
    TEST_EXCEPTIONLESS_BLOCK_EXIT;
    Logging_Config::unregister_logger(logger);
    
    // checking
    Iter_t current(records.begin()); 
    TEST_ASSERT(Test_Exception,current->type()==TYPE_LOG_OPEN);
    ++current;
    if(!succeed) {
	TEST_ASSERT_RECORD1(LEVEL_PROD,TYPE_FAILED_CHECK,"Test_Exception",what);
	++current;
	TEST_ASSERT_RECORD1(LEVEL_DEBUG,TYPE_FAILED_CHECK,"Test_Exception",what);
	++current;
	TEST_ASSERT_RECORD1(LEVEL_AUDIT,TYPE_FAILED_CHECK,"Test_Exception",what);
	++current;
	TEST_ASSERT_RECORD1(LEVEL_TEST,TYPE_FAILED_CHECK,"Test_Exception",what);
	++current;
    }
    TEST_ASSERT(Test_Exception,current->type()==TYPE_LOG_CLOSE);
    TEST_ASSERT(Test_Exception,current+1==records.end()); 
    
    delete logger;
}


void throw_succeed(Test_Data & data)
{
    use_check_throw(true,"bla");
    use_check_throw(true,"bla1");
}

void throw_fail(Test_Data & data)
{
    use_check_throw(false,"bla");
    use_check_throw(false,"bla1");
}

void nothrow_succeed(Test_Data & data)
{
    use_check_nothrow(true,"bla");
    use_check_nothrow(true,"bla1");
}

void nothrow_fail(Test_Data & data)
{
    use_check_nothrow(false,"bla");
    use_check_nothrow(false,"bla1");
}

TEST_COMPONENT_TEST_NAMESPACE_END;
TEST_NAMESPACE_END;
DIAGNOSTICS_NAMESPACE_END;

TEST_SUITE_BEGIN;
TEST_NORMAL_CASE(&throw_succeed,LEVEL_PROD);
TEST_NORMAL_CASE(&throw_fail,LEVEL_PROD);
TEST_NORMAL_CASE(&nothrow_succeed,LEVEL_PROD);
TEST_NORMAL_CASE(&nothrow_fail,LEVEL_PROD);
TEST_SUITE_END;

LOCAL_TEST_SYSTEM_BACKEND;

