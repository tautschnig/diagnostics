/**
 * @file
 * $Id: namespace.hpp,v 1.3 2003/03/16 02:43:01 christian Exp $
 *
 * @author Christian Schallhart
 *
 * @brief The used namespaces as macros: diagnostics, internal and unnamed
 */

#ifndef DIAGNOSTICS__FRAME__NAMESPACE_HPP__INCLUDE_GUARD
#define DIAGNOSTICS__FRAME__NAMESPACE_HPP__INCLUDE_GUARD

#ifndef DIAGNOSTICS_NAMESPACE
#  define DIAGNOSTICS_NAMESPACE diagnostics
#  define DIAGNOSTICS_NAMESPACE_BEGIN namespace DIAGNOSTICS_NAMESPACE {
#  define DIAGNOSTICS_NAMESPACE_END }
#endif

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

