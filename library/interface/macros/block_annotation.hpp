/**
 * @file diagnostics/marcos/block_annotation.hpp
 *
 * $Id: block_annotation.hpp,v 1.5 2003/06/09 23:21:23 christian Exp $
 *
 * @author Christian Schallhart
 *
 * @brief [LEVEL: alpha] The @ref DIAGNOSTICS_BASE_BLOCK_ENTER and
 * @ref DIAGNOSTICS_BASE_BLOCK_EXIT macros.
 */
#ifndef DIAGNOSTICS__MACROS__BLOCK_GUARD_HPP__INCLUDE_GUARD
#define DIAGNOSTICS__MACROS__BLOCK_GUARD_HPP__INCLUDE_GUARD

// ::diagnostics::logging_facility::log
#include <diagnostics/frame/logging_facility.hpp>

// basefile and the like
#include <diagnostics/frame/pp_config.hpp>

DIAGNOSTICS_NAMESPACE_BEGIN;
INTERNAL_NAMESPACE_BEGIN;

/**
 * @brief helper for enter/exit log-messages. Constructor sends the enter,
 * destructor sends the exit record.
 */
template<Type_t TYPE_ENTER,Type_t TYPE_EXIT,Level_t LEVEL,int CUSTOM,int LINE>
class Block_Guard
{
public:
    inline Block_Guard(::std::string const & name,
		       ::std::string const & what,
		       char const * const base_file_name,
		       char const * const file_name) :
	m_name(name),
	m_what(what),
	m_base_file_name(base_file_name),
	m_file_name(file_name)
    {
	::DIAGNOSTICS_NAMESPACE::Logging_Facility::log
	      (LEVEL, 
	       TYPE_ENTER,
	       CUSTOM,
	       m_name,
	       m_what,
	       m_base_file_name,
	       m_file_name,
	       LINE);
    }
    inline ~Block_Guard()
    {
	::DIAGNOSTICS_NAMESPACE::Logging_Facility::log
	      (LEVEL, 
	       TYPE_EXIT,
	       CUSTOM,
	       m_name,
	       m_what,
	       m_base_file_name,
	       m_file_name,
	       LINE);
    }
private:
    ::std::string const m_name;
    ::std::string const m_what;
    char const * const m_base_file_name;
    char const * const m_file_name;
};

INTERNAL_NAMESPACE_END;
DIAGNOSTICS_NAMESPACE_END;

/**
 * @brief Sets up block guard. 
 *
 * @note The line/file/basefile information is taken from the entering position
 *
 * @param LEVEL the log level of type @ref Level_t to be used int the entering/exit messages
 * @param TYPE_ENTER the type of log-message to be generated when entering the block (of type @ref Type_t)
 * @param TYPE_EXIT the type of log-message to be generated when exiting the block (of type @ref Type_t)
 * @param NAME the name field to be used in the entering/exit log message 
 * @param WHAT the what field to be used in the entering/exit log message 
 *
 * @test library/interface/macros/block_annotation.t.cpp
 */
#define DIAGNOSTICS_BASE_BLOCK_GUARD(LEVEL,TYPE_ENTER,TYPE_EXIT,CUSTOM,NAME,WHAT) \
          ::DIAGNOSTICS_NAMESPACE::INTERNAL_NAMESPACE::Block_Guard< \
                          TYPE_ENTER, \
                          TYPE_EXIT, \
                          LEVEL, \
                          CUSTOM, \
                          __LINE__ > \
				diagnostics__internal__block_guard(NAME,WHAT, DIAGNOSTICS_BASE_FILE, __FILE__)


/**
 * @brief Sets up block enter/exit combination. 
 *
 * Equivalent to { @ref DIAGNOSTICS_BASE_BLOCK_GUARD(LEVEL,TYPE_ENTER,TYPE_EXIT,NAME,WHAT) { ... } }
 *
 * @test library/interface/macros/block_annotation.t.cpp
 */
#define DIAGNOSTICS_BASE_BLOCK_ENTER(LEVEL,TYPE_ENTER,TYPE_EXIT,CUSTOM,NAME,WHAT) \
          do { DIAGNOSTICS_BASE_BLOCK_GUARD(LEVEL,TYPE_ENTER,TYPE_EXIT,CUSTOM,NAME,WHAT); { 
/**
 * @brief closes a @ref DIAGNOSTICS_BASE_BLOCK_ENTER.
 */
#define DIAGNOSTICS_BASE_BLOCK_EXIT } } while(false)



#endif
