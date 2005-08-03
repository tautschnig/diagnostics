/*
 * Diagnostics - A Framework for Program Monitoring and Diagnostics
 * Copyright (C) 2002-2005 Christian Schallhart
 *
 * For permission to use, modify, copy, or distribute this software,
 * contact the author (christian@schallhart.net). 
 */

/**
 * @file diagnostics/util/dump_test_suite.ts.cpp
 *
 * $Id$
 *
 * @author Christian Schallhart
 *
 * @brief [LEVEL: beta]
 */


#include <diagnostics/util/dump_test_suite.ts.hpp>

#include <diagnostics/unittest/test_system/list_test_suite_traversal.hpp>

#include <diagnostics/unittest/test_system/test_list_result.hpp>

#include <sstream>

DIAGNOSTICS_NAMESPACE_BEGIN;
UNITTEST_NAMESPACE_BEGIN;
TEST_NAMESPACE_BEGIN;

::std::string dump_test_suite(::diagnostics::unittest::Test_Suite * test_suite,
			      ::std::string const & mask, 
			      ::diagnostics::Level_t const level)
{
    typedef ::diagnostics::unittest::List_Test_Suite_Traversal::Test_List_Results_t Results_t;
    Results_t results;
    ::diagnostics::unittest::List_Test_Suite_Traversal trav(results);
    trav.traverse(*test_suite,mask,level);
    Results_t::const_iterator cur(results.begin());
    Results_t::const_iterator const end(results.end());
    ::std::ostringstream stream;
    for(;cur!=end;++cur) {
	stream << **cur << '\n';
	delete *cur;
    }
    return stream.str();
}

TEST_NAMESPACE_END;
UNITTEST_NAMESPACE_END;
DIAGNOSTICS_NAMESPACE_END;


// vim:ts=4:sw=4
