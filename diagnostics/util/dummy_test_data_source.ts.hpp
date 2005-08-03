/*
 * Diagnostics - A Framework for Program Monitoring and Diagnostics
 * Copyright (C) 2002-2005 Christian Schallhart
 *
 * For permission to use, modify, copy, or distribute this software,
 * contact the author (christian@schallhart.net). 
 */

/**
 * @file diagnostics/util/dummy_test_data_source.ts.hpp
 *
 * $Id$
 *
 * @author Christian Schallhart
 *
 * @brief [LEVEL: beta] @ref ::diagnostics::unittest::testing::Dummy_Test_Data_Source
 *
 * @test none
 */


#ifndef DIAGNOSTICS__UTIL__DUMMY_TEST_DATA_SOURCE_TS_HPP__INCLUDE_GUARD
#define DIAGNOSTICS__UTIL__DUMMY_TEST_DATA_SOURCE_TS_HPP__INCLUDE_GUARD

#include <diagnostics/unittest.hpp>

#include <diagnostics/unittest/test_system/test_data_source.hpp>

#include <map>

DIAGNOSTICS_NAMESPACE_BEGIN;
UNITTEST_NAMESPACE_BEGIN;
TEST_NAMESPACE_BEGIN;

class Dummy_Test_Data_Source
    : public Test_Data_Source
{
public:
    Dummy_Test_Data_Source();

    virtual bool is_initialized() const;
    virtual bool exists_entry(::std::string const & id) const;
    virtual ::std::string const & get_entry(::std::string const & id) const;
    virtual void set_entry(::std::string const & id, ::std::string const & data);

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
