/**
 * @file diagnostics/exception.hpp
 *
 * $Id: exception.hpp,v 1.10 2003/07/28 19:28:47 christian Exp $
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

DIAGNOSTICS_NAMESPACE_BEGIN;

/**
 * @class Exception diagnostics/exception.hpp
 *
 * @brief Abstract base class for all exceptions. 
 */
class Exception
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
    virtual ::std::string const & what() const =0;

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
