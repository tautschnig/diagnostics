/*
 * Diagnostics - A Framework for Program Monitoring and Diagnostics
 * Copyright (C) 2002-2005 Christian Schallhart
 *
 * For permission to use, modify, copy, or distribute this software,
 * contact the author (christian@schallhart.net). 
 */

/**
 * @file diagnostics/frame/level.t.cpp
 *
 * @brief [LEVEL: beta] testing level.hpp
 *
 * $Id: level.t.cpp,v 1.11 2005/06/23 09:54:19 esdentem Exp $
 *
 * @author Christian Schallhart
 */

#include <diagnostics/unittest.hpp>

// tested component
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
    for(int i=0;i<=LEVEL_MAX+1;++i)
		stream << level_to_string(static_cast<Level_t>(i)) << ::std::endl;
    TEST_ASSERT(test_data.compare("all conversions",stream.str()));
}


TEST_COMPONENT_TEST_NAMESPACE_END;
TEST_NAMESPACE_END;
DIAGNOSTICS_NAMESPACE_END;

TEST_SUITE_BEGIN;
TEST_NORMAL_CASE(&test_level_to_string,LEVEL_PROD);
TEST_SUITE_END;

STREAM_TEST_SYSTEM_MAIN;

// vim:ts=4:sw=4
