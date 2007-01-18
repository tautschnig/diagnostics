/*
 * Diagnostics - A Framework for Program Monitoring and Diagnostics
 * Copyright (C) 2002-2005 Christian Schallhart
 *
 * For permission to use, modify, copy, or distribute this software,
 * contact the author (christian@schallhart.net). 
 */

/**
 * @file diagnostics/util/dummy_test_case.ts.hpp
 *
 * $Id$
 *
 * @author Christian Schallhart
 *
 * @brief [LEVEL: beta] @ref
 * ::diagnostics::unittest::testing::Dummy_Test_Case and @ref
 * ::diagnostics::unittest::testing::Stupid_Test_Case
 *
 * @test none
 */

#ifndef DIAGNOSTICS__UTIL__DUMMY_TEST_CASE_TS_HPP__INCLUDE_GUARD
#define DIAGNOSTICS__UTIL__DUMMY_TEST_CASE_TS_HPP__INCLUDE_GUARD

#include <diagnostics/unittest.hpp>
#include <diagnostics/unittest/std_test_case.hpp>

DIAGNOSTICS_NAMESPACE_BEGIN;
UNITTEST_NAMESPACE_BEGIN;
TEST_NAMESPACE_BEGIN;

class Dummy_Test_Case :
    public ::diagnostics::unittest::Std_Test_Case
{
    typedef ::diagnostics::unittest::Std_Test_Case Super;
public:
    Dummy_Test_Case(::std::string const & name,
					int const timeout,
					bool const is_rerunable,
					bool const testable_at_prod,
					bool const testable_at_debug,
					bool const testable_at_audit,
					bool const invalid=false,
					bool const failure=false);
    
    virtual void run(::diagnostics::unittest::Test_Data & test_data) const;
    
    inline int run_count() 
    {
		return m_run_count;
    }
    
private:
    mutable int m_run_count;
	bool const m_invalid;
	bool const m_failure;
};

class Stupid_Test_Case :
    public Dummy_Test_Case
{
    typedef Dummy_Test_Case Super;
public:
    Stupid_Test_Case(::std::string const & name);
};


TEST_NAMESPACE_END;
UNITTEST_NAMESPACE_END;
DIAGNOSTICS_NAMESPACE_END;


#endif
// vim:ts=4:sw=4
