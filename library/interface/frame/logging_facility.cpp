/*
 * Diagnostics - A Framework for Program Monitoring and Diagnostics
 * Copyright (C) 2002-2005 Christian Schallhart
 *
 * For permission to use, modify, copy, or distribute this software,
 * contact the author (christian@schallhart.net). 
 */

/**
 * @file "library/interface/frame/logging_facility.cpp"
 *
 * $Id: logging_facility.cpp,v 1.8 2005/06/23 09:54:20 esdentem Exp $
 *
 * @author Christian Schallhart
 *
 * @brief [LEVEL: alpha] Implementation of @ref diagnostics::Logging_Facility
 */

#include <diagnostics/frame/logging_facility.hpp>

#include "library/source/frame/logging_implementation.hpp"
#include "library/source/frame/logging_mutex.hpp"

#include <diagnostics/util/to_string.hpp>

#include <iostream>

DIAGNOSTICS_NAMESPACE_BEGIN;

void Logging_Facility::panic_log(::std::string const & what,
				 char const * const base_file_name,
				 char const * const file_name,
				 int const line) 
{
    // if this does not work -- we're done.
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
		//DIAGNOSTICS_RECORD(level,type,nr_what,str_what,base_file_name,file_name,line);
		DIAGNOSTICS_PANIC_LOG_INTERNAL(::std::string("Recursive Lock: Logging_Facility::log(")
									   //+ internal::to_string(record)
									   + ")");
		return;
    }
	

    // aborts if instance fails (precisely, the internal cstr)
    // should not throw at all -- since the loggers should not throw. 
    INTERNAL_NAMESPACE::Logging_Implementation::instance()->log
	(level,type,nr_what,str_what,base_file_name,file_name,line);
}
catch(...)
{
    // if something goes wrong, i.e. a logger throwed, out of memory, we still try...

    //DIAGNOSTICS_RECORD(level,type,nr_what,str_what,base_file_name,file_name,line);
    DIAGNOSTICS_PANIC_LOG_INTERNAL(::std::string("Unexpected Exception during logging: Logging_Facility::log(")
				   //+ internal::to_string(record)
				   +")");
}


DIAGNOSTICS_NAMESPACE_END;

// vim:ts=4:sw=4
