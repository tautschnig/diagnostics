#ifndef DIAGNOSTICS__UNITTEST__TEST_EXCEPTION_HPP__INCLUDE_GUARD
#define DIAGNOSTICS__UNITTEST__TEST_EXCEPTION_HPP__INCLUDE_GUARD

#include <diagnostics/unittest/namespace.hpp>
#include <diagnostics/std_exception.hpp>


DIAGNOSTICS_NAMESPACE_BEGIN;
UNITTEST_NAMESPACE_BEGIN;

class Test_Exception :
    public Std_Exception
{
public:
    inline Test_Exception(::std::string const & what) :
	Std_Exception(what)
    {
    }
    virtual char const * name() const throw();
};

class Test_System_Exception :
    public Std_Exception
{
public:
    inline Test_System_Exception(::std::string const & what) :
	Std_Exception(what)
    {
    }
    virtual char const * name() const throw();
};


UNITTEST_NAMESPACE_END;
DIAGNOSTICS_NAMESPACE_END;

#endif

