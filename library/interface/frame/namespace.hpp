/**
 * @file diagnostics/frame/namespace.hpp
 *
 * @brief [LEVEL: alpha] The used namespaces as macros: diagnostics, internal and unnamed
 *
 * $Id: namespace.hpp,v 1.4 2003/04/23 20:58:21 christian Exp $
 *
 * @author Christian Schallhart
 */

#ifndef DIAGNOSTICS__FRAME__NAMESPACE_HPP__INCLUDE_GUARD
#define DIAGNOSTICS__FRAME__NAMESPACE_HPP__INCLUDE_GUARD

#define DIAGNOSTICS_NAMESPACE diagnostics
#define DIAGNOSTICS_NAMESPACE_BEGIN namespace DIAGNOSTICS_NAMESPACE {
#define DIAGNOSTICS_NAMESPACE_END }

#ifndef INTERNAL_NAMESPACE
#  define INTERNAL_NAMESPACE internal
#  define INTERNAL_NAMESPACE_BEGIN namespace INTERNAL_NAMESPACE {
#  define INTERNAL_NAMESPACE_END }
#endif

#ifndef UNNAMED_NAMESPACE_BEGIN
#  define UNNAMED_NAMESPACE_BEGIN namespace {
#  define UNNAMED_NAMESPACE_END }
#endif


#endif

