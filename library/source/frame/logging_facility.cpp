/**
 * @file "library/source/frame/logging_facility.cpp"
 *
 * $Id: logging_facility.cpp,v 1.10 2003/04/23 20:58:25 christian Exp $
 *
 * @author Christian Schallhart
 *
 * @brief [LEVEL: alpha] Implementation of @ref Logging_Facility
 */

#include <diagnostics/frame/logging_facility.hpp>

#include "library/source/frame/logging_implementation.hpp"
#include "library/source/frame/logging_mutex.hpp"

#include "library/source/util/to_string.hpp"

#include <iostream>

DIAGNOSTICS_NAMESPACE_BEGIN;

void Logging_Facility::panic_log(::std::string const & name,
				 ::std::string const & what,
				 char const * const base_file_name,
				 char const * const file_name,
				 int const line) 
{
    // if this does not work -- we're done.
    ::std::cerr << "PANIC LOG: " 
		<< name << " " 
		<< what << " [ " 
		<< base_file_name << " "
		<< file_name << " "
		<< line << " ]" 
		<< ::std::endl;
}

void Logging_Facility::log(Level_t const level,
			   Type_t const type,
			   ::std::string const & name,
			   ::std::string const & what,
			   char const * const base_file_name,
			   char const * const file_name,
			   int const line) 
    try
{
    DIAGNOSTICS_LOGGING_FACILITY_LOCK_GUARD;
    if(DIAGNOSTICS_LOGGING_FACILITY_LOCK_IS_NESTED)
	DIAGNOSTICS_PANIC_LOG("Recursive Lock: Logging_Facility::log(",
			      ::std::string(level_to_string(level)) + ","
			      + type_to_string(type) + ","
			      + name + ","
			      + what + ","
			      + base_file_name + ","
			      + file_name + ","
			      + internal::to_string(line)
			      + ")");

    // aborts if instance fails (precisely, the internal cstr)
    // should not throw at all -- since the loggers should not throw. 
    INTERNAL_NAMESPACE::Logging_Implementation::instance()->log
	(level,type,name,what,base_file_name,file_name,line);
}
catch(...)
{
    // if something goes wrong, i.e. a logger throwed, out of memory, we still try...
    DIAGNOSTICS_PANIC_LOG("Unexpected exception in Logging_Facility::log(",
			  (::std::string(level_to_string(level)) + ","
			   + type_to_string(type) + ","
			   + name + ","
			   + what + ","
			   + base_file_name + ","
			   + file_name + ","
			   + internal::to_string(line)
			   + ")")); 
}


DIAGNOSTICS_NAMESPACE_END;
