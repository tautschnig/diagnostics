/**
 * @file 
 * $Id: test_exception.hpp,v 1.3 2003/04/19 20:40:38 christian Exp $
 * 
 * @author Christian Schallhart
 *
 * @brief Test_Exception and Test_System_Exception classes
 */

#ifndef DIAGNOSTICS__UNITTEST__TEST_EXCEPTION_HPP__INCLUDE_GUARD
#define DIAGNOSTICS__UNITTEST__TEST_EXCEPTION_HPP__INCLUDE_GUARD

#include <diagnostics/unittest/namespace.hpp>
#include <diagnostics/std_exception.hpp>


DIAGNOSTICS_NAMESPACE_BEGIN;
UNITTEST_NAMESPACE_BEGIN;

/**
 * @brief Thrown if the test system detects an error of a @ref Test_Case.
 *
 * For example, if a @ref Test_Case tries to get a string from @ref Test_Data
 * which does not exist, @ref Test_Data will throw a Test_Exception.
 */
class Test_Exception :
    public Std_Exception
{
public:
    /**
     * @throw never
     */
    inline Test_Exception(::std::string const & what) :
	Std_Exception(what)
    {
    }
    /**
       @throw never
     */
    virtual char const * name() const;
};

/**
 * @brief Thrown if the test system detects detects an internal error or if
 * the client tries to tries to initialize a components of the test system in 
 * an erroneous way.
 *
 * For example, if a @ref Test_Case tries to get a string from @ref Test_Data
 * but the underlying @ref Test_Data is not initialized yet. 
 */
class Test_System_Exception :
    public Std_Exception
{
public:
    /**
     * @throw never
     */
    inline Test_System_Exception(::std::string const & what) :
	Std_Exception(what)
    {
    }
    /**
     * @throw never
     */
    virtual char const * name() const;
};


UNITTEST_NAMESPACE_END;
DIAGNOSTICS_NAMESPACE_END;

#endif

