/**
 * @file diagnostics/frame/record.hpp
 *
 * @brief [LEVEL: alpha] The @ref Record class
 *
 * $Id: record.hpp,v 1.12 2003/06/09 23:21:17 christian Exp $
 *
 * @author Christian Schallhart
 */

#ifndef DIAGNOSTICS__FRAME__RECORD_HPP__INCLUDE_GUARD
#define DIAGNOSTICS__FRAME__RECORD_HPP__INCLUDE_GUARD

// used in the interface for compile time switching
#include <diagnostics/frame/config.hpp>

// used in the interface by value
#include <diagnostics/frame/level.hpp>

// used in the interface by value
#include <diagnostics/frame/type.hpp>

// used in the interface by reference
// used in the implementation by value
#include <string>

// used in the interface by reference
#include <iostream>

DIAGNOSTICS_NAMESPACE_BEGIN;

/**
 * @class Record diagnostics/frame/record.hpp
 *
 * @brief A Record is constructed for each invocation of @ref
 * Logging_Facility::log. If @ref DIAGNOSTICS_SYSTEM_CALLS_ENABLED ==
 * 1 then, in addition to the arguments of the log-method, a Record
 * has further fields, which contain the hostname, the process id, the
 * thread id and a time stamp.
 *
 * This class is intentionally kept flat, so for example no printing
 * capabilities are added to it. It is a pure data-carrier. 
 *
 * @test executables/unittest/frame/record.t.cpp
 *
 * @nosubgrouping
 */
class Record
{
    ////////////////////////////////////////////////////////////////////////////////
    /**
     * @name Types
     * @{
     */
private:
    typedef Record Self;
    // @}

    ////////////////////////////////////////////////////////////////////////////////
    /**
     * @name Disallowed Creation
     * @{
     */
private:
    Record();
    // @}

    ////////////////////////////////////////////////////////////////////////////////
    /**
     * @name Creation
     * @{
     */
public:
    /**
     * @brief assembly cstr  -- copies everything
     *
     * @throw never
     */
    Record(Level_t const level,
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
	   );

    /**
     * @brief copy cstr -- copies everything
     *
     * @throw never 
     */
    Record(Self const &);

    /**
     * @throw never
     */
    Self & operator=(Self const &r);

    /**
     * @throw never
     */
    bool operator==(Self const &r) const;

    /**
     * @throw never
     */
    inline bool operator!=(Self const &r) const { return !operator==(r); }
    

    // @}

    ////////////////////////////////////////////////////////////////////////////////
    /*
     * @name Accessors
     * @{
     */
public:
    inline Level_t               level()        const   { return m_level; }
    inline Type_t                type()         const   { return m_type; }
    inline ::std::string const & name()         const   { return m_name; }
    inline ::std::string const & what()         const   { return m_what; }
    inline ::std::string const & base_file_name() const { return m_base_file_name; }
    inline ::std::string const & file_name()    const   { return m_file_name; }
    inline int                   line()         const   { return m_line; }
    inline int                   custom()       const   { return m_custom; }
    
						
#if DIAGNOSTICS_SYSTEM_CALLS_ENABLED == 1
    inline Pid_t                 pid()          const   { return m_pid; }
    inline Tid_t                 tid()          const   { return m_tid; }
    inline Sec_t                 sec()          const   { return m_sec; }
    inline Usec_t                usec()         const   { return m_usec; }
    inline ::std::string const & hostname()     const   { return m_hostname; }
#endif
    // *}

    ////////////////////////////////////////////////////////////////////////////////
    /**
     * @name Encapsulated States
     * @{
     */
private:
    Level_t m_level;
    Type_t m_type;
    int m_custom;
    ::std::string m_name;
    ::std::string m_what;
    ::std::string m_base_file_name;
    ::std::string m_file_name;
    int m_line;

#if DIAGNOSTICS_SYSTEM_CALLS_ENABLED == 1
    Pid_t m_pid;
    Tid_t m_tid;
    Sec_t m_sec;
    Usec_t m_usec;
    ::std::string m_hostname;
#endif
    // @}
};

DIAGNOSTICS_NAMESPACE_END;


::std::ostream & operator<<(::std::ostream & stream, ::diagnostics::Record const & record);

#endif
