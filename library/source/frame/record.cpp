/**
 * @file
 * $Id: record.cpp,v 1.5 2003/03/16 15:13:03 christian Exp $
 *
 * @author Christian Schallhart
 *
 * @brief Implementation of Record
 */

#include <diagnostics/frame/record.hpp>

#include <diagnostics/macros/panic_log.hpp>


DIAGNOSTICS_NAMESPACE_BEGIN;

Record::Record(Level_t const level,
	       Type_t const type,
	       ::std::string const & name,
	       ::std::string const & what,
	       char const * const base_file_name,
	       char const * const file_name,
	       int const line
#if DIAGNOSTICS_SYSTEM_CALLS_ENABLED == 1
	       ,
	       Pid_t const pid,
	       Tid_t const tid,
	       Sec_t const sec,
	       Usec_t const usec,
	       char const * const hostname
#endif
	       ) 
    throw() 
    try 
    : m_level(level),
      m_type(type),
      m_name(name),
      m_what(what),
      m_base_file_name(base_file_name),
      m_file_name(file_name),
      m_line(line)
#if DIAGNOSTICS_SYSTEM_CALLS_ENABLED == 1
      ,
      m_pid(pid),
      m_tid(tid),
      m_sec(sec),
      m_usec(usec),
      m_hostname(hostname)
#endif
{
}
catch(...)
{
    DIAGNOSTICS_PANIC_LOG("unexcepted exception in Record::Record(...)","");
}

Record::Record(Self const & other) 
    throw()
    try 
    : m_level(other.m_level),
      m_type(other.m_type),
      m_name(other.m_name),
      m_what(other.m_what),
      m_base_file_name(other.m_base_file_name),
      m_file_name(other.m_file_name),
      m_line(other.m_line)
#if DIAGNOSTICS_SYSTEM_CALLS_ENABLED == 1
      ,
      m_pid(other.m_pid),
      m_tid(other.m_tid),
      m_sec(other.m_sec),
      m_usec(other.m_usec),
      m_hostname(other.m_hostname)
#endif
{
}
catch(...)
{
    DIAGNOSTICS_PANIC_LOG("unexcepted exception in Record::Record(Self const & other)","");
}


DIAGNOSTICS_NAMESPACE_END;
