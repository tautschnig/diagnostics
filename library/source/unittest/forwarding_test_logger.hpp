
#ifndef DIAGNOSTICS__UNITTEST__FORWARDING_TEST_LOGGER_HPP__INCLUDE_GUARD
#define DIAGNOSTICS__UNITTEST__FORWARDING_TEST_LOGGER_HPP__INCLUDE_GUARD

#include <diagnostics/frame/namespace.hpp>
#include <diagnostics/unittest/namespace.hpp>
#include <diagnostics/unittest/test_exception.hpp>

#include <diagnostics/frame/logger.hpp>

DIAGNOSTICS_NAMESPACE_BEGIN;
UNITTEST_NAMESPACE_BEGIN;

class Forwarding_Test_Logger :
    public Logger
{
public:
    Forwarding_Test_Logger(Logger * const result_logger) 
	throw(Test_System_Exception);
    
    ~Forwarding_Test_Logger();
    virtual void log(Record const & record) throw();

    inline int test_case_count() const throw() { return m_test_case_count; }
    inline int failed_test_case_count() const throw() { return m_failed_test_case_count; }

private:
    int m_test_case_count;
    int m_failed_test_case_count;
    int m_failure;
    Logger * const m_result_logger;
};


UNITTEST_NAMESPACE_END;
DIAGNOSTICS_NAMESPACE_END;

#endif

