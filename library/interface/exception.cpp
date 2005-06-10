/*
 * Diagnostics - A Framework for Program Monitoring and Diagnostics
 * Copyright (C) 2002-2005 Christian Schallhart
 *
 * For permission to use, modify, copy, or distribute this software,
 * contact the author (christian@schallhart.net). 
 */

/**
 * @file "library/interface/exception.cpp"
 *
 * $Id: exception.cpp,v 1.4 2005/06/10 13:39:58 schallha Exp $
 *
 * @author Christian Schallhart
 *
 * @brief [LEVEL: alpha] Implementation of @ref diagnostics::Exception
 */

#include <diagnostics/exception.hpp>

DIAGNOSTICS_NAMESPACE_BEGIN;

Exception::~Exception() DIAGNOSTICS_EXCEPTIONS_THROW_DECL
{
}


DIAGNOSTICS_NAMESPACE_END;
