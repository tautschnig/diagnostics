
#ifndef DIAGNOSTICS__UNITTEST__TEST_LOGGING__FORWARDING_TEST_LOGGER_HPP__INCLUDE_GUARD
#define DIAGNOSTICS__UNITTEST__TEST_LOGGING__FORWARDING_TEST_LOGGER_HPP__INCLUDE_GUARD

#include <diagnostics/frame/namespace.hpp>
#include <diagnostics/unittest/namespace.hpp>
#include <diagnostics/unittest/test_exception.hpp>

#include "library/source/unittest/test_logging/test_logger.hpp"

DIAGNOSTICS_NAMESPACE_BEGIN;
UNITTEST_NAMESPACE_BEGIN;

class Forwarding_Test_Logger :
    public Test_Logger
{
public:
    Forwarding_Test_Logger(Logger * const result_logger,
			   bool const take_ownership) 
	throw(Test_System_Exception);
    
    ~Forwarding_Test_Logger()
	throw();

    virtual void log(Record const & record) throw();
    virtual void close() throw();

    virtual int test_case_count() const throw();
    virtual int failed_test_case_count() const throw();
    virtual int invalid_test_case_count() const throw();

    virtual void reset() throw();

private:
    int m_test_case_count;
    int m_failed_test_case_count;
    int m_invalid_test_case_count;
    int m_failure;
    int m_invalidation;
    Logger * const m_result_logger;
    bool const m_take_ownership;
};


UNITTEST_NAMESPACE_END;
DIAGNOSTICS_NAMESPACE_END;

#endif

