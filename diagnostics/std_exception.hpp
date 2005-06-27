/*
 * Diagnostics - A Framework for Program Monitoring and Diagnostics
 * Copyright (C) 2002-2005 Christian Schallhart
 *
 * For permission to use, modify, copy, or distribute this software,
 * contact the author (christian@schallhart.net). 
 */

/**
 * @file diagnostics/std_exception.hpp
 *
 * $Id: std_exception.hpp,v 1.11 2005/06/23 09:54:18 esdentem Exp $
 *
 * @author Christian Schallhart
 *
 * @brief [LEVEL: alpha] @ref diagnostics::Std_Exception middle-class
 */

#ifndef DIAGNOSTICS__STD_EXCEPTION_HPP__INCLUDE_GUARD
#define DIAGNOSTICS__STD_EXCEPTION_HPP__INCLUDE_GUARD

// used as base class
#include <diagnostics/exception.hpp>

DIAGNOSTICS_NAMESPACE_BEGIN;

/**
 * @class Std_Exception diagnostics/std_exception.hpp
 *
 * @brief Middle class for exceptions -- just implementing the what
 * field and method
 */
class Std_Exception :
    public Exception
{
    ////////////////////////////////////////////////////////////////////////////////
    /**
     * @name Creation
     * @{
     */
protected:
     /**
      * @brief To be used as base class..
      *
      * @throw never
      */
     inline Std_Exception() : m_what() {}

     /**
      * @brief To be used as base class..
      *
      * @throw never
      */
     inline Std_Exception(::std::string const & what) : m_what(what) {}
 public:
     /**
      * @brief noop 
      *
      * @throw never
      */
    virtual ~Std_Exception() DIAGNOSTICS_EXCEPTIONS_THROW_DECL;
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
    virtual char const * what() const DIAGNOSTICS_EXCEPTIONS_THROW_DECL;
    // @}

    ////////////////////////////////////////////////////////////////////////////////
    /**
     * @name Encapsulated State
     * @{
     */
protected:
    ::std::string m_what;
    // @}
};


DIAGNOSTICS_NAMESPACE_END;

#endif

// vim:ts=4:sw=4
