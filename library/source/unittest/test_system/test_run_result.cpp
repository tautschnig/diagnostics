
#include <diagnostics/unittest/test_system/test_run_result.hpp>

DIAGNOSTICS_NAMESPACE_BEGIN;
UNITTEST_NAMESPACE_BEGIN;

Test_Run_Result::Test_Run_Result(::std::string const & name,
				 int const failures,
				 int const invalidations,
				 Level_t const level,
				 ::std::string const & detail
#if DIAGNOSTICS_SYSTEM_CALLS_ENABLED == 1
				 ,
				 Sec_t const sec,
				 Usec_t const usec
#endif
				 )
    : m_test_case_name(name),
      m_failures(failures),
      m_invalidations(invalidations),
      m_level(level),
      m_detail(detail)
#if DIAGNOSTICS_SYSTEM_CALLS_ENABLED == 1
    ,
      m_sec(sec),
      m_usec(usec)
#endif
{
}




Test_Run_Result::Test_Run_Result() 
    : m_test_case_name(),
      m_failures(0),
      m_invalidations(0),
      m_level(level_test),
      m_detail()
#if DIAGNOSTICS_SYSTEM_CALLS_ENABLED == 1
    ,
      m_sec(0),
      m_usec(0)
#endif
{
}

Test_Run_Result::Test_Run_Result(Self const & other)
    : m_test_case_name(other.m_test_case_name),
      m_failures(other.m_failures),
      m_invalidations(other.m_invalidations),
      m_level(other.m_level),
      m_detail(other.m_detail)
#if DIAGNOSTICS_SYSTEM_CALLS_ENABLED == 1
    ,
      m_sec(other.m_sec),
      m_usec(other.m_usec)
#endif
{
}

Test_Run_Result & Test_Run_Result::operator=(Self const & other)
{
    m_test_case_name=other.m_test_case_name;
    m_failures=other.m_failures;
    m_invalidations=other.m_invalidations;
    m_level=other.m_level;
    m_detail=other.m_detail;
#if DIAGNOSTICS_SYSTEM_CALLS_ENABLED == 1
    m_sec=other.m_sec;
    m_usec=other.m_usec;
#endif
    return *this;
}    


UNITTEST_NAMESPACE_END;
DIAGNOSTICS_NAMESPACE_END;
