/**
 * @file library/interface/macros/invariance_annotation.t.cpp
 * @brief [LEVEL: alpha] testing @ref
 * DIAGNOSTICS_BASE_CLASS_INVARIANCE_ENTER and @ref
 * DIAGNOSTICS_BASE_CLASS_INVARIANCE_EXIT
 *
 * $Id: invariance_annotation.t.cpp,v 1.2 2003/05/18 00:29:36 christian Exp $
 *
 * @author Christian Schallhart
 */

#include <diagnostics/unittest.hpp>

// component
#include <diagnostics/macros/invariance_annotation.hpp>

// backdoor
#include "library/source/unittest/test_system/current_test_logger.hpp"

// used component
#include "library/source/util/to_string.hpp"

// test support
#include "library/source/util/dummy_logger.ts.hpp"
#include "library/source/util/assert_record.ts.hpp"

#define TEST_COMPONENT_NAME invariance_annotation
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
	DIAGNOSTICS_BASE_CLASS_INVARIANCE_EXIT(LEVEL_AUDIT,0,::diagnostics::Exception,NAME,WHAT);

    }

    void returning_method()
    {
	m_throw=false;
	DIAGNOSTICS_BASE_CLASS_INVARIANCE_ENTER;
	return;
	m_throw=true;
	DIAGNOSTICS_BASE_CLASS_INVARIANCE_EXIT(LEVEL_AUDIT,0,::diagnostics::Exception,NAME,WHAT);
    }


    void throwing_method()
    {
	m_throw=false;
	DIAGNOSTICS_BASE_CLASS_INVARIANCE_ENTER;
	m_throw=true;
	throw Test_Exception("Method throwing");
	DIAGNOSTICS_BASE_CLASS_INVARIANCE_EXIT(LEVEL_AUDIT,0,::diagnostics::Exception,NAME,WHAT);
    }

    void throwing_method1()
    {
	m_throw=false;
	DIAGNOSTICS_BASE_CLASS_INVARIANCE_ENTER;
	m_throw=true;
	throw Test_Exception("Method throwing");
	DIAGNOSTICS_BASE_CLASS_INVARIANCE_EXIT(LEVEL_AUDIT,1,int,NAME_INT,WHAT_INT);
    }

    void throwing_invariance()
    {
	m_throw=false;
	DIAGNOSTICS_BASE_CLASS_INVARIANCE_ENTER;
	m_throw=true;
	DIAGNOSTICS_BASE_CLASS_INVARIANCE_EXIT(LEVEL_AUDIT,0,::diagnostics::Exception,NAME,WHAT);
    }


    void m_class_invariance() const
    {
	++m_class_invariance_called;
	if(m_throw) throw Test_Exception("Invariance throwing");
    }
    mutable int m_class_invariance_called;

    bool m_throw;
};


void class_invariance(Test_Data & data)
{
    // never mind the leak
    Dummy_Logger * logger=new Dummy_Logger;
    Dummy_Logger::Records_t & records(logger->records());
    typedef Dummy_Logger::Records_t::iterator Iter_t;
	

    Dummy_Class_With_Invariance d;
    TEST_ASSERT(Test_Exception,d.m_class_invariance_called==0);

    // instantiates the Guard
    d.a_method();
    TEST_ASSERT(Test_Exception,d.m_class_invariance_called==2);

    // uses the macros to instantiate the guard
    d.another_method();
    TEST_ASSERT(Test_Exception,d.m_class_invariance_called==4);


    // a returning method -- jumps out of the scope by a return
    d.returning_method();
    TEST_ASSERT(Test_Exception,d.m_class_invariance_called==6);


    // method throws, invariance is violated, too
    bool caught(false);
    Logging_Config::register_logger(logger);
    try {
	TEST_NO_IMPLICIT_LOGGING_ENTER;
	d.throwing_method();
	TEST_NO_IMPLICIT_LOGGING_EXIT;
    }
    catch(Test_Exception & e){
	caught=true;
	Logging_Config::unregister_logger(logger);
	TEST_ASSERT(Test_Exception,e.what()=="Method throwing");
    }
    if(caught==false)
	Logging_Config::unregister_logger(logger);

    TEST_ASSERT(Test_Exception,caught==true);
    TEST_ASSERT(Test_Exception,d.m_class_invariance_called==8);

    // checking for the trace of the dropped exception
    Iter_t current(records.begin()+1); // skip LOG_OPEN
    TEST_ASSERT_RECORD1(LEVEL_AUDIT,TYPE_TRACE,
			"Exit by Exception -- Invariance check produced: Test_Exception",
			"Invariance throwing");
    ++current;
    TEST_ASSERT(Test_Exception,current+1==records.end()); // skip LOG_CLOSE
    records=Dummy_Logger::Records_t();


    // method throws, invariance is violated, too [Test_Exception explicitly handled]
    caught=false;
    Logging_Config::register_logger(logger);
    try {
	TEST_NO_IMPLICIT_LOGGING_ENTER;
	d.throwing_method1();
	TEST_NO_IMPLICIT_LOGGING_EXIT;
    }
    catch(Test_Exception & e){
	caught=true;
	Logging_Config::unregister_logger(logger);
	TEST_ASSERT(Test_Exception,e.what()=="Method throwing");
    }
    if(caught==false)
	Logging_Config::unregister_logger(logger);

    TEST_ASSERT(Test_Exception,caught==true);
    TEST_ASSERT(Test_Exception,d.m_class_invariance_called==10);

    // checking for the trace of the dropped exception
    current=records.begin()+1; // skip LOG_OPEN
    TEST_ASSERT_RECORD1(LEVEL_AUDIT,TYPE_TRACE,
			"Exit by Exception -- Invariance check produced: Test_Exception",
			"Invariance throwing");
    ++current;
    TEST_ASSERT(Test_Exception,current+1==records.end()); // skip LOG_CLOSE
    records=Dummy_Logger::Records_t();


    // catching a violation of the invariance
    caught=false;
    try {
	d.throwing_invariance();
    }
    catch(Test_Exception & e){
	caught=true;
	TEST_ASSERT(Test_Exception,e.what()=="Invariance throwing");
    }
    TEST_ASSERT(Test_Exception,caught==true);
    TEST_ASSERT(Test_Exception,d.m_class_invariance_called==12);

}

TEST_COMPONENT_TEST_NAMESPACE_END;
TEST_NAMESPACE_END;
DIAGNOSTICS_NAMESPACE_END;

TEST_SUITE_BEGIN;
TEST_NORMAL_CASE(&class_invariance,LEVEL_PROD);
TEST_SUITE_END;

TEST_SUITE_RUN;

