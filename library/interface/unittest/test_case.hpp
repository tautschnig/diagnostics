
#ifndef DIAGNOSTICS__UNITTEST__TEST_CASE_HPP__INCLUDE_GUARD
#define DIAGNOSTICS__UNITTEST__TEST_CASE_HPP__INCLUDE_GUARD

#include <diagnostics/frame/namespace.hpp>
#include <diagnostics/frame/level.hpp>

#include <diagnostics/unittest/namespace.hpp>
#include <diagnostics/unittest/test_data.hpp>
#include <diagnostics/unittest/test_exception.hpp>

#include <string>

DIAGNOSTICS_NAMESPACE_BEGIN;
UNITTEST_NAMESPACE_BEGIN;

class Test_Case
{
protected:
    Test_Case(::std::string const & name,
	      int const timeout,
	      Level_t const test_level,
	      bool const is_rerunable) 
	throw(Test_System_Exception);
public:
    virtual ~Test_Case();

    virtual void run(Test_Data & test_data) const=0;


    ::std::string const & name() const throw()          { return m_name; }
    int                   timeout() const throw()       { return m_timeout; }
    Level_t               test_level() const throw()    { return m_test_level; }
    bool                  is_rerunable()  const throw() { return m_is_rerunable; }
private:
    ::std::string const m_name;
    int const m_timeout;
    Level_t const m_test_level;
    bool const m_is_rerunable;
};


UNITTEST_NAMESPACE_END;
DIAGNOSTICS_NAMESPACE_END;


#endif
