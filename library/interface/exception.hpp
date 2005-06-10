/*
 * Diagnostics - A Framework for Program Monitoring and Diagnostics
 * Copyright (C) 2002-2005 Christian Schallhart
 *
 * For permission to use, modify, copy, or distribute this software,
 * contact the author (christian@schallhart.net). 
 */

/**
 * @file diagnostics/exception.hpp
 *
 * $Id: exception.hpp,v 1.13 2005/06/10 13:39:58 schallha Exp $
 *
 * @author Christian Schallhart
 *
 * @brief [LEVEL: alpha] @ref diagnostics::Exception Interface
 */

#ifndef DIAGNOSTICS__EXCEPTION_HPP__INCLUDE_GUARD
#define DIAGNOSTICS__EXCEPTION_HPP__INCLUDE_GUARD

#include <diagnostics/frame/config.hpp>

// used in the interface by reference
#include <string>

// used as base class
#include <exception>

DIAGNOSTICS_NAMESPACE_BEGIN;

/**
 * @class Exception diagnostics/exception.hpp
 *
 * @brief Abstract base class for all exceptions. 
 */
class Exception
    : public ::std::exception
{
    ////////////////////////////////////////////////////////////////////////////////
    /**
     * @name Creation
     * @{
     */
public:
    /**
     * @brief noop
     *
     * @throw never
     */
    virtual ~Exception() DIAGNOSTICS_EXCEPTIONS_THROW_DECL;
    // @}

    
    ////////////////////////////////////////////////////////////////////////////////
    /**
     * @name Accessors
     * @{
     */
public:
    /**
     * @brief returns the case for the trouble.
     *
     * @throw never
     */
    virtual char const * what() const DIAGNOSTICS_EXCEPTIONS_THROW_DECL =0;

    /**
     * @brief returns the name of the exception
     *
     * @throw never
     */
    virtual char const * name() const =0;
    // @}
};


DIAGNOSTICS_NAMESPACE_END;

#endif
