/*
 * Diagnostics - A Framework for Program Monitoring and Diagnostics
 * Copyright (C) 2002-2005 Christian Schallhart
 *
 * For permission to use, modify, copy, or distribute this software,
 * contact the author (christian@schallhart.net). 
 */

/**
 * @file diagnostics/frame/type.hpp
 *
 * @brief [LEVEL:alpha] definition of the message and record types:
 * @ref diagnostics::Type_t
 *
 * $Id: type.hpp,v 1.15 2005/06/23 09:54:20 esdentem Exp $
 *
 * @author Christian Schallhart
 *
 * @test library/interface/frame/type.t.cpp
 */

#ifndef DIAGNOSTICS__FRAME__TYPE_HPP__INCLUDE_GUARD
#define DIAGNOSTICS__FRAME__TYPE_HPP__INCLUDE_GUARD

#include <diagnostics/frame/namespace.hpp>

DIAGNOSTICS_NAMESPACE_BEGIN;

/**
 * @brief The message types determine the meaning of a log message. It
 * has no consequences on format of the fields of a @ref
 * ::diagnostics::Record -- but it does determine (together with other
 * parameters) whether is treated as an error-indication by the
 * unittest framework (see @ref
 * ::diagnostics::unittest::Test_Run_Result for details).
 */
typedef enum {
    /**
     * Entering a block. Name and What are free to the user. Name
     * should describe the block, what the value of the significant
     * variables.
     */
    TYPE_BLOCK_ENTER=0,
    /**
     * Leaving a block -- all values (including file_name, base_file_name and line)
     * are identical to those of the corresponding TYPE_BLOCK_ENTER.
     */
    TYPE_BLOCK_EXIT=1,

    /**
     * Entering a free procedure. Name is set to the
     * procedure name. What is free to the user -- and should be used
     * log the invocation parameters.
     */
    TYPE_PROCEDURE_ENTER=2,
    /**
     * Leaving a procedure -- all values (including file_name, base_file_name and line)
     * are identical to those of the corresponding TYPE_PROCEDURE_ENTER.
     */
    TYPE_PROCEDURE_EXIT=3,

    /**
     * Entering and leaving a class method. Name is set to the
     * method name. What is free to the user -- and should be used
     * log the invocation parameters.
     */
    TYPE_METHOD_ENTER=4,
    /**
     * Leaving a method -- all values (including file_name, base_file_name and line)
     * are identical to those of the corresponding TYPE_METHOD_ENTER.
     */
    TYPE_METHOD_EXIT=5,

    /**
     * Human readable trace message -- name should be static to the trace point, 
     * what should describe whatever dynamic content which is of interest.
     */
    TYPE_TRACE=6,

    /**
     * Binary readable trace message -- name should be static to the
     * trace point, what should describe whatever dynamic content
     * which is of interest. Don't tell me that you do not want to log
     * pictures at some strange day.
     */
    TYPE_TRACE_BINARY=7,

    /**
     * A failed assertion, i.e., a error condition which was not
     * expected to happen (at least in a @ref LEVEL_PROD build).  Name
     * is set to the name of the corresponding exception and what to
     * the what argument of this exception.
     *
     * This is always treated as an error by the unittest of
     * diagnostics (see unittest.hpp) independently of the @ref
     * Level_t.
     */
    TYPE_FAILED_ASSERTION=8,

    /**
     * A failed check, i.e., a error condition which was 
     * expected to happen due to unproper use of a module or due
     * to external circumstances (e.g. network down). 
     *
     * This is not treated as an error by the unittest of diagnostics
     * (see unittest.hpp). However, if such a message at level @ref
     * LEVEL_TEST occurs, a test is treated as invalid, i.e., it was
     * not possible to execute the test to come to a conclusive
     * result.
    */
    TYPE_FAILED_CHECK=9,

    /**
     * An exception occured when none was expected -- Name is set to
     * the name of the exception and what is set to the what field of
     * the exception.
     *
     * Unittest treats this an error iff it occurs at @ref LEVEL_TEST.
     */
    TYPE_UNEXPECTED_EXCEPTION=10,

    /**
     * An exception occured when another one was expected -- Name is
     * set to the name of the exception and what is set to
     * occured_exception.what()+expected_exception.name().
     *
     * Unittest treats this an error iff it occurs at @ref LEVEL_TEST.
     */
    TYPE_WRONG_EXCEPTION=11,

    /**
     * No exception occured when another one was expected -- Name is
     * set to the name of the expected exception type.
     *
     * Unittest treats this an error iff it occurs at @ref LEVEL_TEST.
     */
    TYPE_MISSING_EXCEPTION=12,

    /**
     * A testcase started. Name is set to its name. What is blank.
     */
    TYPE_TESTCASE_ENTER=13,
    /**
     * Leaving a testcase -- all values (including file_name, base_file_name and line)
     * are identical to those of the corresponding TYPE_TESTCASE_ENTER.
     */
    TYPE_TESTCASE_EXIT=14,

    /**
     * Whenever a logger is registered, it first receives a message of
     * this type at @ref LEVEL_PROD. All fields are blank with the
     * exception of name, what and line.
     *
     * If it the logger is one of the initial ones (set by
     * @ref set_initial_loggers), then name says so, what
     * contains a time stamp of the start up, and line is equal to 1.
     *
     * If the logger is not an initial one, then the name of message
     * says so, what contains two time stamps (framework activation
     * and registration) and line is to 0.
     */
    TYPE_LOG_OPEN=15,
    
    /**
     * Whenever a logger is unregistered, it receives beforehand such
     * a message at @ref LEVEL_PROD. 
     *
     * Only name and line are supplied, identically to @ref
     * TYPE_LOG_OPEN It is distinguished between manual unregistering
     * and implicit shutdown (in the latter case, the logger is
     * receiving this message before its @ref Logger::close method is
     * invoked).
     */
    TYPE_LOG_CLOSE=16
} Type_t;

/**
 * @brief The maximum integer value of @ref diagnostics::Type_t
 */
#define TYPE_MAX TYPE_LOG_CLOSE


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

    return (type>TYPE_MAX ? type_map[TYPE_MAX+1] : type_map[type]);
}


DIAGNOSTICS_NAMESPACE_END;

#endif

// vim:ts=4:sw=4
