
#ifndef DIAGNOSTICS__FRAME__RECORD_HPP__INCLUDE_GUARD
#define DIAGNOSTICS__FRAME__RECORD_HPP__INCLUDE_GUARD

#include <diagnostics/frame/config.hpp>
#include <diagnostics/frame/level.hpp>
#include <diagnostics/frame/type.hpp>

#include <string>
#include <iostream>

DIAGNOSTICS_NAMESPACE_BEGIN;

class Record
{
private:
    typedef Record Self;
public:
    Record(Level_t const level,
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
	throw();

    Record(Self const &) 
	throw();

    inline Level_t               level()        const throw() { return m_level; }
    inline Type_t                type()         const throw() { return m_type; }
    inline ::std::string const & name()         const throw() { return m_name; }
    inline ::std::string const & what()         const throw() { return m_what; }
    inline ::std::string const & base_File_Name() const throw() { return m_base_File_Name; }
    inline ::std::string const & file_Name()    const throw() { return m_file_Name; }
    inline int                   line()         const throw() { return m_line; }
						
#if DIAGNOSTICS_USE_ACE == 1
    inline Pid_t                 pid()          const throw() { return m_pid; }
    inline Tid_t                 tid()          const throw() { return m_tid; }
    inline Sec_t                 sec()          const throw() { return m_sec; }
    inline Usec_t                usec()         const throw() { return m_usec; }
    inline ::std::string const & hostname()     const throw() { return m_hostname; }
#endif

    void print(::std::ostream & stream);

private:
    Level_t m_level;
    Type_t m_type;
    ::std::string m_name;
    ::std::string m_what;
    ::std::string m_base_File_Name;
    ::std::string m_file_Name;
    int m_line;

#if DIAGNOSTICS_USE_ACE == 1
    Pid_t m_pid;
    Tid_t m_tid;
    Sec_t m_sec;
    Usec_t m_usec;
    ::std::string m_hostname;
#endif
};

DIAGNOSTICS_NAMESPACE_END;

#endif
