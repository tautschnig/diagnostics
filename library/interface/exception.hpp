/**
 * @file diagnostics/exception.hpp
 *
 * $Id: exception.hpp,v 1.11 2003/08/03 18:25:42 christian Exp $
 *
 * @author Christian Schallhart
 *
 * @brief [LEVEL: alpha] @ref diagnostics::Exception Interface
 */

#ifndef DIAGNOSTICS__EXCEPTION_HPP__INCLUDE_GUARD
#define DIAGNOSTICS__EXCEPTION_HPP__INCLUDE_GUARD

#include <diagnostics/frame/namespace.hpp>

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
    virtual ~Exception();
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
    virtual char const * what() const =0;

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
