#ifndef DIAGNOSTICS__EXTENSIONS__MEMORY__ANNOTATION__INCLUDE_GUARD
#define DIAGNOSTICS__EXTENSIONS__MEMORY__ANNOTATION__INCLUDE_GUARD

#include <diagnostics/extensions/memory/tick.hpp>

#include <diagnostics/frame/level.hpp>
#include <diagnostics/frame/pp_config.hpp>

#include <string>

DIAGNOSTICS_NAMESPACE_BEGIN;
MEMORY_NAMESAPCE_BEGIN;
INTERNAL_NAMESPACE_BEGIN;

class Allocation_Balance_Guard_Base
{
public:
    Allocation_Balance_Guard_Base(char const * const base_file_name,
				  char const * const file_name,
				  bool const log);
    void balance(Level_t const level,int const line,bool const check,bool const log);
private:
    char const * const m_base_file_name;
    char const * const m_file_name;
    Tick_t const m_creation_tick;
};

template<Level_t LEVEL,int LINE,bool LOG,bool CHECK>
class Allocation_Balance_Guard 
    : private Allocation_Balance_Guard_Base
{
public:
    inline Allocation_Balance_Guard(char const * const base_file_name,
				     char const * const file_name) 
	: Allocation_Balance_Guard_Base(base_file_name,file_name,LOG)
    {
    }
    inline ~Allocation_Balance_Guard()
    {
	balance(LEVEL,LINE,CHECK,LOG);
    }
};

INTERNAL_NAMESPACE_END;
MEMORY_NAMESAPCE_END;
DIAGNOSTICS_NAMESPACE_END;

#define DIAGNOSTICS_MEMORY_BASE_BALANCE_ENTER(LEVEL,LOG,CHECK) \
          do { ::DIAGNOSTICS_NAMESPACE::MEMORY_NAMESAPCE::INTERNAL_NAMESPACE::Allocation_Balance_Guard< \
                          LEVEL, \
                          __LINE__, \
                          LOG, \
                          CHECK > \
			  internal__block_guard(DIAGNOSTICS_BASE_FILE, __FILE__); { ((void)0)
#define DIAGNOSTICS_MEMORY_BASE_BALANCE_EXIT } } while(false)



#define TEST_MEMORY_BALANCE_ENTER DIAGNOSTICS_MEMORY_BASE_BALANCE_ENTER(::diagnostics::LEVEL_TEST,false,true)
#define TEST_MEMORY_BALANCE_EXIT  DIAGNOSTICS_MEMORY_BASE_BALANCE_EXIT

#define TEST_MEMORY_LOG_ENTER DIAGNOSTICS_MEMORY_BASE_BALANCE_ENTER(::diagnostics::LEVEL_TEST,true,false)
#define TEST_MEMORY_LOG_EXIT  DIAGNOSTICS_MEMORY_BASE_BALANCE_EXIT


#endif
