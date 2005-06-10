/*
 * Diagnostics - A Framework for Program Monitoring and Diagnostics
 * Copyright (C) 2002-2005 Christian Schallhart
 *
 * For permission to use, modify, copy, or distribute this software,
 * contact the author (christian@schallhart.net). 
 */


#ifndef DIAGNOSTICS__SOURCE__UTIL__ASSERT_RECORD_TS___INCLUDE_GUARD
#define DIAGNOSTICS__SOURCE__UTIL__ASSERT_RECORD_TS___INCLUDE_GUARD

#include <diagnostics/frame/record.hpp>

#define TEST_ASSERT_RECORD(LEVEL,TYPE,NR_WHAT,STR_WHAT,BASE,FILE,LINE) do {\
    TEST_ASSERT(Test_Exception,current->level()==(LEVEL)); \
    TEST_ASSERT(Test_Exception,current->type()==(TYPE)); \
    TEST_ASSERT(Test_Exception,current->nr_what()==(NR_WHAT)); \
    TEST_ASSERT(Test_Exception,current->str_what()==(STR_WHAT)); \
    TEST_ASSERT(Test_Exception,current->base_file_name()==(BASE)); \
    TEST_ASSERT(Test_Exception,current->file_name()==(FILE)); \
    TEST_ASSERT(Test_Exception,current->line()==(LINE)); } while(false)

#define TEST_ASSERT_RECORD1(LEVEL,TYPE,NR_WHAT,STR_WHAT) do {\
    TEST_ASSERT(Test_Exception,current->level()==(LEVEL)); \
    TEST_ASSERT(Test_Exception,current->type()==(TYPE)); \
    TEST_ASSERT(Test_Exception,current->nr_what()==(NR_WHAT)); \
    TEST_ASSERT(Test_Exception,current->str_what()==(STR_WHAT)); } while(false)

#endif
