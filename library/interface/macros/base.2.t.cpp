/**
 * @file library/interface/macros/base.1.t.cpp
 * @brief [LEVEL: alpha] testing base.hpp
 *
 * $Id: base.2.t.cpp,v 1.1 2003/05/11 15:34:37 christian Exp $
 *
 * @author Christian Schallhart
 *
 * @note This test modifies the root of the Exception hierarchy. 
 */

// using another exception root
#define DIAGNOSTICS_EXCEPTION_TYPE ::diagnostics::testing::Dummy_Exception
#define DIAGNOSTICS_EXCEPTION_WHAT(e) (e.what1())
#define DIAGNOSTICS_EXCEPTION_NAME(e) (e.name1())

#include <diagnostics/unittest.hpp>

// component
#include <diagnostics/macros/base.hpp>

// used components 
#include <diagnostics/frame/logging_config.hpp>
#include <diagnostics/frame/record.hpp>
#include "library/source/util/to_string.hpp"
// (this is DfT component)
#include "library/source/unittest/test_system/current_test_logger.hpp"

// test support
#include "library/source/util/dummy_logger.ts.hpp"

#define TEST_COMPONENT_NAME base_other_root
#define TEST_COMPONENT_NAMESPACE diagnostics

#define TEST_ASSERT_RECORD(LEVEL,TYPE,NAME,WHAT,BASE,FILE,LINE) {\
    TEST_ASSERT(Test_Exception,current->level()==LEVEL); \
    TEST_ASSERT(Test_Exception,current->type()==TYPE); \
    TEST_ASSERT(Test_Exception,current->name()==NAME); \
    TEST_ASSERT(Test_Exception,current->what()==WHAT); \
    TEST_ASSERT(Test_Exception,current->base_file_name()==BASE); \
    TEST_ASSERT(Test_Exception,current->file_name()==FILE); \
    TEST_ASSERT(Test_Exception,current->line()==LINE) } 

#define TEST_ASSERT_RECORD1(LEVEL,TYPE,NAME,WHAT) {\
    TEST_ASSERT(Test_Exception,current->level()==LEVEL); \
    TEST_ASSERT(Test_Exception,current->type()==TYPE); \
    TEST_ASSERT(Test_Exception,current->name()==NAME); \
    TEST_ASSERT(Test_Exception,current->what()==WHAT); }



DIAGNOSTICS_NAMESPACE_BEGIN;
TEST_NAMESPACE_BEGIN;

class Dummy_Exception 
{
public:
    inline Dummy_Exception(::std::string const & what) 
	: m_what(what)
    {
    }
    char const * name1() const
    {
	return "Dummy_Exception";
    }

    ::std::string const & what1() const
    {
	return m_what;
    }

private:
    ::std::string m_what;
};


TEST_COMPONENT_TEST_NAMESPACE_BEGIN;
using namespace unittest;
using ::diagnostics::unittest::internal::Current_Test_Logger;
using ::diagnostics::internal::to_string;

void assert_check(Test_Data & data)
{
    // never mind the leak 
    Dummy_Logger * logger=new Dummy_Logger;
    Dummy_Logger::Records_t & records(logger->records());
    typedef Dummy_Logger::Records_t::iterator Iter_t;

    Logging_Config::register_logger(logger);

    TEST_NO_IMPLICIT_LOGGING_ENTER;
    try {
	DIAGNOSTICS_BASE_ASSERT(LEVEL_PROD,Test_Exception,2+2==5);
    }
    catch(...){
    }

    try {
	DIAGNOSTICS_BASE_ASSERT1(LEVEL_DEBUG,Test_Exception,2+2==5,"Orwell is alive");
    }
    catch(...){
    }


    try {
	DIAGNOSTICS_BASE_CHECK(LEVEL_AUDIT,Test_Exception,2+2==5);
    }
    catch(...){
    }

    try {
	DIAGNOSTICS_BASE_CHECK1(LEVEL_TEST,Test_Exception,2+2==5,"Orwell is alive");
    }
    catch(...){
    }

    TEST_NO_IMPLICIT_LOGGING_EXIT;

    Logging_Config::unregister_logger(logger);

    // checking
    Iter_t current(records.begin()+1); // skip LOG_OPEN


    TEST_ASSERT_RECORD1(LEVEL_PROD,TYPE_FAILED_ASSERTION,"Test_Exception","2+2==5");
    ++current;
    TEST_ASSERT_RECORD1(LEVEL_DEBUG,TYPE_FAILED_ASSERTION,"Test_Exception","Orwell is alive");
    ++current;
    TEST_ASSERT_RECORD1(LEVEL_AUDIT,TYPE_FAILED_CHECK,"Test_Exception","2+2==5");
    ++current;
    TEST_ASSERT_RECORD1(LEVEL_TEST,TYPE_FAILED_CHECK,"Test_Exception","Orwell is alive");
    ++current;


    TEST_ASSERT(Test_Exception,current+1==records.end()); // skip LOG_CLOSE
    	    
    delete logger;

}

void exceptionless_block(Test_Data & data)
{
    TEST_ASSERT(Test_Exception,DIAGNOSTICS_HANDLE_TEST_EXCEPTION_EXPLICITLY==1);

    // never mind the leak 
    Dummy_Logger * logger=new Dummy_Logger;
    Dummy_Logger::Records_t & records(logger->records());
    typedef Dummy_Logger::Records_t::iterator Iter_t;

    Logging_Config::register_logger(logger);

    int caught(0);

    TEST_NO_IMPLICIT_LOGGING_ENTER;
    DIAGNOSTICS_BASE_EXCEPTIONLESS_BLOCK_ENTER;
    DIAGNOSTICS_BASE_EXCEPTIONLESS_BLOCK_EXIT(LEVEL_PROD,false);

    DIAGNOSTICS_BASE_EXCEPTIONLESS_BLOCK_ENTER;
    throw Test_Exception("what");
    DIAGNOSTICS_BASE_EXCEPTIONLESS_BLOCK_EXIT(LEVEL_PROD,false);

    DIAGNOSTICS_BASE_EXCEPTIONLESS_BLOCK_ENTER;
    throw Dummy_Exception("what");
    DIAGNOSTICS_BASE_EXCEPTIONLESS_BLOCK_EXIT(LEVEL_DEBUG,false);

    try {
	DIAGNOSTICS_BASE_EXCEPTIONLESS_BLOCK_ENTER;
	throw 5;
	DIAGNOSTICS_BASE_EXCEPTIONLESS_BLOCK_EXIT(LEVEL_TEST,true);
    }
    catch(...){
	++caught;
    }
    TEST_NO_IMPLICIT_LOGGING_EXIT;

    TEST_ASSERT(Test_Exception,caught==1);

    Logging_Config::unregister_logger(logger);

    // checking
    Iter_t current(records.begin()+1); // skip LOG_OPEN


    TEST_ASSERT_RECORD1(LEVEL_PROD,TYPE_UNEXPECTED_EXCEPTION,"Test_Exception","what");
    ++current;
    TEST_ASSERT_RECORD1(LEVEL_DEBUG,TYPE_UNEXPECTED_EXCEPTION,"Dummy_Exception","what");
    ++current;
    TEST_ASSERT_RECORD1(LEVEL_TEST,TYPE_UNEXPECTED_EXCEPTION,"Unknown Exception","");
    ++current;


    TEST_ASSERT(Test_Exception,current+1==records.end()); // skip LOG_CLOSE
    	    
    delete logger;

}



void throwing_block(Test_Data & data)
{
    // never mind the leak 
    Dummy_Logger * logger=new Dummy_Logger;
    Dummy_Logger::Records_t & records(logger->records());
    typedef Dummy_Logger::Records_t::iterator Iter_t;

    Logging_Config::register_logger(logger);

    int caught(0);

    TEST_NO_IMPLICIT_LOGGING_ENTER;
    DIAGNOSTICS_BASE_THROWING_BLOCK_ENTER;
    throw 5;
    DIAGNOSTICS_BASE_THROWING_BLOCK_EXIT(LEVEL_PROD,int,false);

    DIAGNOSTICS_BASE_THROWING_BLOCK_ENTER;
    throw 4.5;
    DIAGNOSTICS_BASE_THROWING_BLOCK_EXIT(LEVEL_DEBUG,int,false);

    DIAGNOSTICS_BASE_THROWING_BLOCK_ENTER;
    throw Dummy_Exception("what");
    DIAGNOSTICS_BASE_THROWING_BLOCK_EXIT(LEVEL_DEBUG,int,false);

    DIAGNOSTICS_BASE_THROWING_BLOCK_ENTER;
    throw Test_Exception("what");
    DIAGNOSTICS_BASE_THROWING_BLOCK_EXIT(LEVEL_AUDIT,int,false);

    DIAGNOSTICS_BASE_THROWING_BLOCK_ENTER;
    DIAGNOSTICS_BASE_THROWING_BLOCK_EXIT(LEVEL_TEST,int,false);

    try {
	DIAGNOSTICS_BASE_THROWING_BLOCK_ENTER;
	throw 5;
	DIAGNOSTICS_BASE_THROWING_BLOCK_EXIT(LEVEL_PROD,int,true);
    }
    catch(...) {
	++caught;
    }
    
    try {
	DIAGNOSTICS_BASE_THROWING_BLOCK_ENTER;
	throw 4.5;
	DIAGNOSTICS_BASE_THROWING_BLOCK_EXIT(LEVEL_DEBUG,int,true);
    }
    catch(...) {
	++caught;
    }

    try {
	DIAGNOSTICS_BASE_THROWING_BLOCK_ENTER;
	throw Dummy_Exception("what");
	DIAGNOSTICS_BASE_THROWING_BLOCK_EXIT(LEVEL_AUDIT,int,true);
    }
    catch(...) {
	++caught;
    }

    try {
	DIAGNOSTICS_BASE_THROWING_BLOCK_ENTER;
	throw Test_Exception("what");
	DIAGNOSTICS_BASE_THROWING_BLOCK_EXIT(LEVEL_AUDIT,int,true);
    }
    catch(...) {
	++caught;
    }

    DIAGNOSTICS_BASE_THROWING_BLOCK_ENTER;
    DIAGNOSTICS_BASE_THROWING_BLOCK_EXIT(LEVEL_TEST,int,true);

    
    TEST_NO_IMPLICIT_LOGGING_EXIT;

    TEST_ASSERT(Test_Exception,caught==4);

    Logging_Config::unregister_logger(logger);

    // checking
    Iter_t current(records.begin()+1); // skip LOG_OPEN

    TEST_ASSERT_RECORD1(LEVEL_DEBUG,TYPE_WRONG_EXCEPTION,"Unknown Exception [expected int]","");
    ++current;
    TEST_ASSERT_RECORD1(LEVEL_DEBUG,TYPE_WRONG_EXCEPTION,"Dummy_Exception [expected int]","what");
    ++current;
    TEST_ASSERT_RECORD1(LEVEL_AUDIT,TYPE_WRONG_EXCEPTION,"Test_Exception [expected int]","what");
    ++current;
    TEST_ASSERT_RECORD1(LEVEL_TEST,TYPE_MISSING_EXCEPTION,"int","");
    ++current;

    TEST_ASSERT_RECORD1(LEVEL_DEBUG,TYPE_WRONG_EXCEPTION,"Unknown Exception [expected int]","");
    ++current;
    TEST_ASSERT_RECORD1(LEVEL_AUDIT,TYPE_WRONG_EXCEPTION,"Dummy_Exception [expected int]","what");
    ++current;
    TEST_ASSERT_RECORD1(LEVEL_AUDIT,TYPE_WRONG_EXCEPTION,"Test_Exception [expected int]","what");
    ++current;
    TEST_ASSERT_RECORD1(LEVEL_TEST,TYPE_MISSING_EXCEPTION,"int","");
    ++current;



    TEST_ASSERT(Test_Exception,current+1==records.end()); // skip LOG_CLOSE
    	    
    delete logger;

}

class Dummy_Class_With_Invariance
{
    typedef Dummy_Class_With_Invariance Self;
public:
    Dummy_Class_With_Invariance() 
	: m_class_invariance_called(0),
	  m_throw(false)
    {
    }

    void a_method()
    {
	m_throw=false;
	::diagnostics::internal::Class_Invariance_Guard<Self>(this,&Self::m_class_invariance);
    }
    

    void another_method()
    {
	m_throw=false;
	DIAGNOSTICS_BASE_CLASS_INVARIANCE_ENTER;
	DIAGNOSTICS_BASE_CLASS_INVARIANCE_EXIT;

    }

    void returning_method()
    {
	m_throw=false;
	DIAGNOSTICS_BASE_CLASS_INVARIANCE_ENTER;
	return;
	m_throw=true;
	DIAGNOSTICS_BASE_CLASS_INVARIANCE_EXIT;

    }


    void throwing_method()
    {
	DIAGNOSTICS_BASE_CLASS_INVARIANCE_ENTER;
	m_throw=true;
	throw Test_Exception("Method throwing");
	DIAGNOSTICS_BASE_CLASS_INVARIANCE_EXIT;
    }

    void throwing_invariance()
    {
	m_throw=false;
	DIAGNOSTICS_BASE_CLASS_INVARIANCE_ENTER;
	m_throw=true;
	DIAGNOSTICS_BASE_CLASS_INVARIANCE_EXIT;
    }


    void m_class_invariance() const
    {
	++m_class_invariance_called;
	if(m_throw) throw Dummy_Exception("Invariance throwing");
    }
    mutable int m_class_invariance_called;

    bool m_throw;
};


void class_invariance(Test_Data & data)
{
    Dummy_Class_With_Invariance d;
    TEST_ASSERT(Test_Exception,d.m_class_invariance_called==0);

    d.a_method();
    TEST_ASSERT(Test_Exception,d.m_class_invariance_called==2);

    d.another_method();
    TEST_ASSERT(Test_Exception,d.m_class_invariance_called==4);


    // a returning method
    d.returning_method();
    TEST_ASSERT(Test_Exception,d.m_class_invariance_called==6);


    // method throws, invariance is violated, too
    bool caught(false);
    try {
	d.throwing_method();
    }
    catch(Test_Exception & e){
	caught=true;
	TEST_ASSERT(Test_Exception,e.what()=="Method throwing");
    }
    TEST_ASSERT(Test_Exception,caught==true);
    TEST_ASSERT(Test_Exception,d.m_class_invariance_called==8);

    // catching a violation of the invariance
    caught=false;
    try {
	d.throwing_invariance();
    }
    catch(Dummy_Exception & e){
	caught=true;
	TEST_ASSERT(Test_Exception,e.what1()=="Invariance throwing");
    }
    TEST_ASSERT(Test_Exception,caught==true);
    TEST_ASSERT(Test_Exception,d.m_class_invariance_called==10);

}


TEST_COMPONENT_TEST_NAMESPACE_END;
TEST_NAMESPACE_END;
DIAGNOSTICS_NAMESPACE_END;

TEST_SUITE_BEGIN;
TEST_NORMAL_CASE(&exceptionless_block,LEVEL_PROD);
TEST_NORMAL_CASE(&throwing_block,LEVEL_PROD);
TEST_NORMAL_CASE(&class_invariance,LEVEL_PROD);
TEST_SUITE_END;

TEST_SUITE_RUN;
