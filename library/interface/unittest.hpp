#ifndef DIAGNOSTICS__UNITTEST_HPP__INCLUDE_GUARD
#define DIAGNOSTICS__UNITTEST_HPP__INCLUDE_GUARD

#include <diagnostics/macros/test_front_end.hpp>
#include <diagnostics/unittest/test_case.hpp>
#include <diagnostics/unittest/local_test_system.hpp>
#include <diagnostics/unittest/test_suite.hpp>

#ifndef TESTING_NAMESPACE
#  define TESTING_NAMESPACE testing
#  define TESTING_NAMESPACE_BEGIN namespace TESTING_NAMESPACE {
#  define TESTING_NAMESPACE_END }
#endif

#endif
