/*
 * Diagnostics - A Framework for Program Monitoring and Diagnostics
 * Copyright (C) 2002-2005 Christian Schallhart
 *
 * For permission to use, modify, copy, or distribute this software,
 * contact the author (christian@schallhart.net). 
 */

/**
 * @file diagnostics/unittest/stream_test_system.hpp
 * @brief [LEVEL: alpha] Stream_Test_System Class
 *
 * $Id: stream_test_system.hpp,v 1.1 2005/06/16 21:20:57 schallha Exp $
 * 
 * @author Christian Schallhart
 */
#ifndef DIAGNOSTICS__UNITTEST__TEST_SYSTEM__STREAM_TEST_SYSTEM_HPP__INCLUDE_GUARD
#define DIAGNOSTICS__UNITTEST__TEST_SYSTEM__STREAM_TEST_SYSTEM_HPP__INCLUDE_GUARD


// used in the interface by value
#include <diagnostics/frame/level.hpp>

// used as base class
#include <diagnostics/unittest/test_system/test_system.hpp>

// used in the interface by reference
#include <string>

DIAGNOSTICS_NAMESPACE_BEGIN;
UNITTEST_NAMESPACE_BEGIN;

// used in the interface by reference
class Stream_Test_System_Implementation;

/**
 * @class Stream_Test_System diagnostics/unittest/stream_test_system.hpp
 *
 * @brief Uses cin/cout for communication with the user. 
 *
 * If started without arguments, it enters a command-loop, accepting
 * threee commands:
 * @arg run <mask> selects all Test_Cases which match the
 * <mask> and the current build-level  and executes them.
 * @arg list <mask> <level> selects all Test_Cases which match the
 * <mask> and <level> and lists them.
 * @arg quit terminates the session.
 *
 * If started with arguments, they have to match the format run <mask>
 * or list <mask> <level> with the same meaning as in an interactive
 * session.
 *
 * By default, as Test_Data_Source the file test.dat and as log file
 * result.log is taken. 
 *
 * @test no test associated 
 *
 * @nosubgrouping
 */
class Stream_Test_System :
    public Test_System
{
    ////////////////////////////////////////////////////////////////////////////////
    /**
     * @name Creation
     * @{
     */
public:
    /**
     * @brief opens the files...
     *
     * @todo be detailed
     *
     * @throw Test_System_Exception
     */
    Stream_Test_System(Level_t const build_level,
					  int const argc,
					  char const * const * argv,
					  ::std::string const & default_test_data_file_name,
					  ::std::string const & default_result_log_file_name);
    
    /**
     * @brief releases the files.... and writes them back
     *
     * @todo be detailed
     *
     * @throw never
     */
    virtual ~Stream_Test_System();
    // @}

    ////////////////////////////////////////////////////////////////////////////////
    /**
     * @name Modifiers
     * @{
     */
public:    
    virtual void add(Test_Suite * const test_suite);
    virtual void add(Test_Case * const test_case);

    /**
     * @brief stdio communication 
     *
     * @todo be detailed
     *
     * @throw Test_System_Exception
     */
    virtual void run();
    // @}

    ////////////////////////////////////////////////////////////////////////////////
    /**
     * @name Encapsulated State
     * @{
     */
private:
    Stream_Test_System_Implementation * m_impl;
    // @}
};

UNITTEST_NAMESPACE_END;
DIAGNOSTICS_NAMESPACE_END;


#endif
