/**
 * @file diagnostics/std_exception.hpp
 *
 * $Id: std_exception.hpp,v 1.7 2003/07/28 19:28:47 christian Exp $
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
    virtual ~Std_Exception();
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
    virtual ::std::string const & what() const;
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
