
#include <diagnostics/logger/file_logger.hpp>

DIAGNOSTICS_NAMESPACE_BEGIN;

File_Logger::File_Logger(::std::string const & file_Name) :
    Super(m_file_stream),
    m_file_stream(file_Name.c_str())
{
}


DIAGNOSTICS_NAMESPACE_END;
