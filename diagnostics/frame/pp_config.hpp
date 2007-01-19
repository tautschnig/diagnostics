/*
 * Diagnostics - A Framework for Program Monitoring and Diagnostics
 * Copyright (C) 2002-2005 Christian Schallhart
 *
 * For permission to use, modify, copy, or distribute this software,
 * contact the author (christian@schallhart.net). 
 */

/**
 * @file diagnostics/frame/pp_config.hpp
 *
 * $Id: pp_config.hpp,v 1.3 2005/06/23 09:54:20 esdentem Exp $
 *
 * @author Christian Schallhart
 *
 * @brief [LEVEL: beta] The marcos used to reflect the code --
 * compiler dependent configuration: @ref DIAGNOSTICS_BASE_FILE and
 * @ref DIAGNOSTICS_FUNC_NAME.
 *
 * @test none
 */
#ifndef DIAGNOSTICS__MACROS__PP_CONFIG_HPP__INCLUDE_GUARD
#define DIAGNOSTICS__MACROS__PP_CONFIG_HPP__INCLUDE_GUARD

/**
 * @brief Guard for __BASE_FILE__
 */
#ifndef __BASE_FILE__
#  define __BASE_FILE__ ""
#endif

/**
 * @brief The base file of the current preprocessing
 */
#ifndef DIAGNOSTICS_BASE_FILE
#  define DIAGNOSTICS_BASE_FILE __BASE_FILE__
#endif

/**
 * @brief Pretty printed function name
 */
#ifndef DIAGNOSTICS_FUNC_NAME
#ifndef WIN32
#  define DIAGNOSTICS_FUNC_NAME __PRETTY_FUNCTION__
#else
#  define DIAGNOSTICS_FUNC_NAME __FUNCSIG__ 
#endif
#endif

#endif

// vim:ts=4:sw=4
