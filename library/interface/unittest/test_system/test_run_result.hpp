#ifndef DIAGNOSTICS__UNITTEST__TEST_SYSTEM__TEST_RUN_RESULT_HPP__INCLUDE_GUARD
#define DIAGNOSTICS__UNITTEST__TEST_SYSTEM__TEST_RUN_RESULT_HPP__INCLUDE_GUARD

#include <diagnostics/frame/record.hpp>
#include <diagnostics/unittest/namespace.hpp>

#include <string>
#include <vector>
#include <iostream>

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
    Test_Run_Result(Level_t const level);

    /**
     * @throw never
     */
    Test_Run_Result(Level_t const level,
		    ::std::vector<Record> const & records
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


    Level_t level() const { return m_level; }
    void    level(Level_t const level)  { m_level=level; }

    bool is_valid() const;
    bool is_failure() const;

    typedef ::std::vector<Record> Records_t;
    
    Records_t const & records() const { return m_records; }
    Records_t       & records()       { return m_records; }

#if DIAGNOSTICS_SYSTEM_CALLS_ENABLED == 1
    Sec_t sec() const { return m_sec; }
    void  sec(Sec_t const sec) { m_sec=sec; }

    Usec_t usec() const { return m_usec; }
    void   usec(Usec_t const usec) { m_usec=usec; }
#endif
private:
    Level_t m_level;
    Records_t m_records;
#if DIAGNOSTICS_SYSTEM_CALLS_ENABLED == 1
    Sec_t m_sec;
    Usec_t m_usec;
#endif
};

UNITTEST_NAMESPACE_END;
DIAGNOSTICS_NAMESPACE_END;

::std::ostream & operator<<(::std::ostream & stream, ::diagnostics::unittest::Test_Run_Result const & r);

#endif
