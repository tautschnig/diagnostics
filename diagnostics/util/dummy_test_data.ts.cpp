/*
 * Diagnostics - A Framework for Program Monitoring and Diagnostics
 * Copyright (C) 2002-2005 Christian Schallhart
 *
 * For permission to use, modify, copy, or distribute this software,
 * contact the author (christian@schallhart.net). 
 */

/**
 * @file diagnostics/util/dummy_test_data.ts.cpp
 *
 * $Id$
 *
 * @author Christian Schallhart
 *
 * @brief [LEVEL: beta]
 */


#include <diagnostics/util/dummy_test_data.ts.hpp>

#include <diagnostics/unittest/test_exception.hpp>

DIAGNOSTICS_NAMESPACE_BEGIN;
UNITTEST_NAMESPACE_BEGIN;
TEST_NAMESPACE_BEGIN;

Dummy_Test_Data::Dummy_Test_Data()
{
    // be aware: Test_Cases depend on exactly this content...
    m_data["1"]="A";
    m_data["2"]="B";
    m_data["3"]="C";
    m_data["4"]="D";

    m_data["01"]="0A";
    m_data["02"]="0B";
    m_data["03"]="0C";
    m_data["04"]="0D";

    m_data["101"]="10A";
    m_data["102"]="10B";
    m_data["103"]="10C";
    m_data["104"]="10D";
}


::std::string const & Dummy_Test_Data::get(::std::string const & id) const
{
    Data_t::const_iterator iter(m_data.find(id));
    if(iter==m_data.end()) throw Test_Exception("could not find id '" + id + "'");
    return iter->second;
}

bool Dummy_Test_Data::compare(::std::string const & id,::std::string const & data) const
{
    Data_t::const_iterator iter(m_data.find(id));
    if(iter==m_data.end()) throw Test_Exception("could not find id '" + id + "'");
    return iter->second==data;
}



TEST_NAMESPACE_END;
UNITTEST_NAMESPACE_END;
DIAGNOSTICS_NAMESPACE_END;
// vim:ts=4:sw=4
