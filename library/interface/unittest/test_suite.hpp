#ifndef DIAGNOSTICS__UNITTEST__TEST_SUITE_HPP__INCLUDE_GUARD
#define DIAGNOSTICS__UNITTEST__TEST_SUITE_HPP__INCLUDE_GUARD

#include <diagnostics/frame/namespace.hpp>
#include <diagnostics/unittest/namespace.hpp>
#include <diagnostics/unittest/test_case.hpp>
#include <diagnostics/unittest/test_exception.hpp>

#include <string>
#include <vector>

DIAGNOSTICS_NAMESPACE_BEGIN;
UNITTEST_NAMESPACE_BEGIN;

class Test_Suite
{
public:
    /**
     * @throw never
     */
    ~Test_Suite();

    /**
     * @throw Test_System_Exception
     */
    Test_Suite(::std::string const & name);
    
    /**
     * @throw Test_System_Exception
     */
    void add(Test_Case* const test_case);
    
    /**
     * @throw Test_System_Exception
     */
    void add(Test_Suite* const test_suite);
 
    typedef ::std::vector<Test_Case*> Test_Cases_t;
    typedef ::std::vector<Test_Suite*> Test_Suites_t;
    Test_Suites_t const & test_suites() const { return m_test_suites; }
    Test_Cases_t  const & test_cases()  const { return m_test_cases; }
    ::std::string const & name() const { return m_name; }
private:
    ::std::string const m_name;
    Test_Cases_t m_test_cases;
    Test_Suites_t m_test_suites;
};

UNITTEST_NAMESPACE_END;
DIAGNOSTICS_NAMESPACE_END;


#endif
