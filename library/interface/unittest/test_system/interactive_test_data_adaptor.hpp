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
 * $Id: interactive_test_data_adaptor.hpp,v 1.4 2005/06/17 11:49:23 schallha Exp $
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

/**
 * @class Interactive_Test_Data_Adaptor diagnostics/unittest/test_system/interactive_test_data_adaptor.hpp
 *
 * @brief The Interactive_Test_Data_Adaptor adapts a @ref
 * Test_Data_Source to a @ref Test_Data such that in case of a mssing
 * entry or a missmatching entry in the @ref Test_Data_Source a
 * corresponding hook-method is called. 
 *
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
	Interactive_Test_Data_Adaptor();

    /**
     * @brief noop
     *
     * @throw never
     */
    virtual ~Interactive_Test_Data_Adaptor();
    // @}

    ////////////////////////////////////////////////////////////////////////////////
    /**
     * @name Implementation of the @ref Test_Data_Adaptor Interface
     * (including the @ref Test_Data interface)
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
	 * if backend().exists_entry(@a id)==false, p_missing_test_data(@a
	 * id,data) with data="" is called. If it returns true, then a new
	 * entry id,data (data possibly modified) is created.
	 *
     * @pre backend()!=NULL
     *
     * @throw Test_System_Exception if backend()==NULL
     * @throw Test_Exception if the entry is missing and p_missing_test_data returns false
     */
    virtual ::std::string const & get(::std::string const & id) const;
    
    /**
     * @brief checks backend().get_entry(@a id)== @a data -- if true,
     * true is returned. If false or the entry does not exist,
     * either p_missing_test_data or p_mismatching_test_data is called.
     *
     * If backend().exists_entry(@a id) and backend().get_entry(@a
     * id)==@a data, then true is returned.
     *
	 * If backend().exists_entry(@a id)==false, then
	 * p_missing_test_data(@a id, @a data) is called. If it returns
	 * true, then an entry @a id, @a data (@a data possibly modified) is created.
	 * Otherwise, Test_Exception is thrown.
	 *
	 * If backend().exists_entry(@a id)==true but
	 * backend().get_entry(@a id)!= @a data, p_missing_test_data(@a
	 * id, backend().get_entry(@a id), @ data) is invoked. If it
	 * returns true, then the entry is changed to @id, @a data (@a
	 * data possibly modified). Otherwise, Test_Exception is thrown.
	 *
     * @pre backend()!=NULL
     *
     * @throw Test_System_Exception if backend()==NULL
     * @throw Test_Exception if there is missing/mismatching and
     * uncorrected request (see above)
     */    
    virtual bool compare(::std::string const & id,::std::string const & data) const;
    // @}


	////////////////////////////////////////////////////////////////////////////////
    /**
     * @name Interaction Interface
     * @{
     */
protected:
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
	virtual bool p_missing_test_data(::std::string const & id, 
									 ::std::string & data) const =0;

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
	virtual bool p_mismatching_test_data(::std::string const & id,
										 ::std::string const & data,
										 ::std::string & new_data) const =0;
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
