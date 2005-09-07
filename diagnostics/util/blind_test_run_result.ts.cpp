/*
 * Diagnostics - A Framework for Program Monitoring and Diagnostics
 * Copyright (C) 2002-2005 Christian Schallhart
 *
 * For permission to use, modify, copy, or distribute this software,
 * contact the author (christian@schallhart.net). 
 */

/**
 * @file diagnostics/util/blind_test_run_result.ts.cpp
 *
 * $Id$
 *
 * @author Christian Schallhart
 *
 * @brief [LEVEL: beta] implementation of @ref ::diagnostics::unittest::testing::blind_test_run_result
 *
 * @test none
 */


#include <diagnostics/util/blind_test_run_result.ts.hpp>


DIAGNOSTICS_NAMESPACE_BEGIN;
UNITTEST_NAMESPACE_BEGIN;
TEST_NAMESPACE_BEGIN;

::std::string blind_test_run_result(::std::string const & in)
{
    ::std::string result;
	
    char const * const search_string("Test_Run_Result ");
    int const search_string_len(::std::strlen(search_string));

    int last_pos(0);
    int pos(in.find(search_string));
    for(;pos!= ::std::string::npos; pos=in.find(search_string,last_pos)){
	pos+=search_string_len;
	result.append("XX");
	result.append(in,last_pos,pos-last_pos);  // copying everything up to "Test_Run_Result "
	last_pos=in.find("]:",pos)+2;             // jumping post "[host pid/tid]:"
	pos=in.find(" in ",last_pos)+4;            // spawning the copy area to the " in "
	result.append("XX");
	result.append(in,last_pos,pos-last_pos);
	last_pos=in.find("secs",pos)+4;           // jumping post the "xxx secs"
    }
    result.append("XX");
    result.append(in,last_pos,in.size()-last_pos);
	
    return result;
}


TEST_NAMESPACE_END;
UNITTEST_NAMESPACE_END;
DIAGNOSTICS_NAMESPACE_END;
// vim:ts=4:sw=4
