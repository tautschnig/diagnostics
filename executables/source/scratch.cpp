#include <diagnostics/annotations.hpp>
#include <diagnostics/configuration.hpp>

#include <diagnostics/unittest.hpp>

#include <iostream>

#include "library/source/unittest/test_data_handling/file_test_data_source.hpp"


DIAGNOSTICS_NAMESPACE_BEGIN;
void Logging_Config::set_Initial_Logger(::std::vector<Logger *> & loggers)
    throw()
{
}
DIAGNOSTICS_NAMESPACE_END;


using namespace diagnostics;
using namespace unittest;


class Test_Case1 :
    public Test_Case
{
    typedef Test_Case Super;
public:
    Test_Case1() :
	Super("Test_Case1",
	      0,
	      true)
    {
    }

    virtual bool is_testable_at(Level_t const level) const throw()
    {
	return level==level_audit;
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
	      true)
    {
    }

    virtual bool is_testable_at(Level_t const level) const throw()
    {
	return level==level_audit;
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
    public Test_Case
{
    typedef Test_Case Super;
public:
    Test_Case2() :
	Super("Test_Case2",
	      0,
	      true)
    {
    }

    virtual bool is_testable_at(Level_t const level) const throw()
    {
	return level==level_audit;
    }
    

    virtual void run(Test_Data & test_data) const
    {
	cout << test_data.get("1") << endl;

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
    public Test_Case
{
    typedef Test_Case Super;
public:
    Test_Case_Strange() :
	Super("test_suite",
	      0,
	      true)
    {
    }

    virtual bool is_testable_at(Level_t const level) const throw()
    {
	return level==level_audit;
    }
    

    virtual void run(Test_Data & test_data) const
    {
	cout << test_data.get("1") << endl;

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
	Logging_Config::register_Logger(new Stream_Logger(cout));
	
	Test_Suite* test_suite=new Test_Suite("test_suite");
	Test_Suite* test_suite2= new Test_Suite("test_suite2");
	test_suite->add(test_suite2);
	test_suite2->add(new Test_Case1);
	test_suite2->add(new Test_Case2);
	test_suite->add(new Test_Case0);
	
	Local_Test_System test_system(0,NULL,"test_data","result_log");
	test_system.add(test_suite);
	test_system.add(new Test_Case_Strange);
	test_system.run();
    }
    catch(::diagnostics::Exception & e){
	cout << e.name() << endl
	     << e.what() << endl;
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
