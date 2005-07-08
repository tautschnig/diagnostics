/*
 * Diagnostics - A Framework for Program Monitoring and Diagnostics
 * Copyright (C) 2002-2005 Christian Schallhart
 *
 * For permission to use, modify, copy, or distribute this software,
 * contact the author (christian@schallhart.net). 
 */

#ifndef DIAGNOSTICS__EXTENSIONS__MEMORY__ANNOTATION__INCLUDE_GUARD
#define DIAGNOSTICS__EXTENSIONS__MEMORY__ANNOTATION__INCLUDE_GUARD

#include <diagnostics/frame/platform_config.hpp>

#if DIAGNOSTICS_SWITCH_MEMORY_ANALYSIS_ENABLED == 0

#  define DIAGNOSTICS_MEMORY_BASE_BALANCE_ENTER(LEVEL,LOG,CHECK) do { ((void)0)
#  define DIAGNOSTICS_MEMORY_BASE_BALANCE_EXIT                   } while(false)

#  define DIAGNOSTICS_MEMORY_BASE_LOG_BALANCE ((void)0)
#  define DIAGNOSTICS_MEMORY_BASE_ASSERT_BALANCE ((void)0)
#  define DIAGNOSTICS_MEMORY_BASE_LOG_TOTAL_BALANCE ((void)0)

#else

#  include <diagnostics/extensions/memory/tick.hpp>

#  include <diagnostics/frame/level.hpp>
#  include <diagnostics/frame/pp_config.hpp>

#  include <string>



DIAGNOSTICS_NAMESPACE_BEGIN;
MEMORY_NAMESAPCE_BEGIN;
INTERNAL_NAMESPACE_BEGIN;

class Allocation_Balance_Guard_Base
{
public:
    Allocation_Balance_Guard_Base(char const * const base_file_name,
				  char const * const file_name,
				  Level_t const level,
				  int const line,
				  bool const log,
				  bool const check);

    void close(Level_t const level, int const line,bool const log,bool const check);


    void assert_balance   (Level_t const level,int const line,int const base_line);
    void log_balance      (Level_t const level,int const line,int const base_line);
    void log_total_balance(Level_t const level,int const line,int const base_line);

    
private:
    char const * const m_base_file_name;
    char const * const m_file_name;
    Tick_t const m_creation_tick;
    Tick_t m_entering_total_number;
    ::std::size_t m_entering_total_size;
};

template<Level_t LEVEL,int LINE,bool LOG,bool CHECK>
class Allocation_Balance_Guard 
    : private Allocation_Balance_Guard_Base
{
public:
    inline Allocation_Balance_Guard(char const * const base_file_name,
				     char const * const file_name) 
	: Allocation_Balance_Guard_Base(base_file_name,file_name,LEVEL,LINE,LOG,CHECK)
    {
    }
    inline ~Allocation_Balance_Guard()
    {
	Allocation_Balance_Guard_Base::close(LEVEL,LINE,LOG,CHECK);
    }

    inline void log_balance(int const line)
    {
	Allocation_Balance_Guard_Base::log_balance(LEVEL,line,LINE);
    }

    inline void log_total_balance(int const line)
    {
	Allocation_Balance_Guard_Base::log_total_balance(LEVEL,line,LINE);
    }    

    inline void assert_balance(int const line)
    {
	Allocation_Balance_Guard_Base::assert_balance(LEVEL,line,LINE);
    }
    
};

INTERNAL_NAMESPACE_END;
MEMORY_NAMESAPCE_END;
DIAGNOSTICS_NAMESPACE_END;

#  define DIAGNOSTICS_MEMORY_BASE_BALANCE_ENTER(LEVEL,LOG,CHECK) \
          do { ::DIAGNOSTICS_NAMESPACE::MEMORY_NAMESAPCE::INTERNAL_NAMESPACE::Allocation_Balance_Guard< \
                          LEVEL, \
                          __LINE__, \
                          LOG, \
                          CHECK > \
			  diagnostics_internal_memory_guard(DIAGNOSTICS_BASE_FILE, __FILE__); { ((void)0)
#  define DIAGNOSTICS_MEMORY_BASE_BALANCE_EXIT } } while(false)

#  define DIAGNOSTICS_MEMORY_BASE_LOG_BALANCE diagnostics_internal_memory_guard.log_balance(__LINE__)
#  define DIAGNOSTICS_MEMORY_BASE_ASSERT_BALANCE diagnostics_internal_memory_guard.assert_balance(__LINE__)
#  define DIAGNOSTICS_MEMORY_BASE_LOG_TOTAL_BALANCE diagnostics_internal_memory_guard.log_total_balance(__LINE__)


#endif


/**
 * @brief This macro starts a block which turns on memory analysis --
 * but without logging memory allocation/deallocation and without
 * checking whether the allocations/deallocations are balanced, i.e.,
 * all allocations/deallocations are registered in the internal
 * allocation-database. Consequently, double-deallocations are
 * detected (in terms of unknown block deallocation) and a complete
 * allocation-database is maintained which avoids @ref
 * TYPE_FAILED_ASSERTION for blocks which have been allocated before
 * using @ref TEST_MEMORY_BALANCE_ENTER or a @ref
 * TEST_MEMORY_LOG_ENTER macro.
 */
#define TEST_MEMORY_ANALYSIS_ENTER DIAGNOSTICS_MEMORY_BASE_BALANCE_ENTER(::diagnostics::LEVEL_TEST,false,false)
#define TEST_MEMORY_ANALYSIS_EXIT  DIAGNOSTICS_MEMORY_BASE_BALANCE_EXIT


/**
 * @brief This macro checks whether @arg all chunks of which are
 * allocated inside of the framed block are deallocated again @arg and
 * no other blocks are deallocated inside of the framed block, i.e., a
 * block framed by these two macros must be completely neutral with
 * respect to memory consumption.
 *
 */
#define TEST_MEMORY_BALANCE_ENTER DIAGNOSTICS_MEMORY_BASE_BALANCE_ENTER(::diagnostics::LEVEL_TEST,false,true)
#define TEST_MEMORY_BALANCE_EXIT  DIAGNOSTICS_MEMORY_BASE_BALANCE_EXIT

/**
 * @brief This macro starts a block which switches on memory logging
 * -- all allocations and deallocations are logged (LEVEL_AUDIT).
 */
#define TEST_MEMORY_LOG_ENTER DIAGNOSTICS_MEMORY_BASE_BALANCE_ENTER(::diagnostics::LEVEL_TEST,true,false)
#define TEST_MEMORY_LOG_EXIT  DIAGNOSTICS_MEMORY_BASE_BALANCE_EXIT

/**
 * @brief Logs the number of blocks and the summed size of the
 * currently allocated memory (LEVEL_TEST) with respect to next @ref
 * TEST_MEMORY_LOG_ENTER or @ref TEST_MEMORY_BALANCE_ENTER context.
 */
#define TEST_MEMORY_LOG_BALANCE DIAGNOSTICS_MEMORY_BASE_LOG_BALANCE

/**
 * @brief Asserts (LEVEL_TEST) that the currently allocation status is
 * balanced with respect to next @ref TEST_MEMORY_LOG_ENTER or @ref
 * TEST_MEMORY_BALANCE_ENTER context. It is also asserted that no
 * blocks which had not been allocated within this context have been
 * deallocated.
 */
#define TEST_MEMORY_ASSERT_BALANCE DIAGNOSTICS_MEMORY_BASE_ASSERT_BALANCE

/**
 * @brief Logs the number of blocks and the summed size of the
 * currently allocated memory (LEVEL_TEST) with respect to outer-most
 * @ref TEST_MEMORY_LOG_ENTER, @ref TEST_MEMORY_BALANCE_ENTER or @ref
 * TEST_MEMORY_ANALYSIS_ENTER context.
 */
#define TEST_MEMORY_LOG_TOTAL_BALANCE DIAGNOSTICS_MEMORY_BASE_LOG_TOTAL_BALANCE

#endif

// vim:ts=4:sw=4
