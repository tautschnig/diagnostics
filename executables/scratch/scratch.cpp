#include <diagnostics/macros/front_end.hpp>
#include <diagnostics/configuration.hpp>


#if 0

#include <diagnostics/logger/stream_logger.hpp>
#include <diagnostics/logger/file_logger.hpp>

#include <diagnostics/unittest.hpp>
#include <diagnostics/unittest/test_exception.hpp>
#include <diagnostics/unittest/local_test_system.hpp>

#include <iostream>

#include <diagnostics/unittest/test_system/file_test_data_source.hpp>





using namespace diagnostics;
using namespace unittest;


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
	TEST_BLOCK_ENTER("datue","tata");
	TEST_TRACE("TRACING","FUN");
	try {
	    TEST_CHECK(Test_Exception,false);
	}
	catch(...){
	}

	TEST_BLOCK_EXIT;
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
	      false,
	      false,
	      true)
    {
    }

    virtual void run(Test_Data & test_data) const
    {
	::std::cout << test_data.get("1") << ::std::endl;

	AUDIT_ASSERT(Test_Exception,test_data.compare("2","hihi"));

	try {
	    AUDIT_ASSERT(Test_Exception,false);
	}
	catch(...){
	}

	try {
	    DEBUG_ASSERT(Test_Exception,false);
	}
	catch(...){
	}

    }
    
};

class Test_Case_Strange :
    public Std_Test_Case
{
    typedef Std_Test_Case Super;
public:
    Test_Case_Strange() :
	Super("test_suite",
	      0,
	      true,
	      false,
	      false,
	      true)
    {
    }
    

    virtual void run(Test_Data & test_data) const
    {
	::std::cout << test_data.get("1") << ::std::endl;

	AUDIT_ASSERT(Test_Exception,test_data.compare("2","hihi"));

	try {
	    AUDIT_ASSERT(Test_Exception,false);
	}
	catch(...){
	}

	try {
	    DEBUG_ASSERT(Test_Exception,false);
	}
	catch(...){
	}

    }
    
};


int main()
{
    try {
	Logging_Config::init();
	Logging_Config::register_logger(new Stream_Logger(::std::cout));
	
	Test_Suite* test_suite=new Test_Suite("test_suite");
	Test_Suite* test_suite2= new Test_Suite("test_suite2");
	test_suite->add(test_suite2);
	test_suite2->add(new Test_Case1);
	test_suite2->add(new Test_Case2);
	test_suite->add(new Test_Case0);
	
	Local_Test_System test_system(static_cast<Level_t>(DEBUG__LEVEL__),0,NULL,"test_data","result_log");
	test_system.add(test_suite);
	test_system.add(new Test_Case_Strange);
	test_system.run();
    }
    catch(::diagnostics::Exception & e){
	::std::cout << e.name() << ::std::endl
		    << e.what() << ::std::endl;
    }
    
	////////////////////////////////////////////////////////////////////////////////
	
	
	//File_Test_Data_Source file_test_data_source;
	//file_test_data_source.load("test_data");
	//
	//cout << file_test_data_source.exists_entry("xyz") << endl;
	//file_test_data_source.set_entry("xyz","plok");
	//cout << file_test_data_source.exists_entry("xyz") << endl;
	//cout << file_test_data_source.get_entry("xyz") << endl;
	//
	//file_test_data_source.save("test_data1");
    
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
