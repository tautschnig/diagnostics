/**
 * @file diagnostics/frame/pp_config.hpp
 *
 * $Id: pp_config.hpp,v 1.1 2003/05/16 12:09:51 christian Exp $
 *
 * @author Christian Schallhart
 *
 * @brief [LEVEL: alpha] The marcos used to reflect the code --
 * compiler dependent configuration.
 */
#ifndef DIAGNOSTICS__MACROS__PP_CONFIG_HPP__INCLUDE_GUARD
#define DIAGNOSTICS__MACROS__PP_CONFIG_HPP__INCLUDE_GUARD

/**
 * @brief The base file of the current preprocessing.
 */
#ifndef DIAGNOSTICS_BASE_FILE
#  define DIAGNOSTICS_BASE_FILE __BASE_FILE__
#endif

/**
 * @brief Pretty printed function name
 */
#ifndef DIAGNOSTICS_FUNC_NAME
#  define DIAGNOSTICS_FUNC_NAME __PRETTY_FUNCTION__
#endif

#endif
