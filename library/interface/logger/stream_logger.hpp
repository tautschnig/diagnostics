/**
 * @file diagnostics/logger/stream_logger.hpp
 *
 * @brief [LEVEL: pre-alpha] The @ref Stream_Logger class
 *
 * $Id: stream_logger.hpp,v 1.7 2003/04/23 20:58:22 christian Exp $
 *
 * @author Christian Schallhart
 *
 * @todo document -- add test cases
 */

#ifndef DIAGNOSTICS__STREAM_LOGGER_HPP__INCLUDE_GUARD
#define DIAGNOSTICS__STREAM_LOGGER_HPP__INCLUDE_GUARD

// used as base class
#include <diagnostics/frame/logger.hpp>

// used in the interface by reference
#include <iostream>

DIAGNOSTICS_NAMESPACE_BEGIN;

class Stream_Logger :
    public Logger
{
public:
    /**
     * @throw never
     */
    virtual ~Stream_Logger();
    
    
    Stream_Logger(::std::ostream & stream);

    
    /**
     * @throw never
     */
    virtual void log(Record const & record);

    /**
     * @throw never
     */
    virtual void close();
private:
    ::std::ostream & m_stream;
};


DIAGNOSTICS_NAMESPACE_END;

#endif
