#ifndef DIAGNOSTICS__EXECUTABLES__UTIL__TEST_SUITES_HPP__INCLUDE_GUARD
#define DIAGNOSTICS__EXECUTABLES__UTIL__TEST_SUITES_HPP__INCLUDE_GUARD

#include <diagnostics/unittest/test_suite.hpp>
#include <diagnostics/unittest.hpp>

#include "executables/util/test_test_case.hpp"

TESTING_NAMESPACE_BEGIN;

::diagnostics::unittest::Test_Suite * simple_test_suite()
{
    using namespace diagnostics::unittest;
    
    Test_Suite *s1(new Test_Suite("S1"));
    s1->add(new Stupid_Test_Case("C1"));
    s1->add(new Stupid_Test_Case("C2"));
    Test_Suite * s2(new Test_Suite("S2"));
    s2->add(new Stupid_Test_Case("C1"));
    s2->add(new Stupid_Test_Case("C2"));
    Test_Suite * s3(new Test_Suite("S3"));
    s3->add(new Stupid_Test_Case("C1"));
    s3->add(new Stupid_Test_Case("C2"));
    s1->add(s2);
    s1->add(s3);
    return s1;
}


TESTING_NAMESPACE_END;


#endif
