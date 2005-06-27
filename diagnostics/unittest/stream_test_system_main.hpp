/*
 * Diagnostics - A Framework for Program Monitoring and Diagnostics
 * Copyright (C) 2002-2005 Christian Schallhart
 *
 * For permission to use, modify, copy, or distribute this software,
 * contact the author (christian@schallhart.net). 
 */

/**
 * @file diagnostics/unittest/stream_test_system_main.hpp
 *
 * @brief [LEVEL: pre-alpha] Macro to start a @ref
 * diagnostics::unittest::Stream_Test_System and to initialize the @ref
 * diagnostics::Logging_Config with a @ref
 * diagnostics::Intending_File_Logger. Provides insulation from all
 * involved interfaces.
 *
 * Clients have also the option to write their own insulation
 * wrapers. If they do so, they can use another configuration for
 * their testing while providing complilte-time independence.
 *
 * $Id: stream_test_system_main.hpp,v 1.4 2005/06/23 09:54:24 esdentem Exp $
 * 
 * @author Christian Schallhart
 */
#ifndef DIAGNOSTICS__UNITTEST__STREAM_TEST_SYSTEM_MAIN_HPP__INCLUDE_GUARD
#define DIAGNOSTICS__UNITTEST__STREAM_TEST_SYSTEM_MAIN_HPP__INCLUDE_GUARD

#include <diagnostics/unittest/namespace.hpp>

#include <diagnostics/frame/set_initial_loggers.hpp>
#include <diagnostics/frame/logging_facility.hpp>

#include <diagnostics/unittest/build_test_suite.hpp>

DIAGNOSTICS_NAMESPACE_BEGIN;
UNITTEST_NAMESPACE_BEGIN;

/**
 * @class Stream_Test_System_Main
 *
 * @brief This class provides two methods, one for setting an initial
 * logger (a @ref File_Logger on "test/diagnostics.log") and a main
 * function which starts a @ref Stream_Test_System based on the
 * command-line arguments, build-level of the client executable and
 * given test-suite. The main reason for this wrapper is insulation --
 * any change in the interfaces of the file-logger or of the @ref
 * Stream_Test_System should force us to recompile a client. 
 */
struct Stream_Test_System_Main
{
    static void set_initial_loggers(::std::vector<Logger *> & loggers);
    static int main(int const argc,char const * const * const argv,int const build_level,
					Test_Suite* (*build_test_suite_ptr)());
};

UNITTEST_NAMESPACE_END;
DIAGNOSTICS_NAMESPACE_END;


/**
 * @brief starts a test environment using the methods of @ref
 * diagnostics::unittest::Stream_Test_System_Main
 *
 */
#define STREAM_TEST_SYSTEM_MAIN \
DIAGNOSTICS_NAMESPACE_BEGIN; \
void set_initial_loggers(::std::vector<Logger *> & loggers) \
{ \
   ::diagnostics::unittest::Stream_Test_System_Main::set_initial_loggers(loggers); \
} \
DIAGNOSTICS_NAMESPACE_END;\
\
int main(int argc,char ** argv) \
{ \
    int result; \
    DIAGNOSTICS_BASE_LOG(::diagnostics::LEVEL_PROD,::diagnostics::TYPE_PROCEDURE_ENTER,0,\
			 ::std::string("procedure=\"") + DIAGNOSTICS_FUNC_NAME + "\" argv[0]=\"" + argv[0]+"\""); \
    result= ::diagnostics::unittest::Stream_Test_System_Main::main(argc,argv,DEBUG__LEVEL__, \
                                                                   & ::diagnostics::unittest::build_test_suite); \
    DIAGNOSTICS_BASE_LOG(::diagnostics::LEVEL_PROD,::diagnostics::TYPE_PROCEDURE_EXIT,0,\
                         ::std::string("procedure=\"") + DIAGNOSTICS_FUNC_NAME + "\" argv[0]=\"" + argv[0]+"\""); \
    return result; \
} \

#endif
// vim:ts=4:sw=4
