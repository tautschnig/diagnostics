/*
 * Diagnostics - A Framework for Program Monitoring and Diagnostics
 * Copyright (C) 2002-2005 Christian Schallhart
 *
 * For permission to use, modify, copy, or distribute this software,
 * contact the author (christian@schallhart.net). 
 */

#ifndef DIAGNOSTICS__EXTENSIONS__MEMORY__ALLOCATION_RECORD__INCLUDE_GUARD
#define DIAGNOSTICS__EXTENSIONS__MEMORY__ALLOCATION_RECORD__INCLUDE_GUARD

#include <diagnostics/extensions/memory/tick.hpp>

DIAGNOSTICS_NAMESPACE_BEGIN;
MEMORY_NAMESAPCE_BEGIN;

class Allocation_Record 
{
    typedef Allocation_Record Self;
public:
    inline Allocation_Record() 
		: m_len(0),
		  m_creation_tick(0) 
    {
    }
    inline Allocation_Record(::std::size_t const len,Tick_t const  creation_tick) 
		: m_len(len),
		  m_creation_tick(creation_tick) 
    {
    }
    inline Allocation_Record(Self const & other) 
		: m_len(other.m_len),
		  m_creation_tick(other.m_creation_tick) 
    {
    }

    inline Self & operator=(Self const & other)
    {
		m_len=other.m_len;
		m_creation_tick=other.m_creation_tick;
		return *this;
    }

    ::std::size_t m_len;
    Tick_t m_creation_tick;
};

MEMORY_NAMESAPCE_END;
DIAGNOSTICS_NAMESPACE_END;


#endif

// vim:ts=4:sw=4
