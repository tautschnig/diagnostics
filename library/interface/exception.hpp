/**
 * @file
 * $Id: exception.hpp,v 1.5 2003/03/16 02:42:59 christian Exp $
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
    virtual ~Exception()
	throw();

    /**
     * @brief returns the case for the trouble.
     */
    virtual ::std::string const & what() const throw() =0;

    /**
     * @brief returns the name of the exception
     */
    virtual char const * name() const throw() =0;
};


DIAGNOSTICS_NAMESPACE_END;

#endif
