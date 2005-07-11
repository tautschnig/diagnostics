/*
 * Diagnostics - A Framework for Program Monitoring and Diagnostics
 * Copyright (C) 2002-2005 Christian Schallhart
 *
 * For permission to use, modify, copy, or distribute this software,
 * contact the author (christian@schallhart.net). 
 */

/**
 * @file diagnostics/configuration.hpp
 *
 * $Id: configuration.hpp,v 1.10 2005/06/23 09:54:18 esdentem Exp $
 *
 * @author Christian Schallhart
 *
 * @brief [LEVEL: beta] Use-Case: The include-files for configuring
 * the diagnostics framework. 
 *
 * Include this file only, if you have to configure the diagnostics
 * framework (usually the case in the main-component of an
 * executable). If you only use the diagnostics framework, include
 * @ref diagnostics/macros/front_end.hpp (probably, you are not doing
 * this directly, see the documentation of this file). If you are
 * testing, include diagnostics/unittest.hpp.
 */
#ifndef DIAGNOSTICS__CONFIGURATION_HPP__INCLUDE_GUARD
#define DIAGNOSTICS__CONFIGURATION_HPP__INCLUDE_GUARD

#include <diagnostics/frame/logging_config.hpp>
#include <diagnostics/frame/set_initial_loggers.hpp>

#endif

// vim:ts=4:sw=4
