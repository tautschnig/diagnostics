/**
 * @file
 * $Id: type.hpp,v 1.5 2003/03/16 02:43:01 christian Exp $
 *
 * @author Christian Schallhart
 *
 * @brief definition of the message and record types
 */

#ifndef DIAGNOSTICS__FRAME__TYPE_HPP__INCLUDE_GUARD
#define DIAGNOSTICS__FRAME__TYPE_HPP__INCLUDE_GUARD

#include <diagnostics/frame/namespace.hpp>

DIAGNOSTICS_NAMESPACE_BEGIN;

/**
 * @brief The message types determine the meaning of a log message,
 * i.e., depending on the type of message, the name and what have
 * specific contents -- see @ref Logging_Facility::log.
 */
typedef enum {
    /**
     * Entering a block. Name and What are free to the user. Name
     * should describe the block, what the value of the significant
     * variables.
     */
    type_block_enter=0,
    /**
     * Leaving a block -- all values (including file_name, base_file_name and line)
     * are identical to those of the corresponding type_block_enter.
     */
    type_block_exit=1,

    /**
     * Entering a free procedure. Name is set to the
     * procedure name. What is free to the user -- and should be used
     * log the invocation parameters.
     */
    type_procedure_enter=2,
    /**
     * Leaving a procedure -- all values (including file_name, base_file_name and line)
     * are identical to those of the corresponding type_procedure_enter.
     */
    type_procedure_exit=3,

    /**
     * Entering and leaving a class method. Name is set to the
     * method name. What is free to the user -- and should be used
     * log the invocation parameters.
     */
    type_method_enter=4,
    /**
     * Leaving a method -- all values (including file_name, base_file_name and line)
     * are identical to those of the corresponding type_method_enter.
     */
    type_method_exit=5,

    /**
     * Human readable trace message -- name should be static to the trace point, 
     * what should describe whatever dynamic content which is of interest.
     */
    type_trace=6,

    /**
     * Binary readable trace message -- name should be static to the
     * trace point, what should describe whatever dynamic content
     * which is of interest. Don't tell me that you do not want to log
     * pictures at some strange day.
     */
    type_trace_binary=7,

    /**
     * A failed assertion, i.e., a error condition which was not
     * expected to happen (at least in a @ref level_prod build).  Name
     * is set to the name of the corresponding exception and what to
     * the what argument of this exception.
     *
     * This is always treated as an error by the unittest of
     * diagnostics (see unittest.hpp) independently of the @ref
     * Level_t.
     */
    type_failed_assertion=8,

    /**
     * A failed check, i.e., a error condition which was 
     * expected to happen due to unproper use of a module or due
     * to external circumstances (e.g. network down). 
     *
     * This is not treated as an error by the unittest of diagnostics
     * (see unittest.hpp). However, if such a message at level @ref
     * level_test occurs, a test is treated as invalid, i.e., it was
     * not possible to execute the test to come to a conclusive
     * result.
    */
    type_failed_check=9,

    /**
     * An exception occured when none was expected -- Name is set to
     * the name of the exception and what is set to the what field of
     * the exception.
     *
     * Unittest treats this an error iff it occurs at @ref level_test.
     */
    type_unexpected_exception=10,

    /**
     * An exception occured when another one was expected -- Name is
     * set to the name of the exception and what is set to
     * occured_exception.what()+expected_exception.name().
     *
     * Unittest treats this an error iff it occurs at @ref level_test.
     */
    type_wrong_exception=11,

    /**
     * No exception occured when another one was expected -- Name is
     * set to the name of the expected exception type.
     *
     * Unittest treats this an error iff it occurs at @ref level_test.
     */
    type_missing_exception=12,

    /**
     * A testcase started. Name is set to its name. What is blank.
     */
    type_testcase_enter=13,
    /**
     * Leaving a testcase -- all values (including file_name, base_file_name and line)
     * are identical to those of the corresponding type_testcase_enter.
     */
    type_testcase_exit=14,

    /**
     * Whenever a logger is registered, it first receives a message of
     * this type at @ref level_prod. All fields are blank with the
     * exception of name, what and line.
     *
     * If it the logger is one of the initial ones (set by
     * @Logging_Config::set_initial_logger), then name says so, what
     * contains a time stamp of the start up, and line is equal to 1.
     *
     * If the logger is not an initial one, then the name of message
     * says so, what contains two time stamps (framework activation
     * and registration) and line is to 0.
     */
    type_log_open=15,
    
    /**
     * Whenever a logger is unregistered, it receives beforehand such
     * a message at @ref level_prod. 
     *
     * Only name and line are supplied, identically to @ref
     * type_log_open It is distinguished between manual unregistering
     * and implicit shutdown (in the latter case, the logger is
     * receiving this message before its @ref Logger::close method is
     * invoked).
     */
    type_log_close=16
} Type_t;


/**
 * @brief Returns meaningful string for a record type. If the
 * type is unkown, i.e., a value not defined in the enum is passed,
 * "UNKOWN" is returned.
 *
 * @throw never throws (not declared for efficiency)
 */
inline char const * type_to_string(Type_t const type) 
{
    char const * const type_map[]= 
	{ "block_enter",
	  "block_exit",
	  
	  "procedure_enter",
	  "procedure_exit",
				
	  "method_enter",
	  "method_exit",
				
	  "trace",
	  "trace_binary",
				
	  "failed_assertion",
	  "failed_check",
				
	  "unexpected_exception",
	  "wrong_exception",
	  "missing_exception",

	  "testcase_enter",
	  "testcase_exit",

	  "log_open",
	  "log_close",
 
          "UNKNOWN"};

    return (type>type_log_close ? type_map[type_log_close+1] : type_map[type]);
}


DIAGNOSTICS_NAMESPACE_END;

#endif
