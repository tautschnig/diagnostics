#ifndef DIAGNOSTICS__EXECUTABLES__UTIL__TEST_SUITES_HPP__INCLUDE_GUARD
#define DIAGNOSTICS__EXECUTABLES__UTIL__TEST_SUITES_HPP__INCLUDE_GUARD

#include <diagnostics/unittest/test_suite.hpp>
#include <diagnostics/unittest.hpp>

#include "executables/util/test_test_case.hpp"

#include "library/source/util/to_string.hpp"

DIAGNOSTICS_NAMESPACE_BEGIN;
UNITTEST_NAMESPACE_BEGIN;
TEST_NAMESPACE_BEGIN;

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

::diagnostics::unittest::Test_Suite * simple_unnamed_test_suite()
{
    using namespace diagnostics::unittest;
    
    Test_Suite *s1(new Test_Suite(""));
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


::diagnostics::unittest::Test_Suite * test_suite_all_test_case_variations()
{
    using namespace diagnostics::internal;
    using namespace diagnostics;
    using namespace unittest;

    Test_Suite *s1(new Test_Suite("S1"));
    Test_Suite *s2(new Test_Suite("S2"));
    Test_Suite *s3(new Test_Suite("S3"));
    s1->add(s2);
    s1->add(s3);
    
    int i;
    for(i=0;i<8;++i) {
	s1->add(new Test_Test_Case("name"+to_string(i),1,true,i&(1<<LEVEL_PROD),i&(1<<LEVEL_DEBUG),i&(1<<LEVEL_AUDIT)));
	s2->add(new Test_Test_Case("name"+to_string(i),2,false,i&(1<<LEVEL_PROD),i&(1<<LEVEL_DEBUG),i&(1<<LEVEL_AUDIT)));
	s3->add(new Test_Test_Case("name"+to_string(i),3,true,i&(1<<LEVEL_PROD),i&(1<<LEVEL_DEBUG),i&(1<<LEVEL_AUDIT)));
    }


    return s1;
}

TEST_NAMESPACE_END;
UNITTEST_NAMESPACE_END;
DIAGNOSTICS_NAMESPACE_END;


#endif
