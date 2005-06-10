/*
 * Diagnostics - A Framework for Program Monitoring and Diagnostics
 * Copyright (C) 2002-2005 Christian Schallhart
 *
 * For permission to use, modify, copy, or distribute this software,
 * contact the author (christian@schallhart.net). 
 */


#include "library/source/unittest/test_system/current_test_logger.hpp"

#include <diagnostics/frame/logging_config.hpp>

#include <cstdlib>

DIAGNOSTICS_NAMESPACE_BEGIN;
UNITTEST_NAMESPACE_BEGIN;
INTERNAL_NAMESPACE_BEGIN;

struct Current_Test_Logger_Implementation
{
    static Logger * m_logger;
};

Logger * Current_Test_Logger_Implementation::m_logger=NULL;


void Current_Test_Logger::set_logger(Logger * const logger)
{
    Current_Test_Logger_Implementation::m_logger=logger;
}


void Current_Test_Logger::unregister_logger()
{
    Logging_Config::unregister_logger(Current_Test_Logger_Implementation::m_logger);
}

void Current_Test_Logger::register_logger()
{
    Logging_Config::register_logger(Current_Test_Logger_Implementation::m_logger);
}


INTERNAL_NAMESPACE_END;
UNITTEST_NAMESPACE_END;
DIAGNOSTICS_NAMESPACE_END;

