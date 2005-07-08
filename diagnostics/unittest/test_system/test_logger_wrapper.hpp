/*
 * Diagnostics - A Framework for Program Monitoring and Diagnostics
 * Copyright (C) 2002-2005 Christian Schallhart
 *
 * For permission to use, modify, copy, or distribute this software,
 * contact the author (christian@schallhart.net). 
 */

/**
 * @file diagnostics/unittest/test_system/test_logger_wrapper.hpp
 *
 * @brief [LEVEL: alpha] @ref
 * diagnostics::unittest::Test_Logger_Wrapper Class
 *
 * $Id: test_logger_wrapper.hpp,v 1.4 2005/06/23 09:54:27 esdentem Exp $
 * 
 * @author Christian Schallhart
 */

#ifndef DIAGNOSTICS__UNITTEST__TEST_SYSTEM__TEST_LOGGER_WRAPPER_HPP__INCLUDE_GUARD
#define DIAGNOSTICS__UNITTEST__TEST_SYSTEM__TEST_LOGGER_WRAPPER_HPP__INCLUDE_GUARD

#include <diagnostics/unittest/namespace.hpp>

// used as base class
#include <diagnostics/frame/logger.hpp>

// used in the interface by value
#include <diagnostics/frame/level.hpp>


// used in the interface by reference 
#include <vector>

DIAGNOSTICS_NAMESPACE_BEGIN;
UNITTEST_NAMESPACE_BEGIN;

/**
 * @class Test_Logger_Wrapper
 *
 * @brief This class is used as a wrapper for any @a Logger which is
 * part of a test-environment. THIS CLASS IS NO LONGER NECESSARY -- TO
 * BE REMOVED FROM THE SYSTEM SOON.
 *
 * It ensures that the @ref
 * diagnostics::unittest::internal::Internal_Code_Guard knows that the
 * code executed within an invocation of log is internal to the
 * test-environment.
 *
 * @test library/interface/unittest/test_system/test_logger_wrapper.t.cpp
 */
class Test_Logger_Wrapper :
    public Logger
{
    ////////////////////////////////////////////////////////////////////////////////
    /**
     * @name Creation
     * @{
     */
public:
    /**
     * @brief noop
     *
     * @post POST.backend()==NULL
     */
    Test_Logger_Wrapper();

    /**
     * @brief do nothing
     *
     * @throw never
     */
    virtual ~Test_Logger_Wrapper();
    // @}

    ////////////////////////////////////////////////////////////////////////////////
    /**
     * @name Accessors
     * @{
     */
public:
    inline Logger * backend() const { return m_backend; }
    // @}

    ////////////////////////////////////////////////////////////////////////////////
    /**
     * @name Modifiers
     * @{
     */
public:
    void attach(Logger * const backend);
    // @}

    ////////////////////////////////////////////////////////////////////////////////
    /**
     * @name The Implementation of the @ref Logger interface
     * @{
     */
public:
    /**
     * @brief instantiates a @ref
     * diagnostics::unittest::internal::Internal_Code_Guard and
     * delegates the call to backend()
     *
     * @throw never
     */
    virtual void log(Record const & record);

    /**
     * @brief instantiates a @ref
     * diagnostics::unittest::internal::Internal_Code_Guard
     * and delegates the call to backend()
     *
     * @throw never
     */
    virtual void close();
    // @}


    ////////////////////////////////////////////////////////////////////////////////
    /**
     * @name Encapsulated State
     * @{
     */
private:
    Logger * m_backend;
    // @}
};


UNITTEST_NAMESPACE_END;
DIAGNOSTICS_NAMESPACE_END;

#endif

// vim:ts=4:sw=4
