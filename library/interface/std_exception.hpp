/**
 * @file
 * $Id: std_exception.hpp,v 1.4 2003/03/18 00:10:58 christian Exp $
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
     * @throw never
     */
    inline Std_Exception(::std::string const & what) :
	m_what(what)
    {
    }
public:
    /**
     * @throw never
     */
    virtual ~Std_Exception();

    /**
     * @throw never
     */    
    virtual ::std::string const & what() const;
protected:
    ::std::string m_what;
};


DIAGNOSTICS_NAMESPACE_END;

#endif
