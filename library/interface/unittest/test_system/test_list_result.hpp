#ifndef DIAGNOSTICS__UNITTEST__TEST_SYSTEM__TEST_LIST_RESULT_HPP__INCLUDE_GUARD
#define DIAGNOSTICS__UNITTEST__TEST_SYSTEM__TEST_LIST_RESULT_HPP__INCLUDE_GUARD

#include <diagnostics/frame/config.hpp>
#include <diagnostics/frame/level.hpp>
#include <diagnostics/frame/namespace.hpp>
#include <diagnostics/unittest/namespace.hpp>

#include <string>
#include <iostream>

DIAGNOSTICS_NAMESPACE_BEGIN;
UNITTEST_NAMESPACE_BEGIN;

class Test_List_Result
{
    typedef Test_List_Result Self;
public:
    /**
     * @throw never
     */
    Test_List_Result();
    Test_List_Result(::std::string const & name,
		     int const timeout,
		     bool const is_rerunable,
		     bool const is_testable_at_prod,
		     bool const is_testable_at_debug,
		     bool const is_testable_at_audit
		     );
    
    /**
     * @throw never
     */
    Test_List_Result(Self const & other);
    /**
     * @throw never
     */
    Self & operator=(Self const & other);

    ::std::string const & test_case_name() const { return m_test_case_name; }
    int timeout() const { return m_timeout; }
    bool is_rerunable() const { return m_is_rerunable; }
    bool is_testable_at(Level_t const level) const { return (1<<level && m_levels); }
private:
    ::std::string m_test_case_name;
    int m_timeout;
    bool m_is_rerunable;
    int m_levels;
};

UNITTEST_NAMESPACE_END;
DIAGNOSTICS_NAMESPACE_END;

::std::ostream & operator<<(::std::ostream & stream, ::diagnostics::unittest::Test_List_Result const & r);


#endif
