
#ifndef DIAGNOSTICS__LOGGER_HPP__INCLUDE_GUARD
#define DIAGNOSTICS__LOGGER_HPP__INCLUDE_GUARD

#include <diagnostics/config.hpp>
#include <diagnostics/record.hpp>

DIAGNOSTICS_NAMESPACE_BEGIN;

class Logger
{
public:
    virtual ~Logger();

    virtual void log(Record const & record) 
	throw()=0;
    
};


DIAGNOSTICS_NAMESPACE_END;

#endif
