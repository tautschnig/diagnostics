/**
 * @file library/interface/frame/level.t.cpp
 * @brief [LEVEL: alpha] testing level.hpp
 *
 * $Id: level.t.cpp,v 1.3 2003/05/07 22:51:16 christian Exp $
 *
 * @author Christian Schallhart
 */

#include <diagnostics/unittest.hpp>

#include <diagnostics/frame/level.hpp>

#include <sstream>

#define TEST_COMPONENT_NAME Level
#define TEST_COMPONENT_NAMESPACE diagnostics

DIAGNOSTICS_NAMESPACE_BEGIN;
TEST_NAMESPACE_BEGIN;
TEST_COMPONENT_TEST_NAMESPACE_BEGIN;
using namespace unittest;

void test_level_to_string(Test_Data & test_data)
{
    ::std::ostringstream stream;
    for(int i=0;i<5;++i)
	stream << level_to_string(static_cast<Level_t>(i)) << ::std::endl;
    test_data.compare("all conversions",stream.str());
}

TEST_COMPONENT_TEST_NAMESPACE_END;
TEST_NAMESPACE_END;
DIAGNOSTICS_NAMESPACE_END;

TEST_SUITE_BEGIN;
TEST_NORMAL_CASE(&test_level_to_string,LEVEL_PROD);
TEST_SUITE_END;

TEST_SUITE_RUN;
