/**
 * @file diagnostics/interface/logger/stream_logger.cpp
 *
 * @brief [LEVEL: alpha] Implementation of the @ref Stream_Logger class
 *
 * $Id: stream_logger.cpp,v 1.2 2003/05/08 12:06:55 christian Exp $
 *
 * @author Christian Schallhart
 */

#include <diagnostics/logger/stream_logger.hpp>

#include <diagnostics/frame/record.hpp>

DIAGNOSTICS_NAMESPACE_BEGIN;

Stream_Logger::~Stream_Logger()
{
}


Stream_Logger::Stream_Logger(::std::ostream & stream) 
    : m_stream(stream)
{
}

void Stream_Logger::log(Record const & record)
{
    m_stream << record << ::std::endl;
}

void Stream_Logger::close()
{
}


DIAGNOSTICS_NAMESPACE_END;
