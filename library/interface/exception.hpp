
#ifndef DIAGNOSTICS__EXCEPTION_HPP__INCLUDE_GUARD
#define DIAGNOSTICS__EXCEPTION_HPP__INCLUDE_GUARD

#include <diagnostics/frame/namespace.hpp>

#include <string>

DIAGNOSTICS_NAMESPACE_BEGIN;

class Excpetion
{
protected:
    Excpetion();
public:
    virtual ~Excpetion();

    virtual ::std::string const & what() const =0;
    virtual ::std::string const & name() const =0;
};


DIAGNOSTICS_NAMESPACE_END;

#endif
