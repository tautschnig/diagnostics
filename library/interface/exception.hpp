/**
 * @file
 * $Id: exception.hpp,v 1.6 2003/03/18 00:10:58 christian Exp $
 *
 * @author Christian Schallhart
 *
 * @brief Base Exception
 */

#ifndef DIAGNOSTICS__EXCEPTION_HPP__INCLUDE_GUARD
#define DIAGNOSTICS__EXCEPTION_HPP__INCLUDE_GUARD

#include <diagnostics/frame/namespace.hpp>

#include <string>

DIAGNOSTICS_NAMESPACE_BEGIN;

/**
 * @brief Abstract base class for all exceptions. 
 */
class Exception
{
public:
    /**
     * @throw never
     */
    virtual ~Exception();
    

    /**
     * @brief returns the case for the trouble.
     * @throw never
     */
    virtual ::std::string const & what() const =0;

    /**
     * @brief returns the name of the exception
     * @throw never
     */
    virtual char const * name() const =0;
};


DIAGNOSTICS_NAMESPACE_END;

#endif
