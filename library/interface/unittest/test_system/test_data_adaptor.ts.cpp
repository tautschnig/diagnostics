/**
 * @file diagnostics/unittest/test_system/test_data_adaptor.ts.cpp
 *
 * @brief [LEVEL: alpha] Implementation of the compliance test for
 * @ref diagnostics::unittest::Test_Data_Adaptor
 *
 * $Id: test_data_adaptor.ts.cpp,v 1.7 2003/07/28 19:28:57 christian Exp $
 * 
 * @author Christian Schallhart
 */

#include <diagnostics/unittest/test_system/test_data_adaptor.ts.hpp>

// used components
#include <diagnostics/unittest/test_system/test_data_adaptor.hpp>
#include <diagnostics/unittest/test_exception.hpp>

// test support
#include "library/source/util/dummy_test_data_source.ts.hpp"


DIAGNOSTICS_NAMESPACE_BEGIN;
UNITTEST_NAMESPACE_BEGIN;
TEST_NAMESPACE_BEGIN;

Test_Data_Adaptor_Compliance::Test_Data_Adaptor_Compliance(Test_Data_Adaptor * const adaptor)
    : m_adaptor(adaptor)
{
}


Test_Data_Adaptor_Compliance::Test_Data_Adaptor_Compliance(Self const & other)
    : m_adaptor(other.m_adaptor)
{
}

Test_Data_Adaptor_Compliance & Test_Data_Adaptor_Compliance::operator=(Self const & other)
{
    m_adaptor=other.m_adaptor;
    return *this;
}


void Test_Data_Adaptor_Compliance::operator()(Test_Data & test_data) const
{
    Dummy_Test_Data_Source source;
    
    // copy for later comparision
    Dummy_Test_Data_Source::Data_t const data(source.data());

    // backend()==NULL after construction
    TEST_ASSERT(Test_Exception,m_adaptor->backend()==NULL);

    // get() throws if backend()==NULL
    TEST_THROWING_BLOCK_ENTER;
    m_adaptor->get("1");
    TEST_THROWING_BLOCK_EXIT(Test_System_Exception);
    
    // attach(NULL) throws and does not change backend()
    TEST_THROWING_BLOCK_ENTER;
    m_adaptor->attach(NULL);
    TEST_THROWING_BLOCK_EXIT(Test_System_Exception);
    TEST_ASSERT(Test_Exception,m_adaptor->backend()==NULL);
    
    // attach(&source) --> backend()==&source and get does not throw
    m_adaptor->attach(&source);
    TEST_ASSERT(Test_Exception,m_adaptor->backend()==&source);

    // attach(NULL) throws and does not change backend()
    TEST_THROWING_BLOCK_ENTER;
    m_adaptor->attach(NULL);
    TEST_THROWING_BLOCK_EXIT(Test_System_Exception);
    TEST_ASSERT(Test_Exception,m_adaptor->backend()==&source);


    try {
	TEST_ASSERT(Test_Exception,m_adaptor->get("1")=="A");
    } 
    catch(Test_System_Exception & t){
	TEST_ASSERT1(Test_Exception,false,"caught Test_System_Exception '" + t.what() + "' where none should come");
    }
    catch(...){
	TEST_TRACE("m_adaptor->get(\"1\") caused an exception (not an Test_System_Exception)");
    }

    // compare data of Test_Data_Source
    TEST_ASSERT(Test_Exception,data==source.data());
}



TEST_NAMESPACE_END;
UNITTEST_NAMESPACE_END;
DIAGNOSTICS_NAMESPACE_END;
