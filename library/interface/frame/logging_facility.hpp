/**
 * @file diagnostics/frame/logging_facility.hpp
 *
 * @brief [LEVEL: alpha] The @ref Logging_Facility facade
 *
 * $Id: logging_facility.hpp,v 1.11 2003/05/16 12:10:35 christian Exp $
 *
 * @author Christian Schallhart
 *
 */

#ifndef DIAGNOSTICS__FRAME__LOGGING_FACILITY_HPP__INCLUDE_GUARD
#define DIAGNOSTICS__FRAME__LOGGING_FACILITY_HPP__INCLUDE_GUARD

// used in the interface by value
#include <diagnostics/frame/level.hpp>

// used in the interface by value
#include <diagnostics/frame/type.hpp>

// used for the macro interface
#include <diagnostics/frame/pp_config.hpp>

// used in the interface by reference
#include <string>

DIAGNOSTICS_NAMESPACE_BEGIN;

/**
 * @class Logging_Facility diagnostics/frame/logging_facility.hpp
 *
 * @brief The Logging_Facility facade is used to send log messages
 * into the logging framework. 
 *
 * The Logging_Facility is designed to be a minimal interface which
 * has to be known by a user of the diagnostic framework. The macros
 * and guards of the file annotations.hpp file are solely built atop
 * this class.
 *
 * @test library/interface/frame/logging_facility.t.cpp
 *
 * @nosubgrouping 
 */
class Logging_Facility
{
    ////////////////////////////////////////////////////////////////////////////////
    /**
     * @name Static Modifiers
     * @{
     */
public:
    /**
     * @brief The main interface into the logging framework. 
     *
     * @a name should contain the static information of the log
     * message, such as the name of a trace point. @a what should
     * contain the dynamic part of the log message, such as a value of
     * some variable at a trace point. The distinction between @a name
     * and @a what is somewhat fuzzy, however, for each @a type of
     * message, we give a definition of the contents of both
     * arguments.  @a base_file_name contains the name of the file
     * which was the root of the include graph, i.e., if an error in
     * an included pice of code occurs, @a base_file_name is the name
     * of file which included the code. @a file_name is set to
     * __FILE__ and @a line to __LINE__.
     *
     * These arguments are used to construct a @ref Record which is
     * then presented to each @ref Logger which is registered to the
     * logging framework (via @ref Logging_Config::register_logger).
     *
     * @throw never -- internal errors are reported via
     * @a panic_log
     *
     * @attention The first call @ref Logging_Facility::log or to one
     * of methods of @ref Logging_Config might cause a call to abort,
     * if the initialization of the logging framework fails.
     */
    static void log(Level_t const level,
		    Type_t const type,
		    ::std::string const & name,
		    ::std::string const & what,
		    char const * const base_file_name,
		    char const * const file_name,
		    int const line);

    /**
     * @brief panic_log is used inside of the logging framework and by
     * implementations @ref Logger to generate error messages.
     * 
     * For the arguments, see @ref log. The effect of calling @ref
     * panic_log is simple: The arugments are printed via ::std::cerr. 
     *
     * @throw never -- and if it throws, everything is lost. 
     */
    static void panic_log(::std::string const & name,
			  ::std::string const & what,
			  char const * const base_file_name,
			  char const * const file_name,
			  int const line);
    // @}
};


DIAGNOSTICS_NAMESPACE_END;


/**
 * @brief basis for all logging -- adds the basefile, file and line
 * and sends calls @ref Logging_Facility::log.
 *
 * @param LEVEL must be of type @ref Level_t
 * @param TYPE must of type @ref Type_t
 * @param NAME must be convertible to ::std::string (should represent static information)
 * @param WHAT must be convertible to ::std::string (should represent dynamic information)
 */
#define DIAGNOSTICS_BASE_LOG_(LEVEL,TYPE,NAME,WHAT) \
::DIAGNOSTICS_NAMESPACE::Logging_Facility::log( \
(LEVEL), \
(TYPE),  \
(NAME), \
(WHAT), \
DIAGNOSTICS_BASE_FILE, \
__FILE__, \
__LINE__)


/**
 * @brief differing from @ref DIAGNOSTICS_BASE_LOG_ only in that this
 * marcor adds ::DIAGNOSTICS_NAMESPACE:: to @a LEVEL and @a TYPE.
 */
#define DIAGNOSTICS_BASE_LOG(LEVEL,TYPE,NAME,WHAT) \
DIAGNOSTICS_BASE_LOG_(::DIAGNOSTICS_NAMESPACE::LEVEL, ::DIAGNOSTICS_NAMESPACE::TYPE,(NAME),(WHAT))

/**
 * @brief basis for all panic logging -- adds the basefile, file and line
 * and sends calls @ref Logging_Facility::panic_log.
 *
 * @param NAME must be convertible to ::std::string (should represent static information)
 * @param WHAT must be convertible to ::std::string (should represent dynamic information)
 */
#define DIAGNOSTICS_PANIC_LOG(NAME,WHAT) \
::DIAGNOSTICS_NAMESPACE::Logging_Facility::panic_log( \
 NAME, \
 WHAT, \
DIAGNOSTICS_BASE_FILE, \
__FILE__, \
__LINE__)


#endif
