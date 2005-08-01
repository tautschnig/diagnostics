/*
 * Diagnostics - A Framework for Program Monitoring and Diagnostics
 * Copyright (C) 2002-2005 Christian Schallhart
 *
 * For permission to use, modify, copy, or distribute this software,
 * contact the author (christian@schallhart.net). 
 */

/**
 * @file diagnostics/macros/relation_modifier.hpp
 *
 * $Id: relation_modifier.hpp,v 1.2 2005/06/23 09:54:22 esdentem Exp $
 *
 * @author Christian Schallhart
 *
 * @brief [LEVEL: beta] @ref DIAGNOSTICS_RELATION is used to wrap a
 * comparision A OP B such that the conctents A and B are logged if
 * the comparision fails.
 *
 * @test diagnostics/macros/relation_modifier.t.cpp
 */

#ifndef DIAGNOSTICS__MACROS__RELATION_MODIFIER_HPP__INCLUDE_GUARD
#define DIAGNOSTICS__MACROS__RELATION_MODIFIER_HPP__INCLUDE_GUARD

#include <diagnostics/util/to_string.hpp>


/**
 * @brief This macro is used to adapt ASSERT and CHECK macros such
 * that they assert or a relation. If the relation is satisfied, the
 * arguments to the comparision are converted to strings and included
 * into the exception what and the log message.
 *
 * for example: DIAGNOSTICS_RELATION(DIAGNOSTICS_AUDIT_ASSERT1,Test_Exception,min,<=,max);
 *
 * This macros is usually wrapped into other macros for the sake of succinctness.
 */ 
#define DIAGNOSTICS_RELATION(MACRO,NAME,OP1,REL,OP2) \
     MACRO(NAME,\
          ((OP1) REL (OP2)), \
          "(" #OP1 ")" #REL "(" #OP2 ") EVALUATES TO (" \
           + ::diagnostics::internal::to_string((OP1),")",#REL,"(",(OP2),")"))


#endif

// vim:ts=4:sw=4
