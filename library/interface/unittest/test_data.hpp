
#ifndef DIAGNOSTICS__UNITTEST__TESTDATA_HPP__INCLUDE_GUARD
#define DIAGNOSTICS__UNITTEST__TESTDATA_HPP__INCLUDE_GUARD

#include <diagnostics/frame/namespace.hpp>
#include <diagnostics/unittest/namespace.hpp>

#include <string>

DIAGNOSTICS_NAMESPACE_BEGIN;
UNITTEST_NAMESPACE_BEGIN;

class Test_Data
{
public:
    virtual ~Test_Data();

    virtual ::std::string const & get(::std::string const & id) const =0;
    virtual bool compare(::std::string const & id,::std::string const & data)=0;
};

UNITTEST_NAMESPACE_END;
DIAGNOSTICS_NAMESPACE_END;

#endif
