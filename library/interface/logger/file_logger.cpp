
#include <diagnostics/logger/file_logger.hpp>

#include <diagnostics/frame/logging_config_exception.hpp>

DIAGNOSTICS_NAMESPACE_BEGIN;

File_Logger::~File_Logger()
{
}

File_Logger::File_Logger(::std::string const & file_name) :
    Stream_Logger(m_file_stream),
    m_file_stream(file_name.c_str(),::std::ios::app)
{
    if(!m_file_stream.good()) throw Logging_Config_Exception("Could not open file '" + file_name + "'");
}

File_Logger::File_Logger(::std::string const & file_name, ::std::ofstream::openmode const mode) :
    Stream_Logger(m_file_stream),
    m_file_stream(file_name.c_str(),mode)
{
    if(!m_file_stream.good()) throw Logging_Config_Exception("Could not open file '" + file_name + "'");
}


void File_Logger::close()
{
    m_file_stream.close();
}


DIAGNOSTICS_NAMESPACE_END;
