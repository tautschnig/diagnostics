/**
 * @file 
 * $Id: std_test_case.hpp,v 1.3 2003/04/20 17:03:13 christian Exp $
 * 
 * @author Christian Schallhart
 *
 * @brief Std_Test_Case class 
 */

#ifndef DIAGNOSTICS__UNITTEST__STD_TEST_CASE_HPP__INCLUDE_GUARD
#define DIAGNOSTICS__UNITTEST__STD_TEST_CASE_HPP__INCLUDE_GUARD

#include <diagnostics/frame/namespace.hpp>
#include <diagnostics/frame/level.hpp>

#include <diagnostics/unittest/namespace.hpp>
#include <diagnostics/unittest/test_case.hpp>
#include <diagnostics/unittest/test_exception.hpp>

DIAGNOSTICS_NAMESPACE_BEGIN;
UNITTEST_NAMESPACE_BEGIN;

/**
 * @brief The Test_Case class is a stdandard implementation of the @ref Test_Case interface.
 *
 * Only the @ref run method is left pure virtual.
 *
 * The associated module test is located in test_std_test_case.cpp.
 */
class Std_Test_Case :
    public Test_Case
{
    ////////////////////////////////////////////////////////////////////////////////
    /**
     * @name Disabled Construction
     * @{
     */
private:
    typedef Std_Test_Case Self;

    /**
     * @brief no default cstr
     */
    Std_Test_Case();
    /**
     * @brief no copy cstr
     */
    Std_Test_Case(Self const & other);

    /**
     * @brief no assignement
     */
    Self & operator=(Self const & other);
    // @} 

    ////////////////////////////////////////////////////////////////////////////////
    /**
     * @name Construction/Destruction
     * @{
     */
protected:
    /**
     * @brief the only way to construct a Test_Case. To be used by a derived class.
     * 
     * @param name is the test case name.
     * @param timeout is the timeout of the Test_Case in seconds (HYBRID: 0 means no timeout at all).
     * @param is_rerunable is true iff the @ref run method can be called twice.
     * @param testable_at_prod is true iff the Test_Case is meant to succeed in a @ref level_prod build.
     * @param testable_at_debug symmetric to @a testable_at_prod
     * @param testable_at_audit symmetric to @a testable_at_prod
     * @param build_level the current build-level
     *
     * @throw Test_System_Exception if 
     * @arg @a name does not match the naming convention, i.e.,
     * it does contains a @ref DIAGNOSTICS_UNITTEST_TEST_CASE_NAME_SEPARATOR or a 
     * @ref DIAGNOSTICS_UNITTEST_TEST_DATA_NAME_SEPARATOR or equals the empty string.
     * @arg @a timeout is negative.
     */
    Std_Test_Case(::std::string const & name,
		  int const timeout,
		  bool const is_rerunable,
		  bool const testable_at_prod,
		  bool const testable_at_debug,
		  bool const testable_at_audit,
		  Level_t const build_level);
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
    virtual bool is_testable_at(Level_t const level) const;

    /**
     * @brief the build level of the concrete instance at hand
     *
     * @throw never
     */
    virtual Level_t build_level() const;


    /**
     * @brief the name of the Test_Case
     *
     * @throw never
     */
    virtual ::std::string const & name() const;

    /**
     * @brief the timeout of the Test_Case in seconds
     *
     * @throw never
     */
    virtual int timeout() const;
    
    /**
     * @brief returns true if the Test_Case can be run more than once
     *
     * @throw never
     */
    virtual bool is_rerunable() const;
private:
    ::std::string const m_name;
    int const m_timeout;
    bool const m_is_rerunable;
    int m_testable_at;
    Level_t const m_build_level;
    // @}
};


UNITTEST_NAMESPACE_END;
DIAGNOSTICS_NAMESPACE_END;


#endif
