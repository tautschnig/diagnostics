#ifndef DIAGNOSTICS__EXTENSIONS__MEMORY__ALLOCATION_DATABASE__INCLUDE_GUARD
#define DIAGNOSTICS__EXTENSIONS__MEMORY__ALLOCATION_DATABASE__INCLUDE_GUARD

// used by value in the interface
#include <diagnostics/extensions/memory/tick.hpp>

DIAGNOSTICS_NAMESPACE_BEGIN;
MEMORY_NAMESAPCE_BEGIN;

struct Allocation_Database
{
public:
    static void register_new_call(void* const p, ::std::size_t const len);
    static void register_delete_call(void* const p);

    static void reset();

    static void check_on(bool const logging);
    static void check_off(bool const logging);

    static Tick_t creation_tick();

    static void balance(Tick_t const start_from,
			::std::size_t & size,
			Tick_t & number);

    static void balance(::std::size_t & size,
			Tick_t & number);
};


MEMORY_NAMESAPCE_END;
DIAGNOSTICS_NAMESPACE_END;

#endif

