
#ifndef DIAGNOSTICS__UNITTEST__TEST_LOGGING__TEST_LOGGER_HPP__INCLUDE_GUARD
#define DIAGNOSTICS__UNITTEST__TEST_LOGGING__TEST_LOGGER_HPP__INCLUDE_GUARD

#include <diagnostics/frame/namespace.hpp>
#include <diagnostics/unittest/namespace.hpp>
#include <diagnostics/unittest/test_exception.hpp>

#include <diagnostics/frame/logger.hpp>

DIAGNOSTICS_NAMESPACE_BEGIN;
UNITTEST_NAMESPACE_BEGIN;

class Test_Logger :
    public Logger
{
public:
    virtual ~Test_Logger()
	throw();

    virtual int test_case_count() const throw()=0;
    virtual int failed_test_case_count() const throw()=0;
    virtual int invalid_test_case_count() const throw()=0;
    
    virtual void reset() throw()=0;
};


UNITTEST_NAMESPACE_END;
DIAGNOSTICS_NAMESPACE_END;

#endif

