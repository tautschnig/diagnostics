
#ifndef DIAGNOSTICS__UNITTEST__TEST_CASE_HPP__INCLUDE_GUARD
#define DIAGNOSTICS__UNITTEST__TEST_CASE_HPP__INCLUDE_GUARD

#include <diagnostics/frame/namespace.hpp>
#include <diagnostics/frame/level.hpp>
#include <diagnostics/unittest/test_data.hpp>



#include <string>

DIAGNOSTICS_NAMESPACE_BEGIN;

class Test_Case
{
public:
    virtual ~Test_Case();

    virtual void run(Test_Data & test_data)=0;

    virtual string const & name() throw()=0;

    virtual Level_t compilation_level() throw() =0;
    virtual bool    is_rerunable()  throw() =0;
    
};

DIAGNOSTICS_NAMESPACE_END;


#endif
