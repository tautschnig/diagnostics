/*
 * Diagnostics - A Framework for Program Monitoring and Diagnostics
 * Copyright (C) 2002-2005 Christian Schallhart
 *
 * For permission to use, modify, copy, or distribute this software,
 * contact the author (christian@schallhart.net). 
 */

/**
 * @file diagnostics/unittest/test_system/stdio_interactive_test_data_adaptor.hpp
 *
 * @brief [LEVEL: alpha] @ref
 * diagnostics::unittest::Stdio_Interactive_Test_Data_Adaptor class
 *
 * $Id: stdio_interactive_test_data_adaptor.hpp,v 1.2 2005/06/23 09:54:31 esdentem Exp $
 * 
 * @author Christian Schallhart
 */
#ifndef DIAGNOSTICS__UNITTEST__TEST_SYSTEM__STDIO_INTERACTIVE_TEST_DATA_ADAPTOR_HPP__INCLUDE_GUARD
#define DIAGNOSTICS__UNITTEST__TEST_SYSTEM__STDIO_INTERACTIVE_TEST_DATA_ADAPTOR_HPP__INCLUDE_GUARD

// used as base class
#include <diagnostics/unittest/test_system/test_data_adaptor.hpp>

DIAGNOSTICS_NAMESPACE_BEGIN;
UNITTEST_NAMESPACE_BEGIN;

/**
 * @class Stdio_Interactive_Test_Data_Adaptor diagnostics/unittest/test_system/stdio_interactive_test_data_adaptor.hpp
 *
 * @brief A @ref Test_Data_Adaptor implementation which asks on
 * missing entries and on mismatches whether he wants to update the
 * backend(). Suitable for initial runs of the a regression suite to
 * build the corresponding @ref Test_Data_Source.
 *
 * @test library/source/unittest/test_system/stdio_interactive_test_data_adaptor.t.cpp
 *
 * @nosubgrouping
 */
class Stdio_Interactive_Test_Data_Adaptor :
    public Test_Data_Adaptor
{
    ////////////////////////////////////////////////////////////////////////////////
    /**
     * @name Types
     * @{
     */
private:
    typedef Stdio_Interactive_Test_Data_Adaptor Self;
    // @}

    ////////////////////////////////////////////////////////////////////////////////
    /**
     * @name Disabled Creation
     * @{
     */
private:
    Stdio_Interactive_Test_Data_Adaptor(Self const & other);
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
    Stdio_Interactive_Test_Data_Adaptor();

    /**
     * @brief noop
     *
     * @throw never
     */
    virtual ~Stdio_Interactive_Test_Data_Adaptor();
    // @}

    ////////////////////////////////////////////////////////////////////////////////
    /**
     * @name Implementation of the @ref Test_Data_Adaptor Interface (including the @ref Test_Data interface) 
     *
     * @{
     */
public:
    virtual void attach(Test_Data_Source * const test_data_source);
    virtual Test_Data_Source* backend() const;

    /**
     * @brief checkes backend().exists_entry(@a id) -- if true it
     * returns the get_entry(@a id), if no it consults the user via
     * cin/cout
     * 
     * if backend().exists_entry(@a id)==false, the user is asked
     * whether he wants to add a new entry -- if yes, he is asked to
     * enter the string. The details of this interaction might change
     * (be enhanced) -- however, the interface to the system remains
     * the same: If the user adds an entry, the underlying @ref
     * Test_Data_Source is updated.
     *
     * @pre backend()!=NULL
     *
     * @throw Test_System_Exception if backend()==NULL
     * @throw Test_Exception if neither backend() nor the user are
     * able/willing to supply a data-string for @a id
     */
    virtual ::std::string const & get(::std::string const & id) const;
    
    /**
     * @brief checks backend().get_entry(@a id)== @a data -- if true, true is returned.
     * If false or the entry does not exist, the user is consulted via cin/cout
     *
     * If backend().exists_entry(@a id) and backend().get_entry(@a
     * id)==@a data, then true is returned.
     *
     * If the entry @a id does not exist, the user is prompted to
     * accept @a data its content. If the user accepts, backend() is
     * updated and true is returned. If the user does not accept, @ref
     * Test_Exception is thrown.
     *
     * If there is a mismatch (backend().exists_entry(@a id)==true),
     * the user is asked whether he wants to update the entry. If the
     * user accepts, backend() is updated and true is returned.
     *
     * @pre backend()!=NULL
     *
     * @throw Test_System_Exception if backend()==NULL
     * @throw Test_Exception if backend().exists_entry(@a id)==false
     * and the user rejects to update backend()
     */    
    virtual bool compare(::std::string const & id,::std::string const & data);
    // @}

    ////////////////////////////////////////////////////////////////////////////////
    /**
     * @name Encapsulated State
     * @{
     */    
private:
    Test_Data_Source * m_test_data_source;
    // @}
};

UNITTEST_NAMESPACE_END;
DIAGNOSTICS_NAMESPACE_END;


#endif
// vim:ts=4:sw=4
