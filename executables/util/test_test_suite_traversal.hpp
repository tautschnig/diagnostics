#ifndef DIAGNOSTICS__EXECUTABLES__UTIL__TEST_TEST_SUITE_HPP__INCLUDE_GUARD
#define DIAGNOSTICS__EXECUTABLES__UTIL__TEST_TEST_SUITE_HPP__INCLUDE_GUARD

#include <diagnostics/unittest/test_system/test_suite_traversal.hpp>
#include <diagnostics/unittest.hpp>

#include <iostream>

DIAGNOSTICS_NAMESPACE_BEGIN;
UNITTEST_NAMESPACE_BEGIN;
TEST_NAMESPACE_BEGIN;

class Test_Test_Suite_Traversal :
    public ::diagnostics::unittest::Test_Suite_Traversal
{
    typedef ::diagnostics::unittest::Test_Suite_Traversal Super;

    typedef ::diagnostics::unittest::Test_Suite Test_Suite;
    typedef ::diagnostics::unittest::Test_Case Test_Case;
    typedef ::diagnostics::Level_t Level_t;
public:
    Test_Test_Suite_Traversal(::std::ostream & stream) 
	: m_stream(stream)
    {
    }
    
    virtual void traverse(Test_Suite const & test_suite,
			  ::std::string mask,
			  Level_t const level)
    {
	m_indent=0;
	Super::traverse(test_suite,mask,level);
    }
    


protected:
    virtual void visit_hook(Test_Suite const & test_suite,
			    Path_t const & path,
			    Level_t const level)
    {
	m_stream << level_to_string(level) << ' ';
	for(int i=0;i<m_indent*2;++i) m_stream << ' ';
	m_stream << "VISIT_SUITE: /";
	Path_t::const_iterator cur(path.begin());
	Path_t::const_iterator const end(path.end());
	for(;cur!=end;++cur) m_stream << *cur << '/';
	m_stream << test_suite.name() << ::std::endl; 
	m_indent+=1;
    }
    

    virtual void leave_hook(Test_Suite const & test_suite,
			    Path_t const & path,
			    Level_t const level)
    {
	m_indent-=1;
	m_stream << level_to_string(level) << ' ';
	for(int i=0;i<m_indent*2;++i) m_stream << ' ';
	m_stream << "LEAVE_SUITE: /";
	Path_t::const_iterator cur(path.begin());
	Path_t::const_iterator const end(path.end());
	for(;cur!=end;++cur) m_stream << *cur << '/';
	m_stream << test_suite.name() << ::std::endl;
    }
    

    virtual void visit_hook(Test_Case const & test_case,
			    Path_t const & path,
			    Level_t const level)
    {
	m_stream << level_to_string(level) << ' ';
	for(int i=0;i<m_indent*2;++i) m_stream << ' ';
	m_stream << "VISIT_CASE: /";
	Path_t::const_iterator cur(path.begin());
	Path_t::const_iterator const end(path.end());
	for(;cur!=end;++cur) m_stream << *cur << '/';
	m_stream << test_case.name() << ::std::endl;
    }
private:
    ::std::ostream & m_stream;
    int m_indent;
};



TEST_NAMESPACE_END;
UNITTEST_NAMESPACE_END;
DIAGNOSTICS_NAMESPACE_END;


#endif
