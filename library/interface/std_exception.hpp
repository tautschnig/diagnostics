/**
 * @file
 * $Id: std_exception.hpp,v 1.3 2003/03/16 02:42:59 christian Exp $
 *
 * @author Christian Schallhart
 *
 * @brief Std_Exception
 */

#ifndef DIAGNOSTICS__STD_EXCEPTION_HPP__INCLUDE_GUARD
#define DIAGNOSTICS__STD_EXCEPTION_HPP__INCLUDE_GUARD

#include <diagnostics/frame/namespace.hpp>

#include <diagnostics/exception.hpp>

DIAGNOSTICS_NAMESPACE_BEGIN;

/**
 * @brief Middle class for exceptions -- just implementing the what
 * field and method
 */
class Std_Exception :
    public Exception
{
protected:
    /**
     * @throw never throws -- left away for efficiency.
     */
    inline Std_Exception(::std::string const & what) :
	m_what(what)
    {
    }
public:
    virtual ~Std_Exception()
	throw();

    /**
     * @throw never throws -- left away for efficiency.
     */    
    virtual ::std::string const & what() const throw();

protected:
    ::std::string m_what;
};


DIAGNOSTICS_NAMESPACE_END;

#endif
