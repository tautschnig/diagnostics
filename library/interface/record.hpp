
#ifndef DIAGNOSTICS__RECORD_HPP__INCLUDE_GUARD
#define DIAGNOSTICS__RECORD_HPP__INCLUDE_GUARD

#include <diagnostics/config.hpp>

#include <string>

DIAGNOSTICS_NAMESPACE_BEGIN;

class Record
{
private:
    typedef Record Self;
public:
    typedef enum {
	block_enter=0,
	block_exit=1,

	procedure_enter=2,
	procedure_exit=3,

	method_enter=4,
	method_exit=5,

	trace=6,
	trace_binary=7,

	failed_assertion=8,
	
	unexpected_exception=9,
	wrong_exception=10,
	
	testcase_enter=11,
	testcase_exit=12
    } Type_t;

    typedef enum {
	production=0,
	debug=1,
	audit=2,
	test=3
    } Level_t;
    

    Record(Level_t const level,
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
	throw();

    Record(Self const &) 
	throw();

    inline Level_t               level()        const throw() { return m_level; }
    inline Type_t                type()         const throw() { return m_type; }
    inline ::std::string const & name()         const throw() { return m_name; }
    inline ::std::string const & what()         const throw() { return m_what; }
    inline ::std::string const & include_Root() const throw() { return m_include_Root; }
    inline ::std::string const & file_Name()    const throw() { return m_file_Name; }
    inline int                   line()         const throw() { return m_line; }
						
#if DIAGNOSTICS_USE_ACE == 1
    inline Pid_t                 pid()          const throw() { return m_pid; }
    inline Tid_t                 tid()          const throw() { return m_tid; }
    inline Sec_t                 sec()          const throw() { return m_sec; }
    inline Usec_t                usec()         const throw() { return m_usec; }
    inline ::std::string const & hostname()     const throw() { return m_hostname; }
#endif

private:
    Level_t m_level;
    Type_t m_type;
    ::std::string m_name;
    ::std::string m_what;
    ::std::string m_include_Root;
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
