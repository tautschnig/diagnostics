/**
 * @file "library/interface/frame/record.cpp"
 *
 * $Id: record.cpp,v 1.2 2003/06/09 23:21:16 christian Exp $
 *
 * @author Christian Schallhart
 *
 * @brief [LEVEL: alpha] Implementation of @ref Record
 */

#include <diagnostics/frame/record.hpp>

DIAGNOSTICS_NAMESPACE_BEGIN;

Record::Record(Level_t const level,
	       Type_t const type,
	       int const custom,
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
    : m_level(level),
      m_type(type),
      m_custom(custom),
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

Record::Record(Self const & other) 
    : m_level(other.m_level),
      m_type(other.m_type),
      m_custom(other.m_custom),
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

Record & Record::operator=(Self const & other)
{
    m_level=other.m_level;
    m_type=other.m_type;
    m_custom=other.m_custom;
    m_name=other.m_name;
    m_what=other.m_what;
    m_base_file_name=other.m_base_file_name;
    m_file_name=other.m_file_name;
    m_line=other.m_line;
#if DIAGNOSTICS_SYSTEM_CALLS_ENABLED == 1
    m_pid=other.m_pid;
    m_tid=other.m_tid;
    m_sec=other.m_sec;
    m_usec=other.m_usec;
    m_hostname=other.m_hostname;
#endif
    return *this;
}

bool Record::operator==(Self const & other) const
{
    return m_level==other.m_level
	&& m_type==other.m_type
	&& m_custom==other.m_custom
	&& m_name==other.m_name
	&& m_what==other.m_what
	&& m_base_file_name==other.m_base_file_name
	&& m_file_name==other.m_file_name
	&& m_line==other.m_line
#if DIAGNOSTICS_SYSTEM_CALLS_ENABLED == 1
	&& m_pid==other.m_pid
	&& m_tid==other.m_tid
	&& m_sec==other.m_sec
	&& m_usec==other.m_usec
	&& m_hostname==other.m_hostname
#endif
	;
}


DIAGNOSTICS_NAMESPACE_END;

::std::ostream & operator<<(::std::ostream & stream, ::diagnostics::Record const & record)
{
    using namespace ::diagnostics;
    
    stream << level_to_string(record.level()) << " "
	   << type_to_string(record.type()) << " "
	   << record.custom() << " " 
	   << record.name() << " " 
	   << record.what() << " ["
	   << record.base_file_name() << " "
	   << record.file_name() << " "
	   << record.line() << "] "
#if DIAGNOSTICS_SYSTEM_CALLS_ENABLED == 1
	   << record.pid() << "/" 
	   << record.tid() << "/"
	   << record.sec() << "-"
	   << record.usec() << " " 
	   << record.hostname()
#endif
	;
    return stream;
}
