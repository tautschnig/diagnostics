
#ifndef DIAGNOSTICS__STREAM_LOGGER_HPP__INCLUDE_GUARD
#define DIAGNOSTICS__STREAM_LOGGER_HPP__INCLUDE_GUARD

#include <diagnostics/frame/config.hpp>
#include <diagnostics/frame/logger.hpp>

#include <iostream>

DIAGNOSTICS_NAMESPACE_BEGIN;

class Stream_Logger :
    public Logger
{
public:
    virtual ~Stream_Logger() 
	throw();
    
    Stream_Logger(::std::ostream & stream) 
	throw();
    
    virtual void log(Record const & record) 
	throw();

    virtual void close()
	throw();
private:
    ::std::ostream & m_stream;
};


DIAGNOSTICS_NAMESPACE_END;

#endif
