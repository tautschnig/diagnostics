
#ifndef DIAGNOSTICS__STD_EXCEPTION_HPP__INCLUDE_GUARD
#define DIAGNOSTICS__STD_EXCEPTION_HPP__INCLUDE_GUARD

#include <diagnostics/exception.hpp>

DIAGNOSTICS_NAMESPACE_BEGIN;

class Std_Exception :
    public Exception
{
protected:
    inline Std_Exception(::std::string const & what) :
	m_what(what)
    {
    }
public:
    virtual ~Std_Exception() 
	throw();
    virtual ::std::string const & what() const throw();

protected:
    ::std::string m_what;
};


DIAGNOSTICS_NAMESPACE_END;

#endif
