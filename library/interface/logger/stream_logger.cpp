/**
 * @file library/interface/logger/stream_logger.cpp
 *
 * @brief [LEVEL: alpha] Implementation of the @ref diagnostics::Stream_Logger class
 *
 * $Id: stream_logger.cpp,v 1.7 2003/07/28 19:28:49 christian Exp $
 *
 * @author Christian Schallhart
 */

#include <diagnostics/logger/stream_logger.hpp>

// for DIAGNOSTICS_PANIC_LOG
#include <diagnostics/frame/logging_facility.hpp>

#include <diagnostics/frame/record.hpp>

#include <diagnostics/frame/logging_config_exception.hpp>

#include "library/source/util/to_string.hpp"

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
    using ::diagnostics::internal::to_string;
    m_stream << record << ::std::endl;
    if(!m_stream.good()) 
	DIAGNOSTICS_PANIC_LOG("Stream Logger is unable to write record: " + to_string(record));
}

void Stream_Logger::close()
{
}


DIAGNOSTICS_NAMESPACE_END;
