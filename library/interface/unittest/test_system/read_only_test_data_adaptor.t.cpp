/**
 * @file library/interface/unittest/test_system/read_only_test_data_adaptor.t.cpp
 * @brief [LEVEL: pre-alpha] testing @ref Read_Only_Test_Data_Adaptor
 *
 * $Id: read_only_test_data_adaptor.t.cpp,v 1.2 2003/04/30 11:56:29 christian Exp $
 *
 * @author Christian Schallhart
 *
 */
#include <diagnostics/unittest.hpp>

#include <diagnostics/unittest/test_system/read_only_test_data_adaptor.hpp>

// test support
#include "library/source/util/dummy_test_data_source.ts.hpp"

#define TEST_COMPONENT_NAME Read_Only_Test_Data_Adaptor
#define TEST_COMPONENT_NAMESPACE diagnostics::unittest

DIAGNOSTICS_NAMESPACE_BEGIN;
UNITTEST_NAMESPACE_BEGIN;
TEST_NAMESPACE_BEGIN;
TEST_COMPONENT_TEST_NAMESPACE_BEGIN;

void attaching(Test_Data & test_data)
{
    Dummy_Test_Data_Source source;
    Read_Only_Test_Data_Adaptor adaptor;

    // copy for later comparision
    Dummy_Test_Data_Source::Data_t const data(source.data());

    // backend()==NULL after construction
    TEST_ASSERT(Test_Exception,adaptor.backend()==NULL);

    // get() throws if backend()==NULL
    TEST_THROWING_BLOCK_ENTER;
    adaptor.get("1");
    TEST_THROWING_BLOCK_EXIT(Test_System_Exception);
    
    // attach(NULL) throws and does not change backend()
    TEST_THROWING_BLOCK_ENTER;
    adaptor.attatch(NULL);
    TEST_THROWING_BLOCK_EXIT(Test_System_Exception);
    TEST_ASSERT(Test_Exception,adaptor.backend()==NULL);
    
    // attatch(&source) --> backend()==&source and get does not throw
    adaptor.attatch(&source);
    TEST_ASSERT(Test_Exception,adaptor.backend()==&source);
    TEST_ASSERT(Test_Exception,adaptor.get("1")=="A");

    // compare data of Test_Data_Source
    TEST_ASSERT(Test_Exception,data==source.data());
}

void get_compare(Test_Data & test_data)
{
    Dummy_Test_Data_Source source;
    Read_Only_Test_Data_Adaptor adaptor;

    // copy for later comparision
    Dummy_Test_Data_Source::Data_t const data(source.data());
    
    // backend()==NULL after construction
    TEST_ASSERT(Test_Exception,adaptor.backend()==NULL);

    // get throws if backend()==NULL
    TEST_THROWING_BLOCK_ENTER;
    adaptor.get("1");
    TEST_THROWING_BLOCK_EXIT(Test_System_Exception);

    // compare throws if backend()==NULL
    TEST_THROWING_BLOCK_ENTER;
    adaptor.compare("1","XX");
    TEST_THROWING_BLOCK_EXIT(Test_System_Exception);

    // attach and check backend()
    adaptor.attatch(&source);
    TEST_ASSERT(Test_Exception,adaptor.backend()==&source);

    // get of an existing entry
    TEST_ASSERT(Test_Exception,adaptor.get("1")=="A");
    TEST_ASSERT(Test_Exception,adaptor.get("2")=="B");

    // get of an non-existing entry
    TEST_THROWING_BLOCK_ENTER;
    adaptor.get("DOES NOT EXIST");
    TEST_THROWING_BLOCK_EXIT(Test_Exception);

    // compare of an existing entry
    TEST_ASSERT(Test_Exception,adaptor.compare("1","A"));
    TEST_ASSERT(Test_Exception,!adaptor.compare("1","XXX"));

    TEST_ASSERT(Test_Exception,adaptor.compare("2","B"));
    TEST_ASSERT(Test_Exception,!adaptor.compare("2","XXX"));

    // compare of an non-existing entry
    TEST_THROWING_BLOCK_ENTER;
    adaptor.compare("DOES NOT EXIST","bla");
    TEST_THROWING_BLOCK_EXIT(Test_Exception);

    // compare data of Test_Data_Source
    TEST_ASSERT(Test_Exception,data==source.data());
}



TEST_COMPONENT_TEST_NAMESPACE_END;
TEST_NAMESPACE_END;
UNITTEST_NAMESPACE_END;
DIAGNOSTICS_NAMESPACE_END;

TEST_SUITE_BEGIN;
TEST_NORMAL_CASE(&attaching,LEVEL_PROD);
TEST_NORMAL_CASE(&get_compare,LEVEL_PROD);
TEST_SUITE_END;

