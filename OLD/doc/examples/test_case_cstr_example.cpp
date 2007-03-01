/*
 * Diagnostics - A Framework for Program Monitoring and Diagnostics
 * Copyright (C) 2002-2005 Christian Schallhart
 *
 * For permission to use, modify, copy, or distribute this software,
 * contact the author (christian@schallhart.net). 
 */


#include <diagnostics/unittest.hpp>

TESTING_NAMESPACE_BEGIN;
void test_function1(Test_Data & test_data){...}
void test_function2(Test_Data & test_data){...}
class Test_Class
{
    void operator()(Test_Data & test_data) const {...}
};
TESTING_NAMESPACE_END;

TEST_SUITE_BEGIN("example");
using namespace testing;
NORMAL_TEST_CASE(test_function1,test_prod);
ABNORMAL_TEST_CASE(test_function1,test_debug);
NONFCT_TEST_CASE(Test_Class(),15);
TEST_SUITE_END;

// vim:ts=4:sw=4
