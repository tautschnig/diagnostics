/*
 * Diagnostics - A Framework for Program Monitoring and Diagnostics
 * Copyright (C) 2002-2005 Christian Schallhart
 *
 * For permission to use, modify, copy, or distribute this software,
 * contact the author (christian@schallhart.net). 
 */

/**
 * @file library/interface/logger/intending_file_logger.hpp
 *
 * @brief [LEVEL: alpha] Implementation of the @ref ::diagnostics::Intending_File_Logger class
 *
 * $Id: intending_file_logger.cpp,v 1.4 2005/06/23 09:54:21 esdentem Exp $
 *
 * @author Christian Schallhart
 */
#include <diagnostics/logger/intending_file_logger.hpp>

#include <diagnostics/frame/logging_config_exception.hpp>

DIAGNOSTICS_NAMESPACE_BEGIN;

Intending_File_Logger::~Intending_File_Logger()
{
}

Intending_File_Logger::Intending_File_Logger(::std::string const & file_name) :
    Intending_Stream_Logger(m_file_stream),
    m_file_stream(file_name.c_str(),::std::ios::app)
{
    if(!m_file_stream.good()) throw Logging_Config_Exception("Could not open file '" + file_name + "'");
}

Intending_File_Logger::Intending_File_Logger(::std::string const & file_name, ::std::ofstream::openmode const mode) :
    Intending_Stream_Logger(m_file_stream),
    m_file_stream(file_name.c_str(),mode)
{
    if(!m_file_stream.good()) throw Logging_Config_Exception("Could not open file '" + file_name + "'");
}


void Intending_File_Logger::close()
{
    m_file_stream.close();
}


DIAGNOSTICS_NAMESPACE_END;

// vim:ts=4:sw=4
