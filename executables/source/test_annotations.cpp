#define DIAGNOSTICS_EXCEPTION_TYPE excep
#define DIAGNOSTICS_FAILED_ASSERT_ACTION(LEVEL,NAME,COND) ((void)0)
#define DIAGNOSTICS_FAILED_ASSERT_ACTION1(LEVEL,NAME,COND,WHAT) ((void)0)

#include <diagnostics/annotations.hpp>
#include <diagnostics/configuration.hpp>

#include <diagnostics/unittest.hpp>

#include <iostream>

DIAGNOSTICS_NAMESPACE_BEGIN;
void Logging_Config::set_initial_logger(::std::vector<Logger *> & loggers)
    throw()
{
}
DIAGNOSTICS_NAMESPACE_END;

int main()
{
    return 0;
}
