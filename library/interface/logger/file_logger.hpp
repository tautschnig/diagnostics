
#ifndef DIAGNOSTICS__FILE_LOGGER_HPP__INCLUDE_GUARD
#define DIAGNOSTICS__FILE_LOGGER_HPP__INCLUDE_GUARD

#include <diagnostics/frame/config.hpp>
#include <diagnostics/logger/stream_logger.hpp>

#include <string>
#include <fstream>

DIAGNOSTICS_NAMESPACE_BEGIN;

class File_Logger :
    public Stream_Logger
{
    typedef Stream_Logger Super;
public:
    /** 
     * @throw never
     */
    virtual ~File_Logger();
    
    File_Logger(::std::string const & file_Name);

    /**
     * @throw never
     */
    virtual void close();
private:
    ::std::ofstream m_file_stream;
};


DIAGNOSTICS_NAMESPACE_END;

#endif
