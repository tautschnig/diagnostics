/*
 * Diagnostics - A Framework for Program Monitoring and Diagnostics
 * Copyright (C) 2002-2005 Christian Schallhart
 *
 * For permission to use, modify, copy, or distribute this software,
 * contact the author (christian@schallhart.net). 
 */

//#define DIAGNOSTICS_EXCEPTION_TYPE excep
//#define DIAGNOSTICS_FAILED_ASSERT_ACTION(LEVEL,NAME,COND) ((void)0)
//#define DIAGNOSTICS_FAILED_ASSERT_ACTION1(LEVEL,NAME,COND,WHAT) ((void)0)

#include <diagnostics/annotations.hpp>
#include <diagnostics/configuration.hpp>
#include <diagnostics/frame/exception.hpp>

#include <diagnostics/unittest.hpp>

#include <iostream>

DIAGNOSTICS_NAMESPACE_BEGIN;
void set_initial_loggers(::std::vector<Logger *> & loggers)
{
}
DIAGNOSTICS_NAMESPACE_END;

int main()
{
    return 0;
}

// vim:ts=4:sw=4
