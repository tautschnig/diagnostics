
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

//    char const * const level_str(level_to_string(record.level()));
//    char const * const type_str(type_to_string(record.type()));
//    
//    m_stream << level_str << " "
//	     << type_str << " "
//	     << record.name() << " " 
//	     << record.what() << " ["
//	     << record.base_file_name() << " "
//	     << record.file_name() << " "
//	     << record.line() << "] "
//#if DIAGNOSTICS_SYSTEM_CALLS_ENABLED == 1
//	     << record.pid() << "/" 
//	     << record.tid() << "/"
//	     << record.sec() << "-"
//	     << record.usec() << " " 
//	     << record.hostname()
//#endif
//	     << ::std::endl;
//    
//
}

void Stream_Logger::close()
{
}


DIAGNOSTICS_NAMESPACE_END;
