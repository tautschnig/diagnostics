/**
 * @file diagnostics/frame/logging_config.hpp
 *
 * @brief [LEVEL: alpha] The @ref Logging_Config facade
 *
 * $Id: logging_config.hpp,v 1.7 2003/04/23 23:19:20 christian Exp $
 *
 * @author Christian Schallhart
 */

#ifndef DIAGNOSTICS__FRAME__LOGGING_CONFIG_HPP__INCLUDE_GUARD
#define DIAGNOSTICS__FRAME__LOGGING_CONFIG_HPP__INCLUDE_GUARD

// used as base class
#include <diagnostics/std_exception.hpp>

#include <vector>

DIAGNOSTICS_NAMESPACE_BEGIN;

// used in the interface by reference
// <diagnostics/frame/logger.hpp>
class Logger;

/**
 * @brief The Logging_Config_Exception is thrown by @ref
 * Logging_Config if error conditions occur.
 */
class Logging_Config_Exception :
    public Std_Exception
{
    ////////////////////////////////////////////////////////////////////////////////
    /**
     * @name Types
     * @{
     */
private:
    typedef Std_Exception Super;
    // @}

    ////////////////////////////////////////////////////////////////////////////////
    /**
     * @name Creation
     * @{
     */
public:
    /**
     * @throw never
     */
    inline Logging_Config_Exception(::std::string const & what) 
	: Super(what)
    {
    }
    // @}

    ////////////////////////////////////////////////////////////////////////////////
    /*
     * @name Accessors
     * @{
     */
public:
    /**
     * @throw never
     */
    virtual char const * name() const;
    // @}
};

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
 * DIAGNOSTICS_CHECK_FOR_NESTING is set to 1. Nesting could only
 * occur, if a @ref Logger would attempt to call methods of
 * Logging_Config.
 *
 * @attention The user of this library has to supply a @ref
 * set_initial_logger method. This method is called during the
 * initialization of the logging framework, which is either triggered
 * by a call to any other method of this facade or by a call to @ref
 * Logging_Facility::log. The rationale for this construction is that
 * static initialization might require logging, and thus the framework
 * must be fed with the correpsonding Loggers. 
 *
 * @attention The first call to one of the methods of Logging_Config
 * or to @ref Logging_Facility::log might cause a call to abort, if
 * the initialization of logging framework fails.
 *
 * @note The user of this library should call @ref init() at the
 * beginning of the main function to ensure that all necessary
 * resources can be allocated (or use @ref register_logger).
 *
 * @test executables/unittest/frame/logging_config.t.cpp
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

    ////////////////////////////////////////////////////////////////////////////////
    /**
     * @name Static Hooks
     * @{
     */
public:
    /**
     * @brief Places in @a loggers the initial set of loggers
     * This methods is to be supplied by the user of this library.
     *
     * If a problem occurs, this method can use the @ref
     * DIAGNOSTICS_PANIC_LOG macro -- but is not allowed to throw. 
     *
     * @throw never
     */
    static void set_initial_logger(::std::vector<Logger *> & loggers);
    // @}
};

DIAGNOSTICS_NAMESPACE_END;

#endif
