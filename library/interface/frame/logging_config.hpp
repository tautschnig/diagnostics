/*
 * Diagnostics - A Framework for Program Monitoring and Diagnostics
 * Copyright (C) 2002-2005 Christian Schallhart
 *
 * For permission to use, modify, copy, or distribute this software,
 * contact the author (christian@schallhart.net). 
 */

/**
 * @file diagnostics/frame/logging_config.hpp
 *
 * @brief [LEVEL: alpha] The @ref diagnostics::Logging_Config facade
 *
 * $Id: logging_config.hpp,v 1.13 2005/06/17 20:33:05 schallha Exp $
 *
 * @author Christian Schallhart
 */

#ifndef DIAGNOSTICS__FRAME__LOGGING_CONFIG_HPP__INCLUDE_GUARD
#define DIAGNOSTICS__FRAME__LOGGING_CONFIG_HPP__INCLUDE_GUARD

#include <diagnostics/frame/namespace.hpp>

DIAGNOSTICS_NAMESPACE_BEGIN;

// used in the interface by reference
// <diagnostics/frame/logger.hpp>
class Logger;

/**
 * @brief The Logging_Config facade is used to configure the logging
 * framework. 
 *
 * It offers the client the possibility to register/unregister loggers
 * dynamically. It also provides the hook which is responsible for
 * building up the initial set of loggers.
 *
 * All calls to the Logging_Config and to @ref Logging_Facility::log
 * are mutexed. Nesting is not allowed, but is checked if @ref
 * DIAGNOSTICS_SWITCH_CHECK_FOR_NESTING is set to 1. Nesting could only
 * occur, if a @ref Logger would attempt to call methods of
 * Logging_Config.
 *
 * @attention The first call to one of the methods of Logging_Config
 * or to @ref Logging_Facility::log might cause a call to abort, if
 * the initialization of logging framework fails.
 *
 * @note The user of this library should call @ref init() at the
 * beginning of the main function to ensure that all necessary
 * resources can be allocated (or use @ref register_logger).
 *
 * @test library/interface/frame/logging_config.t.cpp
 *
 * @nosubgrouping
 */
class Logging_Config
{
    ////////////////////////////////////////////////////////////////////////////////
    /**
     * @name Static Modifiers
     * @{
     */
public:
    /**
     * @brief Registers a new logger in the logging framework.
     *
     * The @a logger receives a @ref TYPE_LOG_OPEN message
     * immediately. If an exception occurs, @a logger is not
     * registered. However, the message might be sent already.
	 *
	 * @todo missing pre/post clauses. What happens if already registered?
     *
     * @throw Logging_Config_Exception 
     * @arg if @a logger is already registered, 
     * @arg if @a logger equals NULL, 
     * @arg if the call is nested, 
     * @arg or if an internal problem occurs.
     *
     */
    static void register_logger(Logger * const logger);

    /**
     * @brief Unregisters a new logger in the logging framework.
     *
     * The @a logger receives a @ref TYPE_LOG_CLOSE message
     * beforehand. 
     *
     * @attention If an exception occurs, the logger might be
     * unregistered or not. More specifically, if the exception
     * originates from final log message, then the @a logger is
     * already unregistered.
     *
	 * @todo missing pre/post clauses. What happens if not already registered?
	 *
     * @throw Logging_Config_Exception 
     * @arg if @a logger is not registered, 
     * @arg if @a logger equals NULL, 
     * @arg if the call is nested, 
     * @arg or if an internal problem occurs.
     *
     */
    static void unregister_logger(Logger * const logger);

    /**
     * @brief Enforces the initialization of the logging
     * framework. This call is a noop, once the logging framework is
     * initialized.
     *
     * @throw Logging_Config_Exception @arg if an internal problem
     * occurs, @arg or if the call is nested.
     */
    static void init();
    // @}
};

DIAGNOSTICS_NAMESPACE_END;

#endif
