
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
    /**
     * @throw Test_System_Exception
     */
    Test_Case(::std::string const & name,
	      int const timeout,
	      bool const is_rerunable);
public:
    /**
     * @throw never
     */
    virtual ~Test_Case();


    /**
     * @throw anything
     */
    virtual void run(Test_Data & test_data) const=0;

    /**
     * @throw never
     */
    virtual bool is_testable_at(Level_t const level) const=0;

    /**
     * @throw never
     */
    ::std::string const & name() const         { return m_name; }
    /**
     * @throw never
     */
    int                   timeout() const      { return m_timeout; }
    
    /**
     * @throw never
     */
    bool                  is_rerunable() const { return m_is_rerunable; }
private:
    ::std::string const m_name;
    int const m_timeout;
    bool const m_is_rerunable;
};


UNITTEST_NAMESPACE_END;
DIAGNOSTICS_NAMESPACE_END;


#endif
