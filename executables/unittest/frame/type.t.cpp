/**
 * @file executables/unittest/frame/type.t.cpp
 * @brief [LEVEL: alpha] testing type.hpp
 *
 * $Id: type.t.cpp,v 1.2 2003/04/23 21:10:42 christian Exp $
 *
 * @author Christian Schallhart
 */
#include <diagnostics/unittest.hpp>

#include <diagnostics/frame/type.hpp>

#include <sstream>

TESTING_NAMESPACE_BEGIN;
using namespace diagnostics;
using namespace unittest;

void test_type_to_string(Test_Data & test_data)
{
    ::std::ostringstream stream;
    for(int i=0;i<18;++i)
	stream << type_to_string(static_cast<Type_t>(i)) << ::std::endl;
    test_data.compare("all conversions",stream.str());
}


TESTING_NAMESPACE_END;


TEST_SUITE_BEGIN("Type");
using namespace testing;
NORMAL_TEST_CASE(&test_type_to_string,LEVEL_PROD);
TEST_SUITE_END;
