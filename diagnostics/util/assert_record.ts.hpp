/*
 * Diagnostics - A Framework for Program Monitoring and Diagnostics
 * Copyright (C) 2002-2005 Christian Schallhart
 *
 * For permission to use, modify, copy, or distribute this software,
 * contact the author (christian@schallhart.net). 
 */

/**
 * @file diagnostics/util/assert_record.ts.hpp
 *
 * $Id$
 *
 * @author Christian Schallhart
 *
 * @brief @ref TEST_ASSERT_RECORD and @ref TEST_ASSERT_RECORD1
 *
 * @test none
 */


#ifndef DIAGNOSTICS__UTIL__ASSERT_RECORD_TS___INCLUDE_GUARD
#define DIAGNOSTICS__UTIL__ASSERT_RECORD_TS___INCLUDE_GUARD

#include <diagnostics/frame/record.hpp>

#define TEST_ASSERT_RECORD(LEVEL,TYPE,NR_WHAT,STR_WHAT,BASE,FILE,LINE) do {\
    TEST_ASSERT(current->level()==(LEVEL)); \
    TEST_ASSERT(current->type()==(TYPE)); \
    TEST_ASSERT(current->nr_what()==(NR_WHAT)); \
    TEST_ASSERT(current->str_what()==(STR_WHAT)); \
    TEST_ASSERT(current->base_file_name()==(BASE)); \
    TEST_ASSERT(current->file_name()==(FILE)); \
    TEST_ASSERT(current->line()==(LINE)); } while(false)

#define TEST_ASSERT_RECORD1(LEVEL,TYPE,NR_WHAT,STR_WHAT) do {\
    TEST_ASSERT(current->level()==(LEVEL)); \
    TEST_ASSERT(current->type()==(TYPE)); \
    TEST_ASSERT(current->nr_what()==(NR_WHAT)); \
    TEST_ASSERT(current->str_what()==(STR_WHAT)); } while(false)

#endif
// vim:ts=4:sw=4
