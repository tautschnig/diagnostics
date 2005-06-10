/*
 * Diagnostics - A Framework for Program Monitoring and Diagnostics
 * Copyright (C) 2002-2005 Christian Schallhart
 *
 * For permission to use, modify, copy, or distribute this software,
 * contact the author (christian@schallhart.net). 
 */

/**
 * @file library/interface/unittest/name_separators.t.cpp
 *
 * @brief [LEVEL: alpha] testing @ref
 * diagnostics::unittest::name_adheres_convention and @ref
 * diagnostics::unittest::path_adheres_convention
 *
 * $Id: name_separators.t.cpp,v 1.5 2005/06/10 13:39:57 schallha Exp $
 *
 * @author Christian Schallhart
 */
#include <diagnostics/unittest.hpp>

#include <diagnostics/unittest/name_separators.hpp>


#define TEST_COMPONENT_NAMESPACE diagnostics::unittest
#define TEST_COMPONENT_NAME name_seperators

DIAGNOSTICS_NAMESPACE_BEGIN;
UNITTEST_NAMESPACE_BEGIN;
TEST_NAMESPACE_BEGIN;
TEST_COMPONENT_TEST_NAMESPACE_BEGIN;

/**
 * @brief [PRO] fct/normal: usage of @ref name_adheres_convention
 */
void test_name_adheres_convention(Test_Data & test_data)
{
    ::std::string const cs(DIAGNOSTICS_UNITTEST_TEST_CASE_NAME_SEPARATOR);
    ::std::string const ds(DIAGNOSTICS_UNITTEST_TEST_DATA_NAME_SEPARATOR);
    ::std::string const a(DIAGNOSTICS_UNITTEST_TEST_CASE_ASTERISK);

    TEST_ASSERT(Test_Exception,name_adheres_convention(""));

    TEST_ASSERT(Test_Exception,name_adheres_convention("bla"));

    TEST_ASSERT(Test_Exception,!name_adheres_convention(cs));
    TEST_ASSERT(Test_Exception,!name_adheres_convention(ds));

    TEST_ASSERT(Test_Exception,!name_adheres_convention("bla" + cs));
    TEST_ASSERT(Test_Exception,!name_adheres_convention("bla" + ds));
    TEST_ASSERT(Test_Exception,!name_adheres_convention("bla" + a));

    TEST_ASSERT(Test_Exception,!name_adheres_convention(cs + "bla"));
    TEST_ASSERT(Test_Exception,!name_adheres_convention(ds + "bla"));
    TEST_ASSERT(Test_Exception,!name_adheres_convention(a + "bla"));

    TEST_ASSERT(Test_Exception,!name_adheres_convention("xyz" + cs + "bla"));
    TEST_ASSERT(Test_Exception,!name_adheres_convention("xyz" + ds + "bla"));
    TEST_ASSERT(Test_Exception,!name_adheres_convention("xyz" + a + "bla"));

    // if this test fails, the implementation of name_adheres_convention must be changed!
    TEST_ASSERT(Test_Exception,cs+cs==ds);
}


/**
 * @brief [PRO] fct/normal: usage of @ref path_adheres_convention
 */
void test_path_adheres_convention(Test_Data & test_data)
{
    ::std::string const cs(DIAGNOSTICS_UNITTEST_TEST_CASE_NAME_SEPARATOR);
    ::std::string const ds(DIAGNOSTICS_UNITTEST_TEST_DATA_NAME_SEPARATOR);
    ::std::string const a(DIAGNOSTICS_UNITTEST_TEST_CASE_ASTERISK);


    // correct
    TEST_ASSERT(Test_Exception,path_adheres_convention(cs + "x"));
    TEST_ASSERT(Test_Exception,path_adheres_convention(cs + "x" + cs + "x"));


    // ends with a DIAGNOSTICS_UNITTEST_TEST_CASE_NAME_SEPARATOR
    TEST_ASSERT(Test_Exception,!path_adheres_convention(cs));
    TEST_ASSERT(Test_Exception,!path_adheres_convention(cs + "x" + cs));


    // no leading DIAGNOSTICS_UNITTEST_TEST_CASE_NAME_SEPARATOR
    TEST_ASSERT(Test_Exception,!path_adheres_convention(""));
    TEST_ASSERT(Test_Exception,!path_adheres_convention("bla"));


    // two times DIAGNOSTICS_UNITTEST_TEST_CASE_NAME_SEPARATOR
    TEST_ASSERT(Test_Exception,!path_adheres_convention(cs + cs));
    
    // placement of DIAGNOSTICS_UNITTEST_TEST_DATA_NAME_SEPARATOR
    TEST_ASSERT(Test_Exception,!path_adheres_convention(ds));
    TEST_ASSERT(Test_Exception,!path_adheres_convention("bla" + ds));
    TEST_ASSERT(Test_Exception,!path_adheres_convention(ds + "bla"));
    TEST_ASSERT(Test_Exception,!path_adheres_convention("xyz" + ds + "bla"));
    TEST_ASSERT(Test_Exception,!path_adheres_convention(cs + "bla" + ds));
    TEST_ASSERT(Test_Exception,!path_adheres_convention(cs + ds + "bla"));
    TEST_ASSERT(Test_Exception,!path_adheres_convention(cs + "xyz" + ds + "bla"));

    // placement of DIAGNOSTICS_UNITTEST_TEST_CASE_ASTERISK
    TEST_ASSERT(Test_Exception,!path_adheres_convention(a));
    TEST_ASSERT(Test_Exception,!path_adheres_convention("bla" + a));
    TEST_ASSERT(Test_Exception,!path_adheres_convention(a + "bla"));
    TEST_ASSERT(Test_Exception,!path_adheres_convention("xyz" + a + "bla"));
    TEST_ASSERT(Test_Exception,!path_adheres_convention(cs + "bla" + a));
    TEST_ASSERT(Test_Exception,!path_adheres_convention(cs + a + "bla"));
    TEST_ASSERT(Test_Exception,!path_adheres_convention(cs + "xyz" + a + "bla"));

}

/**
 * @brief [PRO] fct/normal: usage of @ref mask_adheres_convention
 */
void test_mask_adheres_convention(Test_Data & test_data)
{
    ::std::string const cs(DIAGNOSTICS_UNITTEST_TEST_CASE_NAME_SEPARATOR);
    ::std::string const ds(DIAGNOSTICS_UNITTEST_TEST_DATA_NAME_SEPARATOR);
    ::std::string const a(DIAGNOSTICS_UNITTEST_TEST_CASE_ASTERISK);


    // correct
    TEST_ASSERT(Test_Exception,mask_adheres_convention(cs + "x"));
    TEST_ASSERT(Test_Exception,mask_adheres_convention(cs + "x" + cs + "x"));
    TEST_ASSERT(Test_Exception,mask_adheres_convention(cs + a));
    TEST_ASSERT(Test_Exception,mask_adheres_convention(cs + a + cs + "x"));
    TEST_ASSERT(Test_Exception,mask_adheres_convention(cs + a + cs + a));
    TEST_ASSERT(Test_Exception,mask_adheres_convention(cs + "x" + cs + a));


    // ends with a DIAGNOSTICS_UNITTEST_TEST_CASE_NAME_SEPARATOR
    TEST_ASSERT(Test_Exception,!mask_adheres_convention(cs));
    TEST_ASSERT(Test_Exception,!mask_adheres_convention(cs + "x" + cs));
    TEST_ASSERT(Test_Exception,!mask_adheres_convention(cs + a + cs));
    TEST_ASSERT(Test_Exception,!mask_adheres_convention(cs + a + cs + "x" + cs));


    // no leading DIAGNOSTICS_UNITTEST_TEST_CASE_NAME_SEPARATOR
    TEST_ASSERT(Test_Exception,!mask_adheres_convention(""));
    TEST_ASSERT(Test_Exception,!mask_adheres_convention("bla"));

    // two times DIAGNOSTICS_UNITTEST_TEST_CASE_NAME_SEPARATOR
    TEST_ASSERT(Test_Exception,!mask_adheres_convention(cs + cs));
    
    // placement of DIAGNOSTICS_UNITTEST_TEST_DATA_NAME_SEPARATOR
    TEST_ASSERT(Test_Exception,!mask_adheres_convention(ds));
    TEST_ASSERT(Test_Exception,!mask_adheres_convention("bla" + ds));
    TEST_ASSERT(Test_Exception,!mask_adheres_convention(ds + "bla"));
    TEST_ASSERT(Test_Exception,!mask_adheres_convention("xyz" + ds + "bla"));
    TEST_ASSERT(Test_Exception,!mask_adheres_convention(cs + "bla" + ds));
    TEST_ASSERT(Test_Exception,!mask_adheres_convention(cs + ds + "bla"));
    TEST_ASSERT(Test_Exception,!mask_adheres_convention(cs + "xyz" + ds + "bla"));

    // placement of DIAGNOSTICS_UNITTEST_TEST_CASE_ASTERISK
    TEST_ASSERT(Test_Exception,!mask_adheres_convention(a));
    TEST_ASSERT(Test_Exception,!mask_adheres_convention("bla" + a));
    TEST_ASSERT(Test_Exception,!mask_adheres_convention(a + "bla"));
    TEST_ASSERT(Test_Exception,!mask_adheres_convention("xyz" + a + "bla"));
    TEST_ASSERT(Test_Exception,!mask_adheres_convention(cs + "bla" + a));
    TEST_ASSERT(Test_Exception,!mask_adheres_convention(cs + a + "bla"));
    TEST_ASSERT(Test_Exception,!mask_adheres_convention(cs + "xyz" + a + "bla"));
    TEST_ASSERT(Test_Exception,!mask_adheres_convention(cs + a + cs + a + "x"));

}


/**
 * @brief [PRO] impl
 */
void case_seperator_twice_is_data_seperator(Test_Data & test_data)
{
    ::std::string const cs(DIAGNOSTICS_UNITTEST_TEST_CASE_NAME_SEPARATOR);
    ::std::string const ds(DIAGNOSTICS_UNITTEST_TEST_DATA_NAME_SEPARATOR);
    ::std::string const a(DIAGNOSTICS_UNITTEST_TEST_CASE_ASTERISK);

    // if this test fails, the implementation of all three functions has to change
    TEST_ASSERT(Test_Exception,cs+cs==ds);

    // if this test fails, the implementation of all three functions has to change
    TEST_ASSERT(Test_Exception,cs.size()==1);

    // if this test fails, the implementation of all three functions has to change
    TEST_ASSERT(Test_Exception,a.size()==1);
}



TEST_COMPONENT_TEST_NAMESPACE_END;
TEST_NAMESPACE_END;
UNITTEST_NAMESPACE_END;
DIAGNOSTICS_NAMESPACE_END;

TEST_SUITE_BEGIN;
TEST_NORMAL_CASE(&test_name_adheres_convention,LEVEL_PROD);
TEST_NORMAL_CASE(&test_path_adheres_convention,LEVEL_PROD);
TEST_NORMAL_CASE(&test_mask_adheres_convention,LEVEL_PROD);
TEST_IMPL_CASE(&case_seperator_twice_is_data_seperator);
TEST_SUITE_END;

LOCAL_TEST_SYSTEM_BACKEND;
