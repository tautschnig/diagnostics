#ifndef DIAGNOSTICS__UNITTEST__TEST_SYSTEM__TEST_SUITE_TRAVERSAL_HPP__INCLUDE_GUARD
#define DIAGNOSTICS__UNITTEST__TEST_SYSTEM__TEST_SUITE_TRAVERSAL_HPP__INCLUDE_GUARD

#include <diagnostics/unittest/test_suite.hpp>

DIAGNOSTICS_NAMESPACE_BEGIN;
UNITTEST_NAMESPACE_BEGIN;

class Test_Suite_Traversal
{
public:
    /**
     * @throw never
     */
    virtual ~Test_Suite_Traversal();
protected:
    /**
     * @throw never
     */
    Test_Suite_Traversal();

public:
    /**
     * @throw anything
     */
    void traverse(Test_Suite const * const test_suite,
		  ::std::string mask,
		  Level_t const level);
protected:
    /**
     * @throw anything
     */
    virtual void visit_hook(Test_Suite const * const test_suite,
			    ::std::vector< ::std::string> const & path,
			    Level_t const level)=0;
    /**
     * @throw anything
     */
    virtual void leave_hook(Test_Suite const * const test_suite,
			    ::std::vector< ::std::string> const & path,
			    Level_t const level)=0;
    /**
     * @throw anything
     */
    virtual void visit_hook(Test_Case const * const test_case,
			    ::std::vector< ::std::string> const & path,
			    Level_t const level)=0;
private:
    /**
     * @throw anything
     */
    void traverse(Test_Suite const * const test_suite,
		  ::std::string mask,
		  ::std::vector< ::std::string> & path,
		  Level_t const level);
    /**
     * @throw anything
     */
    void traverse(Test_Case const * const test_case,
		  ::std::string const & mask,
		  ::std::vector< ::std::string> const & path,
		  Level_t const level);
};


UNITTEST_NAMESPACE_END;
DIAGNOSTICS_NAMESPACE_END;

#endif

