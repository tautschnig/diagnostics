#ifndef DIAGNOSTICS__SOURCE__UTIL__RECORD_VECTORS_TS_HPP__INCLUDE_GUARD
#define DIAGNOSTICS__SOURCE__UTIL__RECORD_VECTORS_TS_HPP__INCLUDE_GUARD

#include <diagnostics/frame/record.hpp>
#include <diagnostics/unittest/test_system/test_run_result.hpp>
#include <diagnostics/unittest.hpp>

#include <vector>

DIAGNOSTICS_NAMESPACE_BEGIN;
UNITTEST_NAMESPACE_BEGIN;
TEST_NAMESPACE_BEGIN;

struct Record_Vector
{
    virtual ::std::vector< ::diagnostics::Record> records()=0;
    virtual void check(::diagnostics::unittest::Test_Run_Result const & t,
		       bool const logging=false)=0;
    virtual ~Record_Vector() {}

    virtual Record_Vector* clone() const=0;
};


#if DIAGNOSTICS_SYSTEM_CALLS_ENABLED == 1
#  define CSTR_RECORD(NAME,LEVEL,TYPE) \
	  Record(LEVEL, \
		 TYPE, \
		 NAME,"","base","file",1, \
		 10,100,1000,10000,"host" \
		 )
#else
#  define CSTR_RECORD(NAME,LEVEL,TYPE) \
	  Record(LEVEL, \
		 TYPE, \
		 NAME,"","base","file",1 \
		 )
#endif

struct Empty_Trace_0sec_0usec 
    : public Record_Vector
{
    virtual Record_Vector* clone() const;
    virtual ::std::vector< ::diagnostics::Record> records();
    virtual void check(::diagnostics::unittest::Test_Run_Result const & t,
		       bool const logging=false);
};


////////////////////////////////////////////////////////////////////////////////

struct Empty_Trace_1sec_1usec_No_Carry 
    : public Record_Vector
{
    virtual Record_Vector* clone() const;
    virtual ::std::vector< ::diagnostics::Record> records();
    virtual void check(::diagnostics::unittest::Test_Run_Result const & t,
		       bool const logging=false);
};



////////////////////////////////////////////////////////////////////////////////

struct Empty_Trace_1sec_1usec_With_Carry 
    : public Record_Vector
{
    virtual Record_Vector* clone() const;
    virtual ::std::vector< ::diagnostics::Record> records();
    virtual void check(::diagnostics::unittest::Test_Run_Result const & t,
		       bool const logging=false);
};

////////////////////////////////////////////////////////////////////////////////

struct Trace_With_One_Failure 
    : public Record_Vector
{
    virtual Record_Vector* clone() const;
    virtual ::std::vector< ::diagnostics::Record> records();
    virtual void check(::diagnostics::unittest::Test_Run_Result const & t,
		       bool const logging=false);
};


////////////////////////////////////////////////////////////////////////////////

struct Trace_With_One_Invalidation 
    : public Record_Vector
{
    virtual Record_Vector* clone() const;
    virtual ::std::vector< ::diagnostics::Record> records();
    virtual void check(::diagnostics::unittest::Test_Run_Result const & t,
		       bool const logging=false);
};


////////////////////////////////////////////////////////////////////////////////

struct Trace_With_One_Failed_Check 
    : public Record_Vector
{
    virtual Record_Vector* clone() const;
    virtual ::std::vector< ::diagnostics::Record> records();
    virtual void check(::diagnostics::unittest::Test_Run_Result const & t,
		       bool const logging=false);
};

////////////////////////////////////////////////////////////////////////////////

struct Trace_With_All_Level_Type_Combinations 
    : public Record_Vector
{
    virtual Record_Vector* clone() const;
    virtual ::std::vector< ::diagnostics::Record> records();
    virtual void check(::diagnostics::unittest::Test_Run_Result const & t,
		       bool const logging=false);
    
    static void inner_records(::std::vector< ::diagnostics::Record> & result);
};

////////////////////////////////////////////////////////////////////////////////

struct Trace_With_All_Level_Type_Combinations_Times_2 
    : public Record_Vector
{
    virtual Record_Vector* clone() const;
    virtual ::std::vector< ::diagnostics::Record> records();
    virtual void check(::diagnostics::unittest::Test_Run_Result const & t,
		       bool const logging=false);
};

////////////////////////////////////////////////////////////////////////////////

struct Trace_With_Two_Test_Case_Enter_Msgs 
    : public Record_Vector
{
    virtual Record_Vector* clone() const;
    virtual ::std::vector< ::diagnostics::Record> records();
    virtual void check(::diagnostics::unittest::Test_Run_Result const & t,
		       bool const logging=false);
};

////////////////////////////////////////////////////////////////////////////////

struct Trace_With_No_Test_Case_Enter 
    : public Record_Vector
{
    virtual Record_Vector* clone() const;
    virtual ::std::vector< ::diagnostics::Record> records();
    virtual void check(::diagnostics::unittest::Test_Run_Result const & t,
		       bool const logging=false);
};

////////////////////////////////////////////////////////////////////////////////

struct Trace_With_Two_Test_Case_Exits 
    : public Record_Vector
{
    virtual Record_Vector* clone() const;
    virtual ::std::vector< ::diagnostics::Record> records();
    virtual void check(::diagnostics::unittest::Test_Run_Result const & t,
		       bool const logging=false);
};

#undef PUSH_RECORD

TEST_NAMESPACE_END;
UNITTEST_NAMESPACE_END;
DIAGNOSTICS_NAMESPACE_END;

#endif
