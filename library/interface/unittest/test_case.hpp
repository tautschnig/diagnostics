/**
 * @file 
 * $Id: test_case.hpp,v 1.10 2003/04/19 20:40:38 christian Exp $
 * 
 * @author Christian Schallhart
 *
 * @brief Test_Case class 
 */

#ifndef DIAGNOSTICS__UNITTEST__TEST_CASE_HPP__INCLUDE_GUARD
#define DIAGNOSTICS__UNITTEST__TEST_CASE_HPP__INCLUDE_GUARD

#include <diagnostics/frame/namespace.hpp>
#include <diagnostics/frame/level.hpp>

#include <diagnostics/unittest/namespace.hpp>
#include <diagnostics/unittest/test_data.hpp>
#include <diagnostics/unittest/test_exception.hpp>

#include <string>

DIAGNOSTICS_NAMESPACE_BEGIN;
UNITTEST_NAMESPACE_BEGIN;

/**
 * @brief The Test_Case class is used to specify Test_Cases to the
 * test system. This class contains the data which describes a Test_Case 
 * formally.
 *
 * A Test_Case comes with
 * @arg its name,
 * @arg its timeout in seconds (0 means no timeout at all)
 * @arg whether it is rerunable
 * @arg and the debug level at which it is testable
 * Finally, the Test_Case comes with a pure virtual method, the @ref run method. 
 * This method is called to run the Test_Case at hand.
 *
 * The associated module test is located in test_test_case.cpp.
 */
class Test_Case
{
    ////////////////////////////////////////////////////////////////////////////////
    /**
     * @name Construction/Destruction
     * @{
     */
private:
    typedef Test_Case Self;

    /**
     * @brief no default cstr
     */
    Test_Case();
    /**
     * @brief no copy cstr
     */
    Test_Case(Self const & other);

    /**
     * @brief no assignement
     */
    Self & operator=(Self const & other);

protected:
    /**
     * @brief the only way to construct a Test_Case. To be used by a derived class.
     * 
     * @arg @a name is the test case name.
     * @arg @a timeout is the timeout of the Test_Case in seconds (HYBRID: 0 means no timeout at all).
     * @arg @a is_rerunable is true iff the @ref run method can be called twice.
     * @arg @a testable_at_prod is true iff the Test_Case is meant to succeed in a @ref level_prod build.
     * @arg @a testable_at_debug and @a testable_at_audit symmetric to @a testable_at_prod
     *
     * @throw Test_System_Exception if 
     * @arg @a name does not match the naming convention, i.e.,
     * it does contains a @ref DIAGNOSTICS_UNITTEST_TEST_CASE_NAME_SEPARATOR or a 
     * @ref DIAGNOSTICS_UNITTEST_TEST_DATA_NAME_SEPARATOR
     * @arg @a timeout is negative.
     */
    Test_Case(::std::string const & name,
	      int const timeout,
	      bool const is_rerunable,
	      bool const testable_at_prod,
	      bool const testable_at_debug,
	      bool const testable_at_audit);

public:
    /**
     * @throw never
     */
    virtual ~Test_Case();
    // @}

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
    bool is_testable_at(Level_t const level) const { return (m_testable_at&(1<<level)); }

    /**
     * @brief the name of the Test_Case
     *
     * @throw never
     */
    ::std::string const & name() const { return m_name; }

    /**
     * @brief the timeout of the Test_Case in seconds
     *
     * @throw never
     */
    int timeout() const { return m_timeout; }
    
    /**
     * @brief returns true if the Test_Case can be run more than once
     *
     * @throw never
     */
    bool                  is_rerunable() const { return m_is_rerunable; }
private:
    ::std::string const m_name;
    int const m_timeout;
    bool const m_is_rerunable;
    int m_testable_at;
    // @}
};


UNITTEST_NAMESPACE_END;
DIAGNOSTICS_NAMESPACE_END;


#endif
