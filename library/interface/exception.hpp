
#ifndef DIAGNOSTICS__EXCEPTION_HPP__INCLUDE_GUARD
#define DIAGNOSTICS__EXCEPTION_HPP__INCLUDE_GUARD

#include <diagnostics/frame/namespace.hpp>

#include <string>

DIAGNOSTICS_NAMESPACE_BEGIN;

class Exception
{
public:
    virtual ~Exception()
	throw();

    virtual ::std::string const & what() const throw() =0;
    virtual char const * name() const throw() =0;
};


DIAGNOSTICS_NAMESPACE_END;

#endif
