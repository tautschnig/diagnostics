/*
 * Diagnostics - A Framework for Program Monitoring and Diagnostics
 * Copyright (C) 2002-2005 Christian Schallhart
 *
 * For permission to use, modify, copy, or distribute this software,
 * contact the author (christian@schallhart.net). 
 */

#ifndef DIAGNOSTICS__LIBRARY__SOURCE__UTIL__DUMMY_LOGGER_TS_HPP__INCLUDE_GUARD
#define DIAGNOSTICS__LIBRARY__SOURCE__UTIL__DUMMY_LOGGER_TS_HPP__INCLUDE_GUARD

#include <diagnostics/unittest.hpp>

#include <diagnostics/frame/logger.hpp>

#include <vector>

DIAGNOSTICS_NAMESPACE_BEGIN;
TEST_NAMESPACE_BEGIN;

class Dummy_Logger
    : public Logger
{
public:
    typedef ::std::vector<Record> Records_t;

    Dummy_Logger();
    
    virtual void log(Record const & record);
    virtual void close();


    Records_t & records()  { return m_records; }
    int & is_closed() { return m_is_closed; }
private:
    Records_t m_records;
    int m_is_closed;
};

TEST_NAMESPACE_END;
DIAGNOSTICS_NAMESPACE_END;

#endif

// vim:ts=4:sw=4
