
#include <diagnostics/frame/record.hpp>

#include <diagnostics/macros/panic_log.hpp>


DIAGNOSTICS_NAMESPACE_BEGIN;

Record::Record(Level_t const level,
	       Type_t const type,
	       ::std::string const & name,
	       ::std::string const & what,
	       char const * const base_File_Name,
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
    try 
    : m_level(level),
      m_type(type),
      m_name(name),
      m_what(what),
      m_base_File_Name(base_File_Name),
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
    DIAGNOSTICS_PANIC_LOG("unexcepted exception during record construction","");
}

Record::Record(Self const & other) 
    throw()
    try 
    : m_level(other.m_level),
      m_type(other.m_type),
      m_name(other.m_name),
      m_what(other.m_what),
      m_base_File_Name(other.m_base_File_Name),
      m_file_Name(other.m_file_Name),
      m_line(other.m_line)
#if DIAGNOSTICS_USE_ACE == 1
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
    DIAGNOSTICS_PANIC_LOG("unexcepted exception during record construction","");
}


void Record::print(::std::ostream & stream)
{
}



DIAGNOSTICS_NAMESPACE_END;
