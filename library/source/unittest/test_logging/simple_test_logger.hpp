#ifndef DIAGNOSTICS__UNITTEST__TEST_LOGGING__SIMPLE_TEST_LOGGER_HPP__INCLUDE_GUARD
#define DIAGNOSTICS__UNITTEST__TEST_LOGGING__SIMPLE_TEST_LOGGER_HPP__INCLUDE_GUARD

#include <diagnostics/frame/namespace.hpp>
#include <diagnostics/unittest/namespace.hpp>
#include <diagnostics/unittest/test_exception.hpp>

#include "library/source/unittest/test_logging/test_logger.hpp"

#include <iostream>

DIAGNOSTICS_NAMESPACE_BEGIN;
UNITTEST_NAMESPACE_BEGIN;

class Simple_Test_Logger :
    public Test_Logger
{
public:
    Simple_Test_Logger(::std::ostream & stream) 
	throw(Test_System_Exception);
    
    virtual ~Simple_Test_Logger()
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
    int m_failures;
    int m_invalidations;
    int m_indentation;
    ::std::ostream & m_stream;
};


UNITTEST_NAMESPACE_END;
DIAGNOSTICS_NAMESPACE_END;

#endif

