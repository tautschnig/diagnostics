/*
 * Diagnostics - A Framework for Program Monitoring and Diagnostics
 * Copyright (C) 2002-2005 Christian Schallhart
 *
 * For permission to use, modify, copy, or distribute this software,
 * contact the author (christian@schallhart.net). 
 */

/**
 * @file "library/interface/frame/type.t.cpp"
 * @brief [LEVEL: alpha] testing type.hpp
 *
 * $Id: type.t.cpp,v 1.7 2005/06/10 13:39:57 schallha Exp $
 *
 * @author Christian Schallhart
 */
#include <diagnostics/unittest.hpp>

#include <diagnostics/frame/type.hpp>

#include <sstream>

#define TEST_COMPONENT_NAMESPACE diagnostics
#define TEST_COMPONENT_NAME Type

DIAGNOSTICS_NAMESPACE_BEGIN;
TEST_NAMESPACE_BEGIN;
TEST_COMPONENT_TEST_NAMESPACE_BEGIN;
using namespace unittest;

void test_type_to_string(Test_Data & test_data)
{
    ::std::ostringstream stream;
    for(int i=0;i<=TYPE_MAX+1;++i)
	stream << type_to_string(static_cast<Type_t>(i)) << ::std::endl;
    TEST_ASSERT(Test_Exception,test_data.compare("all conversions",stream.str()));
}

TEST_COMPONENT_TEST_NAMESPACE_END;
TEST_NAMESPACE_END;
DIAGNOSTICS_NAMESPACE_END;

TEST_SUITE_BEGIN;
TEST_NORMAL_CASE(&test_type_to_string,LEVEL_PROD);
TEST_SUITE_END;

LOCAL_TEST_SYSTEM_BACKEND;
