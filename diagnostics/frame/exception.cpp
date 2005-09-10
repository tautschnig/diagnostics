/*
 * Diagnostics - A Framework for Program Monitoring and Diagnostics
 * Copyright (C) 2002-2005 Christian Schallhart
 *
 * For permission to use, modify, copy, or distribute this software,
 * contact the author (christian@schallhart.net). 
 */

/**
 * @file diagnostics/frame/exception.cpp
 *
 * $Id: exception.cpp,v 1.5 2005/06/23 09:54:18 esdentem Exp $
 *
 * @author Christian Schallhart
 *
 * @brief [LEVEL: beta] Implementation of @ref diagnostics::Exception
 */

#include <diagnostics/frame/exception.hpp>

DIAGNOSTICS_NAMESPACE_BEGIN;

Exception::~Exception() DIAGNOSTICS_EXCEPTIONS_THROW_DECL
{
}


DIAGNOSTICS_NAMESPACE_END;

// vim:ts=4:sw=4
