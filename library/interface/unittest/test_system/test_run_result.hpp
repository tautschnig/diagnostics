#ifndef DIAGNOSTICS__UNITTEST__TEST_SYSTEM__TEST_RUN_RESULT_HPP__INCLUDE_GUARD
#define DIAGNOSTICS__UNITTEST__TEST_SYSTEM__TEST_RUN_RESULT_HPP__INCLUDE_GUARD

#include <diagnostics/frame/config.hpp>
#include <diagnostics/frame/level.hpp>
#include <diagnostics/frame/namespace.hpp>
#include <diagnostics/unittest/namespace.hpp>

#include <string>

DIAGNOSTICS_NAMESPACE_BEGIN;
UNITTEST_NAMESPACE_BEGIN;

class Test_Run_Result
{
    typedef Test_Run_Result Self;
public:
    /**
     * @throw never
     */
    Test_Run_Result();
    /**
     * @throw never
     */
    Test_Run_Result(::std::string const & name,
		    int const failures,
		    int const invalidations,
		    Level_t const level,
		    ::std::string const & detail
#if DIAGNOSTICS_SYSTEM_CALLS_ENABLED == 1
		    ,
		    Sec_t const sec,
		    Usec_t const usec
#endif
		    );
    
    /**
     * @throw never
     */
    Test_Run_Result(Self const & other);
    /**
     * @throw never
     */
    Self & operator=(Self const & other);


    ::std::string const & test_case_name() const { return m_test_case_name; }
    int failures() const { return m_failures; }
    int invalidations() const { return m_invalidations; }
    Level_t level() const { return m_level; }
    ::string const & detail() const { return m_detail; }
#if DIAGNOSTICS_SYSTEM_CALLS_ENABLED == 1
    Sec_t sec() const { return m_sec; }
    Usec_t usec() const { return m_usec; }
#endif
private:
    ::std::string m_test_case_name;
    int m_failures;
    int m_invalidations;
    Level_t m_level;
    ::std::string m_detail;
#if DIAGNOSTICS_SYSTEM_CALLS_ENABLED == 1
    Sec_t m_sec;
    Usec_t m_usec;
#endif
};

UNITTEST_NAMESPACE_END;
DIAGNOSTICS_NAMESPACE_END;

#endif
