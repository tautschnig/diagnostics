/*
 * Diagnostics - A Framework for Program Monitoring and Diagnostics
 * Copyright (C) 2002-2005 Christian Schallhart
 *
 * For permission to use, modify, copy, or distribute this software,
 * contact the author (christian@schallhart.net). 
 */


#include <diagnostics/extensions/instrumentation/load_symbol.hpp>

#include <diagnostics/macros/block_annotation.hpp>
#include <diagnostics/util/to_string.hpp>

#include <dlfcn.h>

DIAGNOSTICS_NAMESPACE_BEGIN;
INTERNAL_NAMESPACE_BEGIN;

void * load_symbol(char const * const lib_name,
		   char const * const sym_name)
{
	DIAGNOSTICS_BASE_BLOCK_GUARD(LEVEL_SYSTEM,TYPE_BLOCK_ENTER,TYPE_BLOCK_EXIT,0, 
								 to_string("INST: Loading '",sym_name,"' from '",lib_name,"'"));

	void * const handle(dlopen(lib_name, RTLD_LAZY));
    char const *err;
    if((err=dlerror())) {
		::std::string const msg(to_string("INST: Opening '",lib_name,"' FAILED: '",err,"'"));
		DIAGNOSTICS_BASE_LOG(LEVEL_SYSTEM,TYPE_TRACE,0, msg);
		DIAGNOSTICS_PANIC_LOG(msg);
		exit (1);
    }
	
    void * const result(dlsym(handle,sym_name));
    if((err=dlerror())) {
		::std::string const msg(to_string("INST: Loading: '",sym_name,"' FAILED: '",err,"'"));
		DIAGNOSTICS_BASE_LOG(LEVEL_SYSTEM,TYPE_TRACE,0, msg);
		DIAGNOSTICS_PANIC_LOG(msg);
		exit (1);
    }
    return result;
}

INTERNAL_NAMESPACE_END;
DIAGNOSTICS_NAMESPACE_END;
