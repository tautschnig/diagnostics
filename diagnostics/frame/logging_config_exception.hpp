/*
 * Diagnostics - A Framework for Program Monitoring and Diagnostics
 * Copyright (C) 2002-2005 Christian Schallhart
 *
 * For permission to use, modify, copy, or distribute this software,
 * contact the author (christian@schallhart.net). 
 */

/**
 * @file diagnostics/frame/logging_config_exception.hpp
 *
 * @brief [LEVEL: alpha] The @ref diagnostics::Logging_Config_Exception class
 *
 * $Id: logging_config_exception.hpp,v 1.6 2005/06/23 09:54:20 esdentem Exp $
 *
 * @author Christian Schallhart
 */

#ifndef DIAGNOSTICS__FRAME__LOGGING_CONFIG_EXCEPTION_HPP__INCLUDE_GUARD
#define DIAGNOSTICS__FRAME__LOGGING_CONFIG_EXCEPTION_HPP__INCLUDE_GUARD

// used as base class
#include <diagnostics/std_exception.hpp>

DIAGNOSTICS_NAMESPACE_BEGIN;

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

    /**
     * @throw never
     */
    virtual ~Logging_Config_Exception() DIAGNOSTICS_EXCEPTIONS_THROW_DECL;
    // @}

    ////////////////////////////////////////////////////////////////////////////////
    /**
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

DIAGNOSTICS_NAMESPACE_END;

#endif

// vim:ts=4:sw=4
