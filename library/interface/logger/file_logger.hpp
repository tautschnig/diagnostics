/**
 * @file diagnostics/logger/file_logger.hpp
 *
 * @brief [LEVEL: pre-alpha] The @ref File_Logger class
 *
 * $Id: file_logger.hpp,v 1.7 2003/04/23 20:58:22 christian Exp $
 *
 * @author Christian Schallhart
 *
 * @todo document -- add test cases
 */
#ifndef DIAGNOSTICS__FILE_LOGGER_HPP__INCLUDE_GUARD
#define DIAGNOSTICS__FILE_LOGGER_HPP__INCLUDE_GUARD

// used as base class
#include <diagnostics/logger/stream_logger.hpp>

// used in the interface by reference
#include <string>

// used in the implementation by value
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
