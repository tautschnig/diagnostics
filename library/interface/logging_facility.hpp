
#ifndef DIAGNOSTICS__LOGGING_FACILITY_HPP__INCLUDE_GUARD
#define DIAGNOSTICS__LOGGING_FACILITY_HPP__INCLUDE_GUARD

#include <diagnostics/namespace.hpp>
#include <diagnostics/level.hpp>
#include <diagnostics/type.hpp>

DIAGNOSTICS_NAMESPACE_BEGIN;

class Logging_Facility
{
public:
    static void log(Level_t const level,
		    Type_t const type,
		    char const * const name,
		    char const * const what,
		    char const * const base_File_Name,
		    char const * const file_Name,
		    int const line) 
	throw();
};

#define DIAGNOSTICS_LOGGING_FACILITY_LOG(LEVEL,TYPE,NAME,WHAT) \
::DIAGNOSTICS_NAMESPACE::Logging_Facility::log( \
::DIAGNOSTICS_NAMESPACE::LEVEL, \
::DIAGNOSTICS_NAMESPACE::TYPE,  \
 NAME, \
 WHAT, \
DIAGNOSTICS_BASE_FILE, \
__FILE__, \
__LINE__)


DIAGNOSTICS_NAMESPACE_END;

#endif
