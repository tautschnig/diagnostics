/*
 * Diagnostics - A Framework for Program Monitoring and Diagnostics
 * Copyright (C) 2002-2005 Christian Schallhart
 *
 * For permission to use, modify, copy, or distribute this software,
 * contact the author (christian@schallhart.net). 
 */


#include <diagnostics/configuration.hpp>


#if 0

//#define DIAGNOSTICS_EXCEPTION_TYPE excep
#define DIAGNOSTICS_FAILED_ASSERT_ACTION(LEVEL,NAME,COND) ((void)0)
#define DIAGNOSTICS_FAILED_ASSERT_ACTION1(LEVEL,NAME,COND,WHAT) ((void)0)

#include <diagnostics/macros/front_end.hpp>
#include <diagnostics/logger/stream_logger.hpp>
#include <diagnostics/logger/file_logger.hpp>

#include <diagnostics/unittest.hpp>
#include <diagnostics/unittest/local_test_system.hpp>

#include <iostream>

using namespace diagnostics;
using namespace unittest;


class excep :
    public Exception
{
public:
    virtual ~excep() 
    {
    }

    excep(::std::string const & what) :
	m_what(what)
    {
    }
    ::std::string const & what() const throw() 
    {
	return m_what;
    }
    
    virtual char const * name() const throw()
    {
	return "exep";
    }	
private:
    ::std::string const m_what;
};

class excep1 : 
    public excep 
{
public:
    virtual ~excep1() 
    {
    }
    
    excep1(::std::string const & what) :
	excep(what)
    {
    }
    
    virtual char const * name() const throw()
    {
	return "exep1";
    }	

}
;


DIAGNOSTICS_NAMESPACE_BEGIN;
void set_initial_loggers(::std::vector<Logger *> & loggers)
{
}
DIAGNOSTICS_NAMESPACE_END;



void function()
{
    AUDIT_PROCEDURE_ENTER("bla");
    AUDIT_PROCEDURE_EXIT;
}


class XYZ
{
    typedef XYZ Self;
public:
    void method()
    {
	AUDIT_METHOD_ENTER("bla1");
	AUDIT_BLOCK_ENTER("bbbb","");
	AUDIT_BLOCK_EXIT;
	AUDIT_METHOD_EXIT;
    }

#if DEBUG__LEVEL__ == 2
    void m_class_invariance() const
    {
	::std::cout << "invar check" << ::std::endl;
	return;
    }
#endif
    void bla() 
    {
	AUDIT_METHOD_ENTER("");
	AUDIT_CLASS_INVARINACE_ENTER;
	::std::cout << "haha" << ::std::endl;
	AUDIT_CLASS_INVARINACE_EXIT;
	AUDIT_METHOD_EXIT;
    }
    
};


class Test_Case1 :
    public Std_Test_Case
{
    typedef Std_Test_Case Super;
public:
    Test_Case1() :
	Super("Test_Case1",
	      0,
	      true,
	      false,
	      false,
	      true)
    {
    }

    virtual void run(Test_Data & test_data) const
    {
	throw 5;
    }
    
};

class Test_Case0 :
    public Std_Test_Case
{
    typedef Std_Test_Case Super;
public:
    Test_Case0() :
	Super("Test_Case0",
	      0,
	      true,
	      false,
	      false,
	      true)
    {
    }


    virtual void run(Test_Data & test_data) const
    {
	TEST_TRACE("TRACING","FUN");
    }
    
};


class Test_Case2 :
    public Std_Test_Case
{
    typedef Std_Test_Case Super;
public:
    Test_Case2() :
	Super("Test_Case2",
	      0,
	      true,
	      true,
	      false,
	      false)
    {
    }


    virtual void run(Test_Data & test_data) const
    {
	throw 6;
    }
    
};


int main()
{
    Logging_Config::init();
    
    Logging_Config::register_logger(new Stream_Logger(::std::cout));

    Logging_Facility::log(LEVEL_PROD,TYPE_BLOCK_ENTER,"NAME","WHAT","INC","FILE",1);

    DIAGNOSTICS_BASE_LOG(LEVEL_PROD,TYPE_BLOCK_ENTER,"NAME","WHAT");
    
    Logging_Config::register_logger(new File_Logger("bla"));

    DIAGNOSTICS_BASE_LOG(LEVEL_PROD,TYPE_BLOCK_ENTER,"NAME","WHAT");

    //DIAGNOSTICS_AUDIT_LOG(TYPE_BLOCK_ENTER,"NAME","WHAT");
    //DIAGNOSTICS_DEBUG_LOG(TYPE_BLOCK_ENTER,"NAME","WHAT");
    //DIAGNOSTICS_PROD_LOG(TYPE_BLOCK_ENTER,"NAME","WHAT");
    //DIAGNOSTICS_TEST_LOG(TYPE_BLOCK_ENTER,"NAME","WHAT");

    AUDIT_TRACE("tp1","a");
    DEBUG_TRACE("tp2","a");
    PROD_TRACE("tp3","a");
    TEST_TRACE("tp4","a");

    AUDIT_BLOCK_ENTER("block1","what? so what!");
    AUDIT_TRACE("tp5","xx");
    AUDIT_BLOCK_EXIT;
    
    function();

    XYZ xyz;
    xyz.method();

    AUDIT_ASSERT(x,false);
    DEBUG_ASSERT(x,false);
    PROD_ASSERT(x,false);
    TEST_ASSERT(x,false);

    AUDIT_ASSERT1(x,false,"bla");
    DEBUG_ASSERT1(x,false,"bla");
    PROD_ASSERT1(x,false,"bla");
    TEST_ASSERT1(x,false,"bla");


    TEST_EXCEPTIONLESS_BLOCK_ENTER;
    throw excep("bla");
    TEST_EXCEPTIONLESS_BLOCK_EXIT;

    
    TEST_THROWING_BLOCK_ENTER;
    throw excep1("bla");
    TEST_THROWING_BLOCK_EXIT(int);

    TEST_THROWING_BLOCK_ENTER;
    TEST_THROWING_BLOCK_EXIT(int);
    

    xyz.bla();

    Test_Suite* test_suite=new Test_Suite("test_suite");
    Test_Suite* test_suite2= new Test_Suite("test_suite2");
    test_suite->add(test_suite2);
    test_suite2->add(new Test_Case1);
    test_suite2->add(new Test_Case2);
    test_suite->add(new Test_Case0);

    ////////////////////////////////////////////////////////////////////////////////



    Local_Test_System test_system(static_cast<Level_t>(DEBUG__LEVEL__),0,NULL,"test_data","result_log");
    test_system.add(test_suite);
    test_system.run();

    return 0;
}

#endif

DIAGNOSTICS_NAMESPACE_BEGIN;
void set_initial_loggers(::std::vector<Logger *> & loggers)
{
}
DIAGNOSTICS_NAMESPACE_END;


int main()
{
    return 0;
}

// vim:ts=4:sw=4
