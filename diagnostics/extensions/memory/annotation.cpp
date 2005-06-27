/*
 * Diagnostics - A Framework for Program Monitoring and Diagnostics
 * Copyright (C) 2002-2005 Christian Schallhart
 *
 * For permission to use, modify, copy, or distribute this software,
 * contact the author (christian@schallhart.net). 
 */


#include <diagnostics/extensions/memory/annotation.hpp>

#include <diagnostics/extensions/memory/allocation_database.hpp>

#include <diagnostics/frame/logging_facility.hpp>

#include <diagnostics/util/to_string.hpp>

#include <diagnostics/unittest/test_system/internal_code_guard.hpp>

#include <algorithm>

using ::diagnostics::internal::to_string;

UNNAMED_NAMESPACE_BEGIN;

char const * block_name(bool const log,bool const check)
{
    if(log) 
	return "type=\"Memory_Logging\"";
    else if(check)
	return "type=\"Memory_Balance\"";
    else 
	return "type=\"Memory_Analysis\"";
}

UNNAMED_NAMESPACE_END;

DIAGNOSTICS_NAMESPACE_BEGIN;
MEMORY_NAMESAPCE_BEGIN;
INTERNAL_NAMESPACE_BEGIN;

Allocation_Balance_Guard_Base::Allocation_Balance_Guard_Base(char const * const base_file_name,
							     char const * const file_name,
							     Level_t const level,
							     int const line,						     
							     bool const log,
							     bool const check) 
    : m_base_file_name(base_file_name),
      m_file_name(file_name),
      m_creation_tick(Allocation_Database::creation_tick()+1)
    
{
    DIAGNOSTICS_UNITTEST_INTERNAL_CODE_ENTER;
    // obtain current balance
    Allocation_Database::balance(m_entering_total_size,m_entering_total_number);

    // log the block entry
    Logging_Facility::log
	(::diagnostics::LEVEL_AUDIT,
	 TYPE_BLOCK_ENTER,
	 0,
	 block_name(log,check),
	 m_base_file_name,
	 m_file_name,
	 line);

    // activate @ref Allocation_Database (log==true -> all changes are logged)
    Allocation_Database::analysis_on(log);
    DIAGNOSTICS_UNITTEST_INTERNAL_CODE_EXIT;
}

void Allocation_Balance_Guard_Base::close(Level_t const level,
					  int const line,
					  bool const log,
					  bool const check) 
{
    DIAGNOSTICS_UNITTEST_INTERNAL_CODE_ENTER;
    if(check) assert_balance(level,line,line);
    Allocation_Database::analysis_off(log);

    // log the block exit
    Logging_Facility::log
	(::diagnostics::LEVEL_AUDIT,
	 TYPE_BLOCK_EXIT,
	 0,
	 block_name(log,check),
	 m_base_file_name,
	 m_file_name,
	 line);
    DIAGNOSTICS_UNITTEST_INTERNAL_CODE_EXIT;
}


void Allocation_Balance_Guard_Base::assert_balance(Level_t const level,int const line,int const base_line)
{
    DIAGNOSTICS_UNITTEST_INTERNAL_CODE_ENTER;
#ifdef __GNUC__ 
#  if __GNUC__ > 2
#    define DIAGNOSTICS_EXTENSIONS_MEM_INTERNAL_ALLOCATION_ASSERT_ACTIVE 0
#  else
#    define DIAGNOSTICS_EXTENSIONS_MEM_INTERNAL_ALLOCATION_ASSERT_ACTIVE 1
#  endif
#else
#  define DIAGNOSTICS_EXTENSIONS_MEM_INTERNAL_ALLOCATION_ASSERT_ACTIVE 1
#endif

#if DIAGNOSTICS_EXTENSIONS_MEM_INTERNAL_ALLOCATION_ASSERT_ACTIVE == 1
#  define DIAGNOSTICS_EXTENSIONS_MEM_INTERNAL_ALLOCATION_ERROR_LEVEL TYPE_FAILED_ASSERTION
#else
#  define DIAGNOSTICS_EXTENSIONS_MEM_INTERNAL_ALLOCATION_ERROR_LEVEL TYPE_TRACE
#endif

    ::std::size_t size;
    Tick_t number;
    Allocation_Database::balance(m_creation_tick,size,number);
    if(number>0) {
	Logging_Facility::log
	    (level,
	     DIAGNOSTICS_EXTENSIONS_MEM_INTERNAL_ALLOCATION_ERROR_LEVEL,
	     0,
	     "error.name=\"Memory_Leak\" leaked.bytes="+
	     to_string(size) + " leaked.blocks=" + to_string(number),
	     m_base_file_name,
	     m_file_name,
	     line);
	Tick_t ticks[128];
	Tick_t * ticks_begin(ticks);
	Tick_t * const ticks_end(Allocation_Database::unallocated_blocks(m_creation_tick,ticks,ticks+128));
	::std::sort(ticks_begin,ticks_end);
	::std::string tick_report("Leaked Ticks:");
	for(;ticks_begin!=ticks_end;++ticks_begin){
	    tick_report+=' ';
	    tick_report+=to_string(*ticks_begin);
	}
	Logging_Facility::log
	    (level,
	     TYPE_TRACE,
	     0,
	     tick_report,
	     m_base_file_name,
	     m_file_name,
	     line);
    }
    ::std::size_t total_size;
    Tick_t total_number;
    Allocation_Database::balance(total_size,total_number);
    // compensating for leak
    total_size-=size; 
    total_number-=number; 
    // total_number<=m_number_blocks (we do not assert -- but if
    // this condition is not met something wired happened (we are
    // single threaded)).
    if(total_number!=m_entering_total_number) {
	Logging_Facility::log
	    (level,
	     DIAGNOSTICS_EXTENSIONS_MEM_INTERNAL_ALLOCATION_ERROR_LEVEL,
	     0,
	     "error.name=\"Memory_Antileak\" antileak.bytes="
	     + to_string(m_entering_total_size-total_size) + " antileak.blocks=" 
	     + to_string(m_entering_total_number-total_number),
	     m_base_file_name,
	     m_file_name,
	     line);
    }
    DIAGNOSTICS_UNITTEST_INTERNAL_CODE_EXIT;
}

void Allocation_Balance_Guard_Base::log_balance(Level_t const level,int const line,int const base_line)
{
    DIAGNOSTICS_UNITTEST_INTERNAL_CODE_ENTER;
    ::std::size_t size;
    Tick_t number;
    Allocation_Database::balance(m_creation_tick,size,number);
    Logging_Facility::log
	(level,
	 TYPE_TRACE,
	 0,
	 "type=\"Memory_Balance\" state.bytes="
	 + to_string(size) + " state.blocks=" 
	 + to_string(number),
	 m_base_file_name,
	 m_file_name,
	 line);
    DIAGNOSTICS_UNITTEST_INTERNAL_CODE_EXIT;
}

void Allocation_Balance_Guard_Base::log_total_balance(Level_t const level,int const line, int const base_line)
{
    DIAGNOSTICS_UNITTEST_INTERNAL_CODE_ENTER;
    ::std::size_t size;
    Tick_t number;
    Allocation_Database::balance(size,number);
    Logging_Facility::log
	(level,
	 TYPE_TRACE,
	 0,
	 "type=\"Memory_Total_Balance\" state.bytes="
	 + to_string(size) + " state.blocks=" 
	 + to_string(number),
	 m_base_file_name,
	 m_file_name,
	 line);
    DIAGNOSTICS_UNITTEST_INTERNAL_CODE_EXIT;
}

INTERNAL_NAMESPACE_END;
MEMORY_NAMESAPCE_END;
DIAGNOSTICS_NAMESPACE_END;

// vim:ts=4:sw=4
