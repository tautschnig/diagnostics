/*
 * Diagnostics - A Framework for Program Monitoring and Diagnostics
 * Copyright (C) 2002-2005 Christian Schallhart
 *
 * For permission to use, modify, copy, or distribute this software,
 * contact the author (christian@schallhart.net). 
 */

/**
 * @file diagnostics/util/dummy_test_data.ts.hpp
 *
 * $Id$
 *
 * @author Christian Schallhart
 *
 * @brief [LEVEL: beta] @ref ::diagnostics::unittest::testing::Dummy_Test_Data
 *
 * @test none
 */


#ifndef DIAGNOSTICS__UTIL__DUMMY_TEST_DATA_TS_HPP__INCLUDE_GUARD
#define DIAGNOSTICS__UTIL__DUMMY_TEST_DATA_TS_HPP__INCLUDE_GUARD

#include <diagnostics/unittest.hpp>

#include <diagnostics/unittest/test_data.hpp>

#include <map>

DIAGNOSTICS_NAMESPACE_BEGIN;
UNITTEST_NAMESPACE_BEGIN;
TEST_NAMESPACE_BEGIN;

class Dummy_Test_Data 
    : public Test_Data
{
public:
    Dummy_Test_Data();
    
    virtual ::std::string const & get(::std::string const & id) const;
    virtual bool compare(::std::string const & id,::std::string const & data) const;

    typedef ::std::map< ::std::string, ::std::string> Data_t;
    inline Data_t & data() { return m_data; }
private:
    Data_t m_data;
};


TEST_NAMESPACE_END;
UNITTEST_NAMESPACE_END;
DIAGNOSTICS_NAMESPACE_END;

#endif

// vim:ts=4:sw=4
