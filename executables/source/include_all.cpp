#define DIAGNOSTICS_EXCEPTION_TYPE excep
#define DIAGNOSTICS_FAILED_ASSERT_ACTION(LEVEL,NAME,COND) ((void)0)
#define DIAGNOSTICS_FAILED_ASSERT_ACTION1(LEVEL,NAME,COND,WHAT) ((void)0)

#include <diagnostics/annotations.hpp>
#include <diagnostics/configuration.hpp>

#include <diagnostics/unittest.hpp>

#include <iostream>

class excep
{
public:
    virtual ~excep() 
    {
    }

    excep(::std::string const & what) :
	m_what(what)
    {
    }
    ::std::string const & what() throw() 
    {
	return m_what;
    }
    
    virtual ::std::string const & name() throw()
    {
	static ::std::string const n("exep");
	return n;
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
    
    virtual ::std::string const & name() throw()
    {
	static ::std::string const n("exep1");
	return n;
    }	

}
;


DIAGNOSTICS_NAMESPACE_BEGIN;
void Logging_Config::set_Initial_Logger(::std::vector<Logger *> & loggers)
    throw()
{
}
DIAGNOSTICS_NAMESPACE_END;


using namespace diagnostics;
using namespace unittest;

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
	cout << "invar check" << endl;
	return;
    }
#endif
    void bla() 
    {
	AUDIT_METHOD_ENTER("");
	AUDIT_CLASS_INVARINACE_ENTER;
	cout << "haha" << endl;
	AUDIT_CLASS_INVARINACE_EXIT;
	AUDIT_METHOD_EXIT;
    }
    
};


class Test_Case1 :
    public Test_Case
{
    typedef Test_Case Super;
public:
    Test_Case1() :
	Super("Test_Case1",
	      0,
	      level_audit,
	      true)
    {
    }

    virtual void run(Test_Data & test_data) const
    {
	throw 5;
    }
    
};

class Test_Case0 :
    public Test_Case
{
    typedef Test_Case Super;
public:
    Test_Case0() :
	Super("Test_Case0",
	      0,
	      level_audit,
	      true)
    {
    }

    virtual void run(Test_Data & test_data) const
    {
	TEST_TRACE("TRACING","FUN");
    }
    
};


class Test_Case2 :
    public Test_Case
{
    typedef Test_Case Super;
public:
    Test_Case2() :
	Super("Test_Case2",
	      0,
	      level_production,
	      true)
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
    
    Logging_Config::register_Logger(new Stream_Logger(cout));

    Logging_Facility::log(level_production,type_block_enter,"NAME","WHAT","INC","FILE",1);

    DIAGNOSTICS_LOGGING_FACILITY_LOG(level_production,type_block_enter,"NAME","WHAT");
    
    Logging_Config::register_Logger(new File_Logger("bla"));

    DIAGNOSTICS_LOGGING_FACILITY_LOG(level_production,type_block_enter,"NAME","WHAT");

    DIAGNOSTICS_AUDIT_LOG(type_block_enter,"NAME","WHAT");
    DIAGNOSTICS_DEBUG_LOG(type_block_enter,"NAME","WHAT");
    DIAGNOSTICS_PROD_LOG(type_block_enter,"NAME","WHAT");
    DIAGNOSTICS_TEST_LOG(type_block_enter,"NAME","WHAT");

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

    TESTCASE_ENTER("1","2");
    TESTCASE_EXIT;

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
    

    xyz.bla();

    Test_Suite* test_suite=new Test_Suite("test_suite");
    Test_Suite* test_suite2= new Test_Suite("test_suite2");
    test_suite->add(test_suite2);
    test_suite2->add(new Test_Case1);
    test_suite2->add(new Test_Case2);
    test_suite->add(new Test_Case0);

    ////////////////////////////////////////////////////////////////////////////////

    //::std::ofstream result_log_stream("result_log");
    //
    //Stream_Logger stream_logger(result_log_stream);
    //Test_Logger test_logger(&stream_logger);
    //
    //Logging_Config::register_Logger(&test_logger);


    Local_Test_System test_system(0,NULL,"test_data");
    test_system.add(test_suite);
    test_system.run();
    
    //Logging_Config::unregister_Logger(&test_logger);
    //
    //
    //result_log_stream << "COUNT " << test_logger.test_case_count() << ::std::endl 
    //		      << "FAILURE "  << test_logger.failed_test_case_count() << ::std::endl;


    return 0;
}
