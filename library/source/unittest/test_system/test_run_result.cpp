
#include <diagnostics/unittest/test_system/test_run_result.hpp>

DIAGNOSTICS_NAMESPACE_BEGIN;
UNITTEST_NAMESPACE_BEGIN;



Test_Run_Result::Test_Run_Result(Level_t const level,
				 ::std::vector<Record> const & records
#if DIAGNOSTICS_SYSTEM_CALLS_ENABLED == 1
				 ,
				 Sec_t const sec,
				 Usec_t const usec
#endif
				 )
    : m_level(level),
      m_records(records)
#if DIAGNOSTICS_SYSTEM_CALLS_ENABLED == 1
    ,
      m_sec(sec),
      m_usec(usec)
#endif
{
}

Test_Run_Result::Test_Run_Result(Level_t const level) 
    : m_level(level),
      m_records()
#if DIAGNOSTICS_SYSTEM_CALLS_ENABLED == 1
    ,
      m_sec(0),
      m_usec(0)
#endif
{
}



Test_Run_Result::Test_Run_Result() 
    : m_level(level_test),
      m_records()
#if DIAGNOSTICS_SYSTEM_CALLS_ENABLED == 1
    ,
      m_sec(0),
      m_usec(0)
#endif
{
}

Test_Run_Result::Test_Run_Result(Self const & other)
    : m_level(other.m_level),
      m_records(other.m_records)
#if DIAGNOSTICS_SYSTEM_CALLS_ENABLED == 1
    ,
      m_sec(other.m_sec),
      m_usec(other.m_usec)
#endif
{
}

Test_Run_Result & Test_Run_Result::operator=(Self const & other)
{
    m_level=other.m_level;
    m_records=other.m_records;
#if DIAGNOSTICS_SYSTEM_CALLS_ENABLED == 1
    m_sec=other.m_sec;
    m_usec=other.m_usec;
#endif
    return *this;
}    


UNITTEST_NAMESPACE_END;
DIAGNOSTICS_NAMESPACE_END;
