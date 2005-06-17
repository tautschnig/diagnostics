/*
 * Diagnostics - A Framework for Program Monitoring and Diagnostics
 * Copyright (C) 2002-2005 Christian Schallhart
 *
 * For permission to use, modify, copy, or distribute this software,
 * contact the author (christian@schallhart.net). 
 */

/**
 * @file diagnostics/unittest/test_system/interactive_test_data_adaptor.hpp
 *
 * @brief [LEVEL: init] @ref
 * diagnostics::unittest::Interactive_Test_Data_Adaptor class
 *
 * $Id: interactive_test_data_adaptor.hpp,v 1.2 2005/06/17 01:02:11 schallha Exp $
 *
 * @todo check file
 * 
 * @author Christian Schallhart
 */
#ifndef DIAGNOSTICS__UNITTEST__TEST_SYSTEM__INTERACTIVE_TEST_DATA_ADAPTOR_HPP__INCLUDE_GUARD
#define DIAGNOSTICS__UNITTEST__TEST_SYSTEM__INTERACTIVE_TEST_DATA_ADAPTOR_HPP__INCLUDE_GUARD

// used as base class
#include <diagnostics/unittest/test_system/test_data_adaptor.hpp>

DIAGNOSTICS_NAMESPACE_BEGIN;
UNITTEST_NAMESPACE_BEGIN;

// forward declaration
class Interactive_Test_Data_Adaptor_Interaction;

// used in the interface by reference
// <diagnostics/unittest/test_system/test_run_result.hpp>
class Test_Run_Result;

// used in the interface by reference
// <diagnostics/unittest/test_system/test_list_result.hpp>
class Test_List_Result;


/**
 * @class Interactive_Test_Data_Adaptor diagnostics/unittest/test_system/interactive_test_data_adaptor.hpp
 *
 * @todo document
 *
 * @test library/source/unittest/test_system/interactive_test_data_adaptor.t.cpp
 *
 * @nosubgrouping
 */
class Interactive_Test_Data_Adaptor :
    public Test_Data_Adaptor
{
    ////////////////////////////////////////////////////////////////////////////////
    /**
     * @name Types
     * @{
     */
private:
    typedef Interactive_Test_Data_Adaptor Self;
    // @}

    ////////////////////////////////////////////////////////////////////////////////
    /**
     * @name Disabled Creation
     * @{
     */
private:
    Interactive_Test_Data_Adaptor(Self const & other);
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
    explicit Interactive_Test_Data_Adaptor(Interactive_Test_Data_Adaptor_Interaction & interaction);

    /**
     * @brief noop
     *
     * @throw never
     */
    virtual ~Interactive_Test_Data_Adaptor();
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
     * returns the get_entry(@a id), if not, missing_test_data of @ref
     * Interactive_Test_Data_Adaptor_Interaction is called.
     * 
     * if backend().exists_entry(@a id)==false, the @ref Interactive_Test_Data_Adaptor_Interaction 
	 * is asked whether a new entry should be added -- and if so, which 
	 * string should be added. If the @ref Interactive_Test_Data_Adaptor_Interaction adds an entry, 
	 * the underlying @ref Test_Data_Source is updated.
     *
     * @pre backend()!=NULL
     *
     * @throw Test_System_Exception if backend()==NULL
     * @throw Test_Exception if neither backend() nor @ref Interactive_Test_Data_Adaptor_Interaction are
     * able/willing to supply a data-string for @a id
     */
    virtual ::std::string const & get(::std::string const & id) const;
    
    /**
     * @brief checks backend().get_entry(@a id)== @a data -- if true, true is returned.
     * If false or the entry does not exist, the @ref Interactive_Test_Data_Adaptor_Interaction is consulted.
     *
     * If backend().exists_entry(@a id) and backend().get_entry(@a
     * id)==@a data, then true is returned.
     *
     * if backend().exists_entry(@a id)==false, the @ref Interactive_Test_Data_Adaptor_Interaction 
	 * is asked whether a new entry should be added -- and if so, which 
	 * string should be added. If the @ref Interactive_Test_Data_Adaptor_Interaction adds an entry, 
	 * the underlying @ref Test_Data_Source is updated.
     *
     * If there is a mismatch (backend().exists_entry(@a id)==true),
     * the mismatching_test_data of @ref
     * Interactive_Test_Data_Adaptor_Interaction is invoked.  * If the
     * underlying @ref Interactive_Test_Data_Adaptor_Interaction
     * indicates to change the sting, * backend() is updated
     * accordingly.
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
	Interactive_Test_Data_Adaptor_Interaction * m_interaction;
    Test_Data_Source * m_test_data_source;
    // @}
};


/**
 * @class Interactive_Test_Data_Adaptor_Interaction diagnostics/unittest/test_system/interactive_test_data_adaptor.hpp
 *
 * @brief The Interactive_Test_Data_Adaptor_Interaction 
 * encapsulates the user interactions which might occur during a test
 * run by attempted modification of the test database.  A concrete
 * @ref Interactive_Test_Data_Adaptor_Interaction might be used for
 * batch runs or interactive runs.
 *
 * @todo improve
 *
 * @test no testing
 *
 * @nosubgrouping
 */
class Interactive_Test_Data_Adaptor_Interaction
{
    ////////////////////////////////////////////////////////////////////////////////
    /**
     * @name Creation
     * @{
     */
public:
    /**
     * @brief do nothing
     *
     * @throw never
     */
	virtual ~Interactive_Test_Data_Adaptor_Interaction();
    // @}


	////////////////////////////////////////////////////////////////////////////////
    /**
     * @name Interaction Interface
     * @{
     */
public:
	/**
     * @brief If an entry in the testdata database is missing, this
     * method is called. @a id is the id of the missing data while @a
     * data is the proposed value.
	 *
	 * @return true if the @a id is a accepted with a possible
	 * modified value @a data
	 *
	 * @throw never
     */ 
	virtual bool missing_test_data(::std::string const & id, 
								   ::std::string & data)=0;

	/**
     * @brief If an entry in the testdata database is not matched,
     * this method is called. @a id is the id of the mismatched data
     * while @a data is the old stored value. In @a new_data the newly
     * occurring data is stored.
	 *
	 * @return true if the @a id is a accepted with a possible
	 * modified value @a new_data
	 *
	 * @throw never
     */ 
	virtual bool mismatching_test_data(::std::string const & id,
									   ::std::string const & data,
									   ::std::string & new_data)=0;
	// @}
};


UNITTEST_NAMESPACE_END;
DIAGNOSTICS_NAMESPACE_END;


#endif
