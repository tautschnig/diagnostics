/**
 * @file executables/unittest/frame/level.t.cpp
 * @brief [LEVEL: pre-alpha] testing level.hpp
 *
 * $Id: level.t.cpp,v 1.2 2003/04/23 21:10:42 christian Exp $
 *
 * @author Christian Schallhart
 *
 * @todo add cases
 */
#include <diagnostics/unittest.hpp>

#include <diagnostics/frame/level.hpp>

#include <sstream>

TESTING_NAMESPACE_BEGIN;
using namespace diagnostics;
using namespace unittest;

void test_level_to_string(Test_Data & test_data)
{
    ::std::ostringstream stream;
    for(int i=0;i<5;++i)
	stream << level_to_string(static_cast<Level_t>(i)) << ::std::endl;
    test_data.compare("all conversions",stream.str());
}


TESTING_NAMESPACE_END;


TEST_SUITE_BEGIN("Level");
using namespace testing;
NORMAL_TEST_CASE(&test_level_to_string,LEVEL_PROD);
TEST_SUITE_END;
