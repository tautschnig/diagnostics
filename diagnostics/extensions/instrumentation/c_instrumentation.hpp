/*
 * Diagnostics - A Framework for Program Monitoring and Diagnostics
 * Copyright (C) 2002-2005 Christian Schallhart
 *
 * For permission to use, modify, copy, or distribute this software,
 * contact the author (christian@schallhart.net). 
 */

/**
 * @file diagnostics/extensions/c_instrumentation.hpp
 *
 * $Id: configuration.hpp,v 1.10 2005/06/23 09:54:18 esdentem Exp $
 *
 * @author Christian Schallhart
 *
 * @brief [LEVEL: alpha] 
 *
 * @todo document
 *
 * @todo add compile switching of this feature
 *
 * @todo add configuration for dlcfn
 */
#ifndef DIAGNOSTICS__EXTENSIONS__C_INSTRUMENTATION_HPP__INCLUDE_GUARD
#define DIAGNOSTICS__EXTENSIONS__C_INSTRUMENTATION_HPP__INCLUDE_GUARD

#include <diagnostics/macros/block_annotation.hpp>
#include <diagnostics/frame/pp_config.hpp>
#include <diagnostics/frame/level.hpp>


DIAGNOSTICS_NAMESPACE_BEGIN;
INTERNAL_NAMESPACE_BEGIN;

void * load_symbol(char const * const lib_name,
				   char const * const sym_name);

INTERNAL_NAMESPACE_END;
DIAGNOSTICS_NAMESPACE_END;


#define DIAGNOSTICS_INSTRUMENT_C_CALL1(LIB_NAME,RETURN_TYPE,PROC,ARGS,THROW,CALL,MESG) \
RETURN_TYPE PROC ARGS THROW \
{ \
	DIAGNOSTICS_BASE_BLOCK_GUARD(::diagnostics::LEVEL_SYSTEM, \
                                 ::diagnostics::TYPE_PROCEDURE_ENTER, \
                                 ::diagnostics::TYPE_PROCEDURE_EXIT,0, \
								 (MESG)); \
   typedef RETURN_TYPE (*Proc_t) ARGS ; \
   static Proc_t real_proc=NULL; \
   if(real_proc==NULL) \
   real_proc = (Proc_t)::diagnostics::internal::load_symbol((LIB_NAME),#PROC); \
   return (*real_proc) CALL; \
}

// keep redundant
#define DIAGNOSTICS_INSTRUMENT_C_CALL(LIB_NAME,RETURN_TYPE,PROC,ARGS,THROW,CALL) \
RETURN_TYPE PROC ARGS THROW \
{ \
	DIAGNOSTICS_BASE_BLOCK_GUARD(::diagnostics::LEVEL_SYSTEM, \
                                 ::diagnostics::TYPE_PROCEDURE_ENTER, \
                                 ::diagnostics::TYPE_PROCEDURE_EXIT,0, \
								 DIAGNOSTICS_FUNC_NAME); \
   typedef RETURN_TYPE (*Proc_t) ARGS ; \
   static Proc_t real_proc=NULL; \
   if(real_proc==NULL) \
   real_proc = (Proc_t)::diagnostics::internal::load_symbol((LIB_NAME),#PROC); \
   return (*real_proc) CALL; \
}



#endif
