/**
 * @file library/interface/macros/throwing_block_annotation.t.cpp
 * @brief [LEVEL: alpha] testing @ref
 * DIAGNOSTICS_BASE_THROWING_BLOCK_ENTER and @ref
 * DIAGNOSTICS_BASE_THROWING_BLOCK_EXIT
 *
 * $Id: throwing_block_annotation.t.cpp,v 1.5 2003/06/09 23:21:35 christian Exp $
 *
 * @author Christian Schallhart
 */

#include <diagnostics/unittest.hpp>

// component
#include <diagnostics/macros/throwing_block_annotation.hpp>

// backdoor
#include "library/source/unittest/test_system/current_test_logger.hpp"

// used component
#include <diagnostics/frame/logging_config.hpp>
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

#define PRED true
#define EMTPY(e) ""
#define EMPTY(e) ""

#define PRED_WHAT(WHAT) (e.what()==WHAT)

#define TEST_CASE(EXPLICIT_TE) \
{ \
    Dummy_Logger * logger=new Dummy_Logger; \
    Dummy_Logger::Records_t & records(logger->records()); \
    typedef Dummy_Logger::Records_t::iterator Iter_t; \
 \
    Logging_Config::register_logger(logger); \
    Iter_t current; \
 \
    if(rethrow){ \
	TEST_THROWING_BLOCK_ENTER; \
	TEST_NO_IMPLICIT_LOGGING_ENTER; \
	DIAGNOSTICS_BASE_THROWING_BLOCK_ENTER;  \
	throw 5; \
	DIAGNOSTICS_BASE_THROWING_BLOCK_EXIT(LEVEL_PROD,10,int,PRED,EMPTY,EMPTY,rethrow,EXPLICIT_TE, ::diagnostics::Exception,NAME,WHAT); \
	TEST_NO_IMPLICIT_LOGGING_EXIT; \
	TEST_THROWING_BLOCK_EXIT(int); \
 \
	current=records.begin();   \
	TEST_CHECK(Test_Exception,current->type()==TYPE_LOG_OPEN);  \
	++current;  \
 \
	TEST_NO_IMPLICIT_LOGGING_ENTER; \
	DIAGNOSTICS_BASE_THROWING_BLOCK_ENTER; \
	DIAGNOSTICS_BASE_THROWING_BLOCK_EXIT(LEVEL_TEST,20,int,PRED,EMPTY,EMPTY,rethrow,EXPLICIT_TE, ::diagnostics::Exception,NAME,WHAT); \
	TEST_NO_IMPLICIT_LOGGING_EXIT; \
 \
	TEST_THROWING_BLOCK_ENTER; \
	TEST_NO_IMPLICIT_LOGGING_ENTER; \
	DIAGNOSTICS_BASE_THROWING_BLOCK_ENTER; \
	throw 5.5f; \
	DIAGNOSTICS_BASE_THROWING_BLOCK_EXIT(LEVEL_DEBUG,30,int,PRED,EMPTY,EMPTY,rethrow,EXPLICIT_TE, ::diagnostics::Exception,NAME,WHAT); \
	TEST_NO_IMPLICIT_LOGGING_EXIT; \
	TEST_THROWING_BLOCK_EXIT(float); \
 \
	TEST_THROWING_BLOCK_ENTER; \
	TEST_NO_IMPLICIT_LOGGING_ENTER;	 \
	DIAGNOSTICS_BASE_THROWING_BLOCK_ENTER; \
	throw Test_Exception("what"); \
	DIAGNOSTICS_BASE_THROWING_BLOCK_EXIT(LEVEL_AUDIT,40,int,PRED,EMPTY,EMPTY,rethrow,EXPLICIT_TE, ::diagnostics::Exception,NAME,WHAT); \
	TEST_NO_IMPLICIT_LOGGING_EXIT; \
	TEST_THROWING_BLOCK_EXIT1(Test_Exception,"what");	 \
 \
	TEST_THROWING_BLOCK_ENTER; \
	TEST_NO_IMPLICIT_LOGGING_ENTER;	 \
	DIAGNOSTICS_BASE_THROWING_BLOCK_ENTER; \
	throw Test_Exception("huhu"); \
	DIAGNOSTICS_BASE_THROWING_BLOCK_EXIT(LEVEL_AUDIT,50,int,PRED,EMPTY,EMPTY,rethrow,EXPLICIT_TE,int,NAME_INT,WHAT_INT); \
	TEST_NO_IMPLICIT_LOGGING_EXIT; \
	TEST_THROWING_BLOCK_EXIT1(Test_Exception,"huhu"); \
 \
	TEST_THROWING_BLOCK_ENTER; \
	TEST_NO_IMPLICIT_LOGGING_ENTER;	 \
	DIAGNOSTICS_BASE_THROWING_BLOCK_ENTER; \
	throw Test_Exception("what"); \
	DIAGNOSTICS_BASE_THROWING_BLOCK_EXIT(LEVEL_AUDIT,60, \
                                             Test_Exception, \
                                             PRED_WHAT("other"), \
                                             NAME, \
                                             WHAT,rethrow,EXPLICIT_TE, ::diagnostics::Exception,NAME,WHAT); \
	TEST_NO_IMPLICIT_LOGGING_EXIT; \
	TEST_THROWING_BLOCK_EXIT1(Test_Exception,"what"); \
    } \
    else { \
	TEST_EXCEPTIONLESS_BLOCK_ENTER; \
	TEST_NO_IMPLICIT_LOGGING_ENTER; \
	DIAGNOSTICS_BASE_THROWING_BLOCK_ENTER;  \
	throw 5; \
	DIAGNOSTICS_BASE_THROWING_BLOCK_EXIT(LEVEL_PROD,10,int,PRED,EMPTY,EMPTY,rethrow,EXPLICIT_TE, ::diagnostics::Exception,NAME,WHAT); \
	TEST_NO_IMPLICIT_LOGGING_EXIT; \
	TEST_EXCEPTIONLESS_BLOCK_EXIT; \
 \
	current=records.begin();   \
	TEST_CHECK(Test_Exception,current->type()==TYPE_LOG_OPEN);  \
	++current;  \
 \
	TEST_NO_IMPLICIT_LOGGING_ENTER; \
	DIAGNOSTICS_BASE_THROWING_BLOCK_ENTER; \
	DIAGNOSTICS_BASE_THROWING_BLOCK_EXIT(LEVEL_TEST,20,int,PRED,EMPTY,EMPTY,rethrow,EXPLICIT_TE, ::diagnostics::Exception,NAME,WHAT); \
	TEST_NO_IMPLICIT_LOGGING_EXIT; \
 \
	TEST_EXCEPTIONLESS_BLOCK_ENTER; \
	TEST_NO_IMPLICIT_LOGGING_ENTER; \
	DIAGNOSTICS_BASE_THROWING_BLOCK_ENTER; \
	throw "bla"; \
	DIAGNOSTICS_BASE_THROWING_BLOCK_EXIT(LEVEL_DEBUG,30,int,PRED,EMPTY,EMPTY,rethrow,EXPLICIT_TE, ::diagnostics::Exception,NAME,WHAT); \
	TEST_NO_IMPLICIT_LOGGING_EXIT; \
	TEST_EXCEPTIONLESS_BLOCK_EXIT; \
 \
	TEST_EXCEPTIONLESS_BLOCK_ENTER; \
	TEST_NO_IMPLICIT_LOGGING_ENTER;	 \
	DIAGNOSTICS_BASE_THROWING_BLOCK_ENTER; \
	throw Test_Exception("what"); \
	DIAGNOSTICS_BASE_THROWING_BLOCK_EXIT(LEVEL_AUDIT,40,int,PRED,EMPTY,EMPTY,rethrow,EXPLICIT_TE, ::diagnostics::Exception,NAME,WHAT); \
	TEST_NO_IMPLICIT_LOGGING_EXIT; \
	TEST_EXCEPTIONLESS_BLOCK_EXIT; \
 \
	TEST_EXCEPTIONLESS_BLOCK_ENTER; \
	TEST_NO_IMPLICIT_LOGGING_ENTER;	 \
	DIAGNOSTICS_BASE_THROWING_BLOCK_ENTER; \
	throw Test_Exception("huhu"); \
	DIAGNOSTICS_BASE_THROWING_BLOCK_EXIT(LEVEL_AUDIT,50,int,PRED,EMPTY,EMPTY,rethrow,EXPLICIT_TE,int,NAME_INT,WHAT_INT); \
	TEST_NO_IMPLICIT_LOGGING_EXIT; \
	TEST_EXCEPTIONLESS_BLOCK_EXIT; \
 \
	TEST_EXCEPTIONLESS_BLOCK_ENTER; \
	TEST_NO_IMPLICIT_LOGGING_ENTER;	 \
	DIAGNOSTICS_BASE_THROWING_BLOCK_ENTER; \
	throw Test_Exception("what"); \
	DIAGNOSTICS_BASE_THROWING_BLOCK_EXIT(LEVEL_AUDIT,60, \
                                             Test_Exception, \
                                             PRED_WHAT("other"), \
                                             NAME, \
                                             WHAT,rethrow,EXPLICIT_TE, ::diagnostics::Exception,NAME,WHAT); \
	TEST_NO_IMPLICIT_LOGGING_EXIT; \
	TEST_EXCEPTIONLESS_BLOCK_EXIT; \
    } \
     \
    Logging_Config::unregister_logger(logger); \
 \
    current=records.begin();   \
    TEST_CHECK(Test_Exception,current->type()==TYPE_LOG_OPEN);  \
    ++current; \
 \
    TEST_ASSERT_RECORD1(LEVEL_TEST,TYPE_MISSING_EXCEPTION,"int",""); \
    ++current; \
    TEST_ASSERT_RECORD1(LEVEL_DEBUG,TYPE_WRONG_EXCEPTION,"Unknown Exception [expected int]",""); \
    ++current; \
    TEST_ASSERT_RECORD1(LEVEL_AUDIT,TYPE_WRONG_EXCEPTION,"Test_Exception [expected int]","what"); \
    ++current; \
    if(EXPLICIT_TE==1) \
      TEST_ASSERT_RECORD1(LEVEL_AUDIT,TYPE_WRONG_EXCEPTION,"Test_Exception [expected int]","huhu"); \
    else  \
      TEST_ASSERT_RECORD1(LEVEL_AUDIT,TYPE_WRONG_EXCEPTION,"Unknown Exception [expected int]",""); \
    ++current; \
    TEST_ASSERT_RECORD1(LEVEL_AUDIT,TYPE_WRONG_EXCEPTION,"Test_Exception","what [does not satisfy (e.what()==\"other\") ]"); \
    ++current; \
 \
    TEST_CHECK(Test_Exception,current->type()==TYPE_LOG_CLOSE); \
    TEST_CHECK(Test_Exception,current+1==records.end()); \
    delete logger; \
 \
}


void no_explicit_te(bool const rethrow)
    TEST_CASE(0)

void explicit_te(bool const rethrow)
    TEST_CASE(1)


void no_explicit_te_rethrow(Test_Data & data)
{
    no_explicit_te(true);
}

void no_explicit_te_nothrow(Test_Data & data)
{
    no_explicit_te(false);
}


void explicit_te_rethrow(Test_Data & data)
{
    explicit_te(true);
}

void explicit_te_nothrow(Test_Data & data)
{
    explicit_te(false);
}


TEST_COMPONENT_TEST_NAMESPACE_END;
TEST_NAMESPACE_END;
DIAGNOSTICS_NAMESPACE_END;

TEST_SUITE_BEGIN;
TEST_NORMAL_CASE(&no_explicit_te_rethrow,LEVEL_PROD);
TEST_NORMAL_CASE(&no_explicit_te_nothrow,LEVEL_PROD);
TEST_NORMAL_CASE(&explicit_te_rethrow,LEVEL_PROD);
TEST_NORMAL_CASE(&explicit_te_nothrow,LEVEL_PROD);
TEST_SUITE_END;

LOCAL_TEST_SYSTEM_BACKEND;

