/**
 * @file library/interface/macros/base.1.t.cpp
 * @brief [LEVEL: alpha] testing base.hpp
 *
 * $Id: base.1.t.cpp,v 1.1 2003/05/10 18:16:54 christian Exp $
 *
 * @author Christian Schallhart
 *
 * @todo add cases
 *
 */

#include <diagnostics/unittest.hpp>

#include <diagnostics/macros/base.hpp>

#include "library/source/unittest/test_system/current_test_logger.hpp"

#define TEST_COMPONENT_NAME base
#define TEST_COMPONENT_NAMESPACE diagnostics

DIAGNOSTICS_NAMESPACE_BEGIN;
TEST_NAMESPACE_BEGIN;
TEST_COMPONENT_TEST_NAMESPACE_BEGIN;
using namespace unittest;
using ::diagnostics::unittest::internal::Current_Test_Logger;

void basic_logging(Test_Data & test_data)
{
    TEST_NO_EXPLICIT_LOGGING_ENTER;
    DIAGNOSTICS_BASE_THROWING_BLOCK_ENTER;
    throw 5;
    DIAGNOSTICS_BASE_THROWING_BLOCK_EXIT(LEVEL_TEST,Test_Exception,false);
    TEST_NO_EXPLICIT_LOGGING_EXIT;
}


TEST_COMPONENT_TEST_NAMESPACE_END;
TEST_NAMESPACE_END;
DIAGNOSTICS_NAMESPACE_END;

TEST_SUITE_BEGIN;
TEST_NORMAL_CASE(&basic_logging,LEVEL_PROD);
TEST_SUITE_END;

TEST_SUITE_RUN;
