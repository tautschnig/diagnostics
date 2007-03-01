/*
 * Diagnostics - A Framework for Program Monitoring and Diagnostics
 * Copyright (C) 2002-2005 Christian Schallhart
 *
 * For permission to use, modify, copy, or distribute this software,
 * contact the author (christian@schallhart.net). 
 */

/**
 * @file diagnostics/unittest/test_system/read_only_test_data_adaptor.hpp
 *
 * @brief [LEVEL: alpha] @ref diagnostics::unittest::Read_Only_Test_Data_Adaptor class
 *
 * $Id: read_only_test_data_adaptor.hpp,v 1.2 2005/06/23 09:54:31 esdentem Exp $
 * 
 * @author Christian Schallhart
 */
#ifndef DIAGNOSTICS__UNITTEST__TEST_SYSTEM__READ_ONLY_TEST_DATA_ADAPTOR_HPP__INCLUDE_GUARD
#define DIAGNOSTICS__UNITTEST__TEST_SYSTEM__READ_ONLY_TEST_DATA_ADAPTOR_HPP__INCLUDE_GUARD

// used as base class
#include <diagnostics/unittest/test_system/test_data_adaptor.hpp>

DIAGNOSTICS_NAMESPACE_BEGIN;
UNITTEST_NAMESPACE_BEGIN;

/**
 * @class Read_Only_Test_Data_Adaptor diagnostics/unittest/test_system/read_only_test_data_adaptor.hpp
 *
 * @brief A @ref Test_Data_Adaptor implementation which is only
 * reading the @ref Test_Data_Source, i.e., if an entry does not
 * exist, it just throwing the Test_Exception. Suitable for batch runs
 * of the a regression suite.
 *
 * @test library/source/unittest/test_system/read_only_test_data_adaptor.t.cpp
 *
 * @nosubgrouping
 */
class Read_Only_Test_Data_Adaptor :
    public Test_Data_Adaptor
{
    ////////////////////////////////////////////////////////////////////////////////
    /**
     * @name Types
     * @{
     */
private:
    typedef Read_Only_Test_Data_Adaptor Self;
    // @}

    ////////////////////////////////////////////////////////////////////////////////
    /**
     * @name Disabled Creation
     * @{
     */
private:
    Read_Only_Test_Data_Adaptor(Self const & other);
    Self & operator=(Self const & other);

    // @}

    ////////////////////////////////////////////////////////////////////////////////
    /**
     * @name Creation
     * @{
     */
public:
    /**
     * @brief the only way of construction. backend()==NULL
     *
     * @throw never
     */
    Read_Only_Test_Data_Adaptor();

    /**
     * @brief noop
     *
     * @throw never
     */
    virtual ~Read_Only_Test_Data_Adaptor();
    // @}

    ////////////////////////////////////////////////////////////////////////////////
    /**
     * @name Implementation of the @ref Test_Data_Adaptor Interface (including the @ref Test_Data interface) 
     *
     * @{
     */
public:
    virtual void attach(Test_Data_Source * const backend);
    virtual Test_Data_Source* backend() const;
    
    /**
     * @brief returns backend().get(@a id)
     *
     * @pre backend()!=NULL
     * @pre backend().exists_entry(@a id)
     *
     * @throw Test_System_Exception if backend()==NULL
     * @throw Test_Exception if !backend().exists_entry(@a id)
     */    
    virtual ::std::string const & get(::std::string const & id) const;

    /**
     * @brief returns backend().get_entry(@a id) == @a data
     *
     * @pre backend()!=NULL
     * @pre backend().exists_entry(@a id)
     *
     * @throw Test_System_Exception if backend()==NULL
     * @throw Test_Exception if !backend().exists_entry(@a id)
     */
    virtual bool compare(::std::string const & id,::std::string const & data);
    // @}

    ////////////////////////////////////////////////////////////////////////////////
    /**
     * @name Encapsulated State
     * @{
     */
private:
    Test_Data_Source * m_backend;
    // @}
};

UNITTEST_NAMESPACE_END;
DIAGNOSTICS_NAMESPACE_END;


#endif
// vim:ts=4:sw=4
