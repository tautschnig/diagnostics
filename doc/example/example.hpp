#ifndef DIAGNOSTICS__EXAMPLE__EXAMPLE_HPP
#define DIAGNOSTICS__EXAMPLE__EXAMPLE_HPP

#include "lib_annotations.hpp"
#include <diagnostics/util/to_string.hpp>
#include <diagnostics/frame/std_exception.hpp>

#include <string>

#define EXAMPLE_NAMESPACE example
#define EXAMPLE_NAMESPACE_BEGIN namespace EXAMPLE_NAMESPACE { void dummy_for_semicolon_do_not_use()
#define EXAMPLE_NAMESPACE_END } void dummy_for_semicolon_do_not_use()

EXAMPLE_NAMESPACE_BEGIN;
using ::diagnostics::internal::to_string;


class Invalid_Protocol :
    public ::diagnostics::Std_Exception
{
private:
    typedef ::diagnostics::Std_Exception Super;
    typedef Invalid_Protocol Self;
public:
    explicit Invalid_Protocol(::std::string const & what) : Super(what) {}
	Invalid_Protocol(Self const & other) : Super(other) {}
	virtual ~Invalid_Protocol() DIAGNOSTICS_EXCEPTIONS_THROW_DECL {}
private:
	Self & operator=(Self const & other);
public:
    virtual char const * name() const { return "Invalid_Protocol";}
};

class Invalid_Argument :
    public ::diagnostics::Std_Exception
{
private:
    typedef ::diagnostics::Std_Exception Super;
    typedef Invalid_Argument Self;
public:
    explicit Invalid_Argument(::std::string const & what) : Super(what) {}
	Invalid_Argument(Self const & other) : Super(other) {}
    virtual ~Invalid_Argument() DIAGNOSTICS_EXCEPTIONS_THROW_DECL {}
private:
	Self & operator=(Self const & other);
public:
    virtual char const * name() const { return "Invalid_Argument";}
};

EXAMPLE_NAMESPACE_END;

#endif
