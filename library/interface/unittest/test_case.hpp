/**
 * @file 
 * $Id: test_case.hpp,v 1.12 2003/04/20 17:03:13 christian Exp $
 * 
 * @author Christian Schallhart
 *
 * @brief Test_Case interface 
 */

#ifndef DIAGNOSTICS__UNITTEST__TEST_CASE_HPP__INCLUDE_GUARD
#define DIAGNOSTICS__UNITTEST__TEST_CASE_HPP__INCLUDE_GUARD

#include <diagnostics/frame/namespace.hpp>
#include <diagnostics/frame/level.hpp>

#include <diagnostics/unittest/namespace.hpp>
#include <diagnostics/unittest/test_data.hpp>

#include <string>

DIAGNOSTICS_NAMESPACE_BEGIN;
UNITTEST_NAMESPACE_BEGIN;

/**
 * @brief The Test_Case interface is used to specify Test_Cases to the
 * test system. 
 *
 * A Test_Case comes with the following data:
 * @arg its name,
 * @arg its timeout in seconds (0 means no timeout at all)
 * @arg whether it is rerunable
 * @arg and the debug level at which it is testable
 * Finally, the Test_Case comes with the @ref run method which is
 * called to run the Test_Case at hand.
 */
class Test_Case
{
public:
    /**
     * @throw never
     */
    virtual ~Test_Case();

    ////////////////////////////////////////////////////////////////////////////////
    /**
     * @name Hook for Test_Case code
     * @{
     */
public:
    /**
     * @brief The hook method called by the testing environment to invoke the Test_Case
     * 
     * This method is supposed to terminate within @ref timeout() seconds, and to produce
     * no error in the build levels which are described by @ref is_testable_at().
     * This method is only allowed to be invoked twice within the same process iff
     * @ref is_rerunable() returns true. The latter is useful for testcases which
     * test static entities. 
     * @throw anything
     */
    virtual void run(Test_Data & test_data) const=0;
    // @}
    
    ////////////////////////////////////////////////////////////////////////////////
    /**
     * @name Formal Test_Case description
     * @{
     */
public:
    /**
     * @brief returns true for @a level if the Test_Case is supposed
     * to succeed at build level @a level
     *
     * @throw never
     */
    virtual bool is_testable_at(Level_t const level) const=0;

    /**
     * @brief the build level of the concrete instance at hand
     *
     * @throw never
     */
    virtual Level_t build_level() const=0;

    /**
     * @brief the name of the Test_Case
     *
     * @throw never
     */
    virtual ::std::string const & name() const=0;

    /**
     * @brief the timeout of the Test_Case in seconds
     *
     * @throw never
     */
    virtual int timeout() const=0;
    
    /**
     * @brief returns true if the Test_Case can be run more than once
     *
     * @throw never
     */
    virtual bool is_rerunable() const=0;
    // @}
};


UNITTEST_NAMESPACE_END;
DIAGNOSTICS_NAMESPACE_END;


#endif
