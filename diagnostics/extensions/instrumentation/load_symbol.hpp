/*
 * Diagnostics - A Framework for Program Monitoring and Diagnostics
 * Copyright (C) 2002-2005 Christian Schallhart
 *
 * For permission to use, modify, copy, or distribute this software,
 * contact the author (christian@schallhart.net). 
 */

/**
 * @file diagnostics/extensions/instrumentation/load_symbol.hpp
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
#ifndef DIAGNOSTICS__EXTENSIONS__INSTRUMENTATION__LOAD_SYMBOL_HPP__INCLUDE_GUARD
#define DIAGNOSTICS__EXTENSIONS__INSTRUMENTATION__LOAD_SYMBOL_HPP__INCLUDE_GUARD

#include <diagnostics/frame/namespace.hpp>


DIAGNOSTICS_NAMESPACE_BEGIN;
INTERNAL_NAMESPACE_BEGIN;

/**
 * @brief loads and returns the symbol with name @a sym_name from
 * library @a lib_name.
 *
 * @attention If an error occurs during loading (e.g., the library @a
 * lib_name does not exist or does not contain a symbol of name @a
 * sym_name), a log message is sent to the ordinary log-stream and to
 * the panic log. Then exit(1) will be called.
 *
 * Log messages are generated on calling this method.
 * 
 * @throw never
 */ 
void * load_symbol(char const * const lib_name,
				   char const * const sym_name);

INTERNAL_NAMESPACE_END;
DIAGNOSTICS_NAMESPACE_END;

#endif
