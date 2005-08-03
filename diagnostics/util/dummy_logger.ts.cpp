/*
 * Diagnostics - A Framework for Program Monitoring and Diagnostics
 * Copyright (C) 2002-2005 Christian Schallhart
 *
 * For permission to use, modify, copy, or distribute this software,
 * contact the author (christian@schallhart.net). 
 */

/**
 * @file diagnostics/util/dummy_logger.ts.cpp
 *
 * $Id$
 *
 * @author Christian Schallhart
 *
 * @brief [LEVEL: beta] @ref ::diagnostics::testing::Dummy_Logger
 */


#include <diagnostics/util/dummy_logger.ts.hpp>

#include <diagnostics/frame/record.hpp>

DIAGNOSTICS_NAMESPACE_BEGIN;
TEST_NAMESPACE_BEGIN;

Dummy_Logger::Dummy_Logger() 
    : m_records(),
      m_is_closed(0)
{
}
    
void Dummy_Logger::log(Record const & record)
{
    m_records.push_back(record);
}

void Dummy_Logger::close()
{
    ++m_is_closed;
}


TEST_NAMESPACE_END;
DIAGNOSTICS_NAMESPACE_END;
// vim:ts=4:sw=4
