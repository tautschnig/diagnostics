/**
 * @file library/interface/macros/throwing_block_annotation.t.cpp
 * @brief [LEVEL: alpha] testing @ref
 * DIAGNOSTICS_BASE_THROWING_BLOCK_ENTER and @ref
 * DIAGNOSTICS_BASE_THROWING_BLOCK_EXIT
 *
 * $Id: throwing_block_annotation.t.cpp,v 1.1 2003/05/17 22:55:57 christian Exp $
 *
 * @author Christian Schallhart
 */

#include <diagnostics/unittest.hpp>

// component
#include <diagnostics/macros/throwing_block_annotation.hpp>

// backdoor
#include "library/source/unittest/test_system/current_test_logger.hpp"

// used component
#include "library/source/util/to_string.hpp"

// test support
#include "library/source/util/dummy_logger.ts.hpp"
#include "library/source/util/assert_record.ts.hpp"

#define TEST_COMPONENT_NAME throwing_block_annotation
#define TEST_COMPONENT_NAMESPACE diagnostics


DIAGNOSTICS_NAMESPACE_BEGIN;
TEST_NAMESPACE_BEGIN;
TEST_COMPONENT_TEST_NAMESPACE_BEGIN;
using namespace unittest;
using ::diagnostics::unittest::internal::Current_Test_Logger;

#define NAME(e) (e.name()) 
#define WHAT(e) (e.what())

#define NAME_INT(e) ("int") 
#define WHAT_INT(e) (::diagnostics::internal::to_string(e))


void throwing_block(Test_Data & data)
{
    // never mind the leak 
    Dummy_Logger * logger=new Dummy_Logger;
    Dummy_Logger::Records_t & records(logger->records());
    typedef Dummy_Logger::Records_t::iterator Iter_t;

    Logging_Config::register_logger(logger);

    int caught(0);

    TEST_NO_IMPLICIT_LOGGING_ENTER;
    DIAGNOSTICS_BASE_THROWING_BLOCK_ENTER; //0
    throw 5;
    DIAGNOSTICS_BASE_THROWING_BLOCK_EXIT(LEVEL_PROD,int,false,0, ::diagnostics::Exception,NAME,WHAT);

    DIAGNOSTICS_BASE_THROWING_BLOCK_ENTER;//1
    throw 4.5;
    DIAGNOSTICS_BASE_THROWING_BLOCK_EXIT(LEVEL_DEBUG,int,false,0, ::diagnostics::Exception,NAME,WHAT);

    DIAGNOSTICS_BASE_THROWING_BLOCK_ENTER;//2
    throw Test_Exception("what");
    DIAGNOSTICS_BASE_THROWING_BLOCK_EXIT(LEVEL_AUDIT,int,false,0, ::diagnostics::Exception,NAME,WHAT);

    DIAGNOSTICS_BASE_THROWING_BLOCK_ENTER;//3
    DIAGNOSTICS_BASE_THROWING_BLOCK_EXIT(LEVEL_TEST,int,false,0, ::diagnostics::Exception,NAME,WHAT);

    try {
	DIAGNOSTICS_BASE_THROWING_BLOCK_ENTER;//4
	throw 5;
	DIAGNOSTICS_BASE_THROWING_BLOCK_EXIT(LEVEL_PROD,int,true,0, ::diagnostics::Exception,NAME,WHAT);
    }
    catch(...) {
	++caught;
    }
    
    try {
	DIAGNOSTICS_BASE_THROWING_BLOCK_ENTER;//5
	throw 4.5;
	DIAGNOSTICS_BASE_THROWING_BLOCK_EXIT(LEVEL_DEBUG,int,true,0, ::diagnostics::Exception,NAME,WHAT);
    }
    catch(...) {
	++caught;
    }

    try {
	DIAGNOSTICS_BASE_THROWING_BLOCK_ENTER;//6
	throw Test_Exception("what");
	DIAGNOSTICS_BASE_THROWING_BLOCK_EXIT(LEVEL_AUDIT,int,true,0, ::diagnostics::Exception,NAME,WHAT);
    }
    catch(...) {
	++caught;
    }

    DIAGNOSTICS_BASE_THROWING_BLOCK_ENTER;//7
    DIAGNOSTICS_BASE_THROWING_BLOCK_EXIT(LEVEL_TEST,int,true,0, ::diagnostics::Exception,NAME,WHAT);

    DIAGNOSTICS_BASE_THROWING_BLOCK_ENTER;//8
    throw Test_Exception("what");
    DIAGNOSTICS_BASE_THROWING_BLOCK_EXIT(LEVEL_AUDIT,int,false,0, int,NAME_INT,WHAT_INT);

    DIAGNOSTICS_BASE_THROWING_BLOCK_ENTER;//9
    throw Test_Exception("what");
    DIAGNOSTICS_BASE_THROWING_BLOCK_EXIT(LEVEL_DEBUG,int,false,1, int,NAME_INT,WHAT_INT);
    
    TEST_NO_IMPLICIT_LOGGING_EXIT;

    TEST_ASSERT(Test_Exception,caught==3);

    Logging_Config::unregister_logger(logger);

    // checking
    Iter_t current(records.begin()+1); // skip LOG_OPEN


    TEST_ASSERT_RECORD1(LEVEL_DEBUG,TYPE_WRONG_EXCEPTION,"Unknown Exception [expected int]","");//1
    ++current;
    TEST_ASSERT_RECORD1(LEVEL_AUDIT,TYPE_WRONG_EXCEPTION,"Test_Exception [expected int]","what");//2
    ++current;
    TEST_ASSERT_RECORD1(LEVEL_TEST,TYPE_MISSING_EXCEPTION,"int","");//3
    ++current;

    TEST_ASSERT_RECORD1(LEVEL_DEBUG,TYPE_WRONG_EXCEPTION,"Unknown Exception [expected int]","");//5
    ++current;
    TEST_ASSERT_RECORD1(LEVEL_AUDIT,TYPE_WRONG_EXCEPTION,"Test_Exception [expected int]","what");//6
    ++current;
    TEST_ASSERT_RECORD1(LEVEL_TEST,TYPE_MISSING_EXCEPTION,"int","");//7
    ++current;
    TEST_ASSERT_RECORD1(LEVEL_AUDIT,TYPE_WRONG_EXCEPTION,"Unknown Exception [expected int]","");//8
    ++current;
    TEST_ASSERT_RECORD1(LEVEL_DEBUG,TYPE_WRONG_EXCEPTION,"Test_Exception [expected int]","what");//9
    ++current;



    TEST_ASSERT(Test_Exception,current+1==records.end()); // skip LOG_CLOSE
    	    
    delete logger;

}

TEST_COMPONENT_TEST_NAMESPACE_END;
TEST_NAMESPACE_END;
DIAGNOSTICS_NAMESPACE_END;

TEST_SUITE_BEGIN;
TEST_NORMAL_CASE(&throwing_block,LEVEL_PROD);
TEST_SUITE_END;

TEST_SUITE_RUN;

