
#include <diagnostics/record.hpp>


DIAGNOSTICS_NAMESPACE_BEGIN;

Record::Record(Level_t const level,
	       Type_t const type,
	       char const * const name,
	       char const * const what,
	       char const * const include_Root,
	       char const * const file_Name,
	       int const line
#if DIAGNOSTICS_USE_ACE == 1
	       ,
	       Pid_t const pid,
	       Tid_t const tid,
	       Sec_t const sec,
	       Usec_t const usec,
	       char const * const hostname
#endif
	       ) 
    throw() 
    try :
    m_level(level),
    m_type(type),
    m_name(name),
    m_what(what),
    m_include_Root(include_Root),
    m_file_Name(file_Name),
    m_line(line)
#if DIAGNOSTICS_USE_ACE == 1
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
}

Record::Record(Self const & other) 
    throw()
    try :
    m_level(m_level),
    m_type(m_type),
    m_name(m_name),
    m_what(m_what),
    m_include_Root(m_include_Root),
    m_file_Name(m_file_Name),
    m_line(m_line)
#if DIAGNOSTICS_USE_ACE == 1
    ,
    m_pid(m_pid),
    m_tid(m_tid),
    m_sec(m_sec),
    m_usec(m_usec),
    m_hostname(m_hostname)
#endif
{
}
catch(...)
{
}



DIAGNOSTICS_NAMESPACE_END;
