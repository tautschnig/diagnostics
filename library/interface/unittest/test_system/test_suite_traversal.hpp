#ifndef DIAGNOSTICS__UNITTEST__TEST_SYSTEM__TEST_SUITE_TRAVERSAL_HPP__INCLUDE_GUARD
#define DIAGNOSTICS__UNITTEST__TEST_SYSTEM__TEST_SUITE_TRAVERSAL_HPP__INCLUDE_GUARD

#include <diagnostics/unittest/namespace.hpp>

// used in the interface by value
#include <diagnostics/frame/level.hpp>

// used in the interface by reference
#include <string>

// used in the interface by reference
#include <vector>


DIAGNOSTICS_NAMESPACE_BEGIN;
UNITTEST_NAMESPACE_BEGIN;

// used in the interface by reference
// <diagnostics/unittest/test_suite.hpp>
class Test_Suite;

// used in the interface by reference
// <diagnostics/unittest/test_case.hpp>
class Test_Case;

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
    virtual void traverse(Test_Suite const & test_suite,
			  ::std::string mask,
			  Level_t const level);
protected:
    /**
     * @throw anything
     */
    virtual void visit_hook(Test_Suite const & test_suite,
			    ::std::vector< ::std::string> const & path,
			    Level_t const level)=0;
    /**
     * @throw anything
     */
    virtual void leave_hook(Test_Suite const & test_suite,
			    ::std::vector< ::std::string> const & path,
			    Level_t const level)=0;
    /**
     * @throw anything
     */
    virtual void visit_hook(Test_Case const & test_case,
			    ::std::vector< ::std::string> const & path,
			    Level_t const level)=0;
private:
    /**
     * @throw anything
     */
    void traverse(Test_Suite const & test_suite,
		  ::std::string mask,
		  ::std::vector< ::std::string> & path,
		  Level_t const level);
    /**
     * @throw anything
     */
    void traverse(Test_Case const & test_case,
		  ::std::string const & mask,
		  ::std::vector< ::std::string> const & path,
		  Level_t const level);
};


UNITTEST_NAMESPACE_END;
DIAGNOSTICS_NAMESPACE_END;

#endif

