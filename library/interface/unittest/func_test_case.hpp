/**
 * @file 
 * $Id: func_test_case.hpp,v 1.4 2003/04/20 17:03:13 christian Exp $
 * 
 * @author Christian Schallhart
 *
 * @brief Func_Test_Case class 
 */

#ifndef DIAGNOSTICS__UNITTEST__FUNC_TEST_CASE_HPP__INCLUDE_GUARD
#define DIAGNOSTICS__UNITTEST__FUNC_TEST_CASE_HPP__INCLUDE_GUARD

#include <diagnostics/frame/namespace.hpp>
#include <diagnostics/frame/level.hpp>

#include <diagnostics/unittest/namespace.hpp>
#include <diagnostics/unittest/std_test_case.hpp>

DIAGNOSTICS_NAMESPACE_BEGIN;
UNITTEST_NAMESPACE_BEGIN;


/**
 * @brief The Func_Test_Case class is used to specify Test_Cases with
 * help of a functional object.
 *
 * @param FUNC must be copyable and must implement void
 * operator()(Test_Data & test_data) const
 *
 * The associated module test is located in test_func_test_case.cpp.
 */
template <typename FUNC>
class Func_Test_Case :
    public Std_Test_Case
{
    ////////////////////////////////////////////////////////////////////////////////
    /**
     * @name Disabled Construction
     * @{
     */
private:
    typedef Func_Test_Case<FUNC> Self;
    typedef Std_Test_Case Super;

    /**
     * @brief no default cstr
     */
    Func_Test_Case();
    /**
     * @brief no copy cstr
     */
    Func_Test_Case(Self const & other);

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
public:
    /**
     * @brief the only way to construct a Func_Test_Case. 
     *
     * @param func is the functional object used by @ref run. 
     *
     * All other parameters as well as the error conditions are the
     * same as in @ref Std_Test_Case::Std_Test_Case.
     */
    inline Func_Test_Case(FUNC const & func,
			  ::std::string const & name,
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
     * @brief The run method is only delegating to @ref m_func.
     */
    virtual void run(Test_Data & test_data) const;
private:
    FUNC const m_func;
    // @}
};

template<typename FUNC>
Func_Test_Case<FUNC>::Func_Test_Case(FUNC const & func,
				     ::std::string const & name,
				     int const timeout,
				     bool const is_rerunable,
				     bool const testable_at_prod,
				     bool const testable_at_debug,
				     bool const testable_at_audit,
				     Level_t const build_level)
    : Super(name,
	    timeout,
	    is_rerunable,
	    testable_at_prod,
	    testable_at_debug,
	    testable_at_audit,
	    build_level),
      m_func(func)
{
}

template<typename FUNC>
void Func_Test_Case<FUNC>::run(Test_Data & test_data) const
{
    m_func(test_data);
}

/**
 * @brief wrapper for the cstr to get rid of explicit template
 * parameter specification.
 */
template<typename FUNC>
Test_Case * create_func_test_case(FUNC const & func,
				  ::std::string const & name,
				  int const timeout,
				  bool const is_rerunable,
				  bool const testable_at_prod,
				  bool const testable_at_debug,
				  bool const testable_at_audit,
				  Level_t const build_level)
{
    return new Func_Test_Case<FUNC>(func,
				    name,
				    timeout,
				    is_rerunable,
				    testable_at_prod,
				    testable_at_debug,
				    testable_at_audit,
				    build_level);
}



UNITTEST_NAMESPACE_END;
DIAGNOSTICS_NAMESPACE_END;


#endif
