/**
 * @file
 * $Id: std_exception.hpp,v 1.5 2003/04/22 19:57:17 christian Exp $
 *
 * @author Christian Schallhart
 *
 * @brief Std_Exception
 */

#ifndef DIAGNOSTICS__STD_EXCEPTION_HPP__INCLUDE_GUARD
#define DIAGNOSTICS__STD_EXCEPTION_HPP__INCLUDE_GUARD

// used as base class
#include <diagnostics/exception.hpp>

DIAGNOSTICS_NAMESPACE_BEGIN;

/**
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
