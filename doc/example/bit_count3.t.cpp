#include <diagnostics/unittest.hpp>

#include "bit_count2.hpp"

#include <climits>

#define TEST_COMPONENT_NAME bit_count1
#define TEST_COMPONENT_NAMESPACE example

EXAMPLE_NAMESPACE_BEGIN;
TEST_NAMESPACE_BEGIN;
TEST_COMPONENT_TEST_NAMESPACE_BEGIN;
using ::diagnostics::unittest::Test_Data;

void test_misc(Test_Data & test_data)
{
	TEST_ASSERT_RELATION(bit_count(5),==,2);
	TEST_ASSERT_RELATION(bit_count(-1),==,32);
	TEST_ASSERT_RELATION(bit_count(-2),==,31);
	TEST_ASSERT_RELATION(bit_count(int(INT_MAX)),==,31);
	TEST_ASSERT_RELATION(bit_count(int(INT_MIN)),==,1);
}

TEST_COMPONENT_TEST_NAMESPACE_END;
TEST_NAMESPACE_END;
EXAMPLE_NAMESPACE_END;

TEST_SUITE_BEGIN;
TEST_NORMAL_CASE(&test_misc,LEVEL_PROD);
TEST_SUITE_END;

STREAM_TEST_SYSTEM_MAIN;

