/*
 * Diagnostics - A Framework for Program Monitoring and Diagnostics
 * Copyright (C) 2002-2005 Christian Schallhart
 *
 * For permission to use, modify, copy, or distribute this software,
 * contact the author (christian@schallhart.net). 
 */

/**
 * @file diagnostics/frame/logging_facility.cpp
 *
 * $Id: logging_facility.cpp,v 1.8 2005/06/23 09:54:20 esdentem Exp $
 *
 * @author Christian Schallhart
 *
 * @brief [LEVEL: beta] Implementation of @ref diagnostics::Logging_Facility
 */

#include <diagnostics/frame/logging_facility.hpp>

#include <diagnostics/frame/logging_implementation.hpp>
#include <diagnostics/frame/logging_mutex.hpp>

#include <diagnostics/util/to_string.hpp>

#include <iostream>

#include <exception>

DIAGNOSTICS_NAMESPACE_BEGIN;

void Logging_Facility::panic_log(::std::string const & what,
								 char const * const base_file_name,
								 char const * const file_name,
								 int const line) 
{
    INTERNAL_NAMESPACE::Logging_Implementation::panic_log
		(what,base_file_name,file_name,line);
}

void Logging_Facility::log(Level_t const level,
						   Type_t const type,
						   int const nr_what,
						   ::std::string const & str_what,
						   char const * const base_file_name,
						   char const * const file_name,
						   int const line) 
    try
{
    DIAGNOSTICS_LOGGING_FACILITY_LOCK_GUARD(guard);
    if(DIAGNOSTICS_LOGGING_FACILITY_LOCK_IS_NESTED(guard)) {
		DIAGNOSTICS_PANIC_LOG_INTERNAL(::std::string("Recursive Lock: Logging_Facility::log()"));
		return;
    }
    INTERNAL_NAMESPACE::Logging_Implementation::instance()->log
		(level,type,nr_what,str_what,base_file_name,file_name,line);
}
catch(::std::exception & e)
{
    DIAGNOSTICS_PANIC_LOG_INTERNAL
		(::std::string("::std::exception during logging: Logging_Facility::log(): ")+e.what());
}
catch(...)
{
    DIAGNOSTICS_PANIC_LOG_INTERNAL(::std::string("Unexpected Exception during logging: Logging_Facility::log()"));
}


DIAGNOSTICS_NAMESPACE_END;

// vim:ts=4:sw=4
