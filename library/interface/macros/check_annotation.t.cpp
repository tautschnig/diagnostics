/**
 * @file library/interface/macros/check_annotationt.cpp
 * @brief [LEVEL: alpha] testing @ref DIAGNOSTICS_BASE_CHECK
 *
 * $Id: check_annotation.t.cpp,v 1.1 2003/05/17 21:43:32 christian Exp $
 *
 * @author Christian Schallhart
 */

#include <diagnostics/unittest.hpp>

// component
#include <diagnostics/macros/check_annotation.hpp>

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
using ::diagnostics::internal::to_string;


#define AC_THROW(LEVEL,NAME,WHAT) throw NAME(WHAT)
#define AC_NOOP(LEVEL,NAME,WHAT) ((void)0)

void check(Test_Data & data)
{
    // never mind the leak 
    Dummy_Logger * logger=new Dummy_Logger;
    Dummy_Logger::Records_t & records(logger->records());
    typedef Dummy_Logger::Records_t::iterator Iter_t;

    Logging_Config::register_logger(logger);

    int ok(0);

    TEST_NO_IMPLICIT_LOGGING_ENTER;
    try {
	DIAGNOSTICS_BASE_CHECK(LEVEL_PROD,Test_Exception,2+2==5,"2+2==5",AC_THROW);
    }
    catch(Test_Exception & e){
	if(e.what()=="2+2==5") ++ok;
    }
    
    try {
	DIAGNOSTICS_BASE_CHECK(LEVEL_DEBUG,Test_Exception,2+2==5,"Orwell is alive",AC_THROW);
    }
    catch(Test_Exception & e){
	if(e.what()=="Orwell is alive") ++ok;
    }

    
    DIAGNOSTICS_BASE_CHECK(LEVEL_AUDIT,Test_Exception,2+2==5,"2+2==5",AC_NOOP);
    DIAGNOSTICS_BASE_CHECK(LEVEL_TEST,Test_Exception,2+2==5,"Orwell is alive",AC_NOOP);

    TEST_NO_IMPLICIT_LOGGING_EXIT;

    TEST_ASSERT(Test_Exception,ok==2);

    Logging_Config::unregister_logger(logger);

    // checking
    Iter_t current(records.begin()+1); // skip LOG_OPEN


    TEST_ASSERT_RECORD1(LEVEL_PROD,TYPE_FAILED_CHECK,"Test_Exception","2+2==5");
    ++current;
    TEST_ASSERT_RECORD1(LEVEL_DEBUG,TYPE_FAILED_CHECK,"Test_Exception","Orwell is alive");
    ++current;
    TEST_ASSERT_RECORD1(LEVEL_AUDIT,TYPE_FAILED_CHECK,"Test_Exception","2+2==5");
    ++current;
    TEST_ASSERT_RECORD1(LEVEL_TEST,TYPE_FAILED_CHECK,"Test_Exception","Orwell is alive");
    ++current;


    TEST_ASSERT(Test_Exception,current+1==records.end()); // skip LOG_CLOSE
    	    
    delete logger;

}

TEST_COMPONENT_TEST_NAMESPACE_END;
TEST_NAMESPACE_END;
DIAGNOSTICS_NAMESPACE_END;

TEST_SUITE_BEGIN;
TEST_NORMAL_CASE(&check,LEVEL_PROD);
TEST_SUITE_END;

TEST_SUITE_RUN;

