/*
 * Diagnostics - A Framework for Program Monitoring and Diagnostics
 * Copyright (C) 2002-2005 Christian Schallhart
 *
 * For permission to use, modify, copy, or distribute this software,
 * contact the author (christian@schallhart.net). 
 */


#ifndef DIAGNOSTICS__EXTENSIONS__MEMORY__OPERATORS__INCLUDE_GUARD
#define DIAGNOSTICS__EXTENSIONS__MEMORY__OPERATORS__INCLUDE_GUARD

#include <diagnostics/frame/platform_config.hpp>

#if DIAGNOSTICS_SWITCH_MEMORY_ANALYSIS_ENABLED == 1

#include <diagnostics/extensions/memory/allocation_database.hpp>

#include <cstdlib>
 
void* operator new(::std::size_t const len) 
    throw(::std::bad_alloc)
{ 
    void* const result(malloc(len));
    ::diagnostics::memory::Allocation_Database::register_allocation(result,len);
    return result; 
}

void operator delete(void * const p,::std::size_t const len) 
{ 
    if(p==NULL) return;
    if(::diagnostics::memory::Allocation_Database::register_deallocation(p))
	free(p); 
}
void operator delete(void * const p) 
    throw()
{ 
    if(p==NULL) return;
    ::diagnostics::memory::Allocation_Database::register_deallocation(p);
    free(p); 
}

void* operator new[](::std::size_t const len) 
    throw(::std::bad_alloc)
{ 
    void* const result(malloc(len));
    ::diagnostics::memory::Allocation_Database::register_allocation(result,len);
    return result; 
}
void operator delete[](void * const p,::std::size_t const len) 
{ 
    if(p==NULL) return;
    ::diagnostics::memory::Allocation_Database::register_deallocation(p);
    free(p); 
}
void operator delete[](void * const p) 
    throw()
{ 
    if(p==NULL) return;
    ::diagnostics::memory::Allocation_Database::register_deallocation(p);
    free(p); 
}

#endif

#endif

// vim:ts=4:sw=4
