/**
 * @file 
 * $Id: test_data.hpp,v 1.6 2003/04/19 20:40:38 christian Exp $
 * 
 * @author Christian Schallhart
 *
 * @brief Test_Data Interface
 */

#ifndef DIAGNOSTICS__UNITTEST__TESTDATA_HPP__INCLUDE_GUARD
#define DIAGNOSTICS__UNITTEST__TESTDATA_HPP__INCLUDE_GUARD

#include <diagnostics/frame/namespace.hpp>
#include <diagnostics/unittest/namespace.hpp>
#include <diagnostics/unittest/test_exception.hpp>

#include <string>

DIAGNOSTICS_NAMESPACE_BEGIN;
UNITTEST_NAMESPACE_BEGIN;


/**
 * @brief A Test_Data Interface is supplied to each @ref Test_Case
 * when its run method is called. The @ref Test_Case can use this
 * interface to obtain data by using the @ref get method and to check
 * whether some results match by invoking the @ref compare method.
 * The handling in the case of an error (non-existing entry or
 * mismatch) depends on the underlying implementation.
 *
 * @note A concrete implementation might interact with the user in the
 * case of an error and allow the user to modify the underlying
 * Test_Data. This is useful for building up Test_Data for Test_Cases.
 */
class Test_Data
{
public:
    /**
     * @throw never
     */
    virtual ~Test_Data();

    /**
     * @brief gives a reference to the string with @a id
     *
     * @throw Test_Exception if no string with @a id can be supplied.
     *
     * @throw Test_System_Exception if an internal error occurs (not
     * caused by the testcase but by the test environment).
     */
    virtual ::std::string const & get(::std::string const & id) const 
	=0;

    /**
     * @brief compares @a data with the string of @a id (returns
     * true in case of a match)
     *
     * @throw Test_Exception if no string with @a id can be supplied.
     *
     * @throw Test_System_Exception if an internal error occurs (not
     * caused by the testcase but by the test environment).
     */
    virtual bool compare(::std::string const & id,::std::string const & data) 
	=0;
};

UNITTEST_NAMESPACE_END;
DIAGNOSTICS_NAMESPACE_END;

#endif
