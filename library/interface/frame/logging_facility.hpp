
#ifndef DIAGNOSTICS__FRAME__LOGGING_FACILITY_HPP__INCLUDE_GUARD
#define DIAGNOSTICS__FRAME__LOGGING_FACILITY_HPP__INCLUDE_GUARD

#include <diagnostics/frame/namespace.hpp>
#include <diagnostics/frame/level.hpp>
#include <diagnostics/frame/type.hpp>

#include <string>

DIAGNOSTICS_NAMESPACE_BEGIN;

class Logging_Facility
{
public:
    static void log(Level_t const level,
		    Type_t const type,
		    ::std::string const & name,
		    ::std::string const & what,
		    char const * const base_File_Name,
		    char const * const file_Name,
		    int const line) 
	throw();

    static void panic_log(::std::string const & name,
			  ::std::string const & what,
			  char const * const base_File_Name,
			  char const * const file_Name,
			  int const line) 
	throw();
};


DIAGNOSTICS_NAMESPACE_END;

#endif
