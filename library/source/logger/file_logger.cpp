
#include <diagnostics/logger/file_logger.hpp>

DIAGNOSTICS_NAMESPACE_BEGIN;

File_Logger::~File_Logger()
    throw()
{
}

File_Logger::File_Logger(::std::string const & file_name) :
    Super(m_file_stream),
    m_file_stream(file_name.c_str())
{
}

void File_Logger::close()
    throw()
{
    m_file_stream.close();
}


DIAGNOSTICS_NAMESPACE_END;
