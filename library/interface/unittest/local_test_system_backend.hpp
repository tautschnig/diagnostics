/**
 * @file diagnostics/unittest/local_test_system_backend.hpp
 *
 * @brief [LEVEL: pre-alpha] Macro to start a @ref Local_Test_System. 
 *
 * $Id: local_test_system_backend.hpp,v 1.2 2003/05/20 20:40:13 christian Exp $
 * 
 * @author Christian Schallhart
 */
#ifndef DIAGNOSTICS__UNITTEST__LOCAL_TEST_SYSTEM_BACKEND_HPP__INCLUDE_GUARD
#define DIAGNOSTICS__UNITTEST__LOCAL_TEST_SYSTEM_BACKEND_HPP__INCLUDE_GUARD

#include <diagnostics/frame/set_initial_loggers.hpp>
#include <diagnostics/unittest/build_test_suite.hpp>

// helpers for @ref TEST_SUITE_RUN
DIAGNOSTICS_NAMESPACE_BEGIN;
UNITTEST_NAMESPACE_BEGIN;
INTERNAL_NAMESPACE_BEGIN;
void local_test_system_backend_set_initial_loggers(::std::vector<Logger *> & loggers);
int local_test_system_backend_main(int argc,char ** argv,int const debug_level,Test_Suite *const suite);
INTERNAL_NAMESPACE_END;
UNITTEST_NAMESPACE_END;
DIAGNOSTICS_NAMESPACE_END;


/**
 * @brief starts the test environment
 *
 * Provides @ref set_initial_loggers and contains a main function
 * which submits the result of build_test_suite() into a @ref
 * Local_Test_System. Then controll is passed to @ref
 * Local_Test_System::run.
 */
#define LOCAL_TEST_SYSTEM_BACKEND \
DIAGNOSTICS_NAMESPACE_BEGIN; \
void set_initial_loggers(::std::vector<Logger *> & loggers) \
{ \
   ::diagnostics::unittest::internal::local_test_system_backend_set_initial_loggers(loggers); \
} \
DIAGNOSTICS_NAMESPACE_END;\
\
int main(int argc,char ** argv) \
{ \
    return ::diagnostics::unittest::internal::local_test_system_backend_main(argc,argv,DEBUG__LEVEL__,build_test_suite()); \
} \

#endif
