#                                               -*- Autoconf -*-
# Process this file with autoconf to produce a configure script.

# copied from /usr/share/autoconf/m4sugar/m4sh.m4
AC_DEFUN([mt_VAR_SET],[
  AS_LITERAL_IF([$1],
         [$1=$2],
         [eval "$1=AS_ESCAPE([$2])"])
])

# copied from /usr/share/autoconf/autoconf/libs.m4
AC_DEFUN([mt_CHECK_CPLUSPLUS_LIB],[
  AC_LANG([C++])
  m4_ifval([$4], , [AH_CHECK_LIB([$1])])dnl
  AS_LITERAL_IF([$1],
                [AS_VAR_PUSHDEF([ac_Lib], [ac_cv_lib_$1_$3])],
                [AS_VAR_PUSHDEF([ac_Lib], [ac_cv_lib_$1''_$3])])dnl
  AC_CACHE_CHECK([for $3 in -l$1], ac_Lib,
  [ac_check_lib_save_LIBS=$LIBS
  LIBS="-l$1 $6 $LIBS"
  AC_LINK_IFELSE(AC_LANG_PROGRAM([$2],[$3]),
                 [mt_VAR_SET(ac_Lib, yes)],
                 [mt_VAR_SET(ac_Lib, no)])
  LIBS=$ac_check_lib_save_LIBS])
  AS_IF([test AS_VAR_GET(ac_Lib) = yes],
        [m4_default([$4], [AC_DEFINE_UNQUOTED(AS_TR_CPP(HAVE_LIB$1), [], 
        [$1 found])
    LIBS="-l$1 $LIBS"
  ])],
        [$5])dnl
  AS_VAR_POPDEF([ac_Lib])dnl
])

AC_PREREQ(2.59)
AC_INIT([diagnostics],[0.0.1],[schallha@model.in.tum.de])
AC_CONFIG_SRCDIR([diagnostics/annotations.hpp])
AC_CONFIG_AUX_DIR(config)
#AC_CONFIG_SUBDIRS(libltdl)
AC_CONFIG_HEADER(config.h)
# suppress -I. -I. -I../.., includes explicitly set
AM_INIT_AUTOMAKE([1.8 nostdinc])

AC_SUBST(ac_aux_dir)

# Checks for programs.
# the rest is tested using c++
AC_LANG([C++])
AC_PROG_CXX
#AC_PROG_CC
#AC_PROG_CPP
AC_PROG_CXXCPP
AC_PROG_INSTALL
AC_PROG_LN_S
AC_PROG_MAKE_SET

#AC_LIBTOOL_DLOPEN
#AC_LIBLTDL_INSTALLABLE
AC_PROG_LIBTOOL
#AC_SUBST(INCLTDL)
#AC_SUBST(LIBLTDL)

##AC_ARG_WITH(diagnostics,
##            [--with-diagnostics=<path>,<diag-level> path to diagnostics library
##            and diagnosis level (can be audit, debug, binary or off)],
##            [DIAGNOSTICSDIR=${with_diagnostics/,*/} 
##            DIAGNOSTICSLEVEL=${with_diagnostics/*,/}
##            if test "x$DIAGNOSTICSLEVEL " = xoff; then
##              DIAGNOSTICSLEVEL=-1
##            elif test "x$DIAGNOSTICSLEVEL" = xbinary; then
##              DIAGNOSTICSLEVEL=0
##            elif test "x$DIAGNOSTICSLEVEL" = xdebug; then
##              DIAGNOSTICSLEVEL=1
##            elif test "x$DIAGNOSTICSLEVEL" = xaudit; then
##              DIAGNOSTICSLEVEL=2
##            else
##              AC_MSG_ERROR([diagnosis level must be one of audit, debug, binary or off!])
##            fi
##            mt_CHECK_CPLUSPLUS_LIB([diagnostics], [
#include <vector>
##namespace diagnostics
##{
##class Logger;
##char const * diagnostics_library_version(bool const);
##void set_initial_loggers(::std::vector<Logger *> & loggers)
##{
##}
##}
##              ], [diagnostics::diagnostics_library_version(true)], 
####              [:], , 
##              [-lACE -L${DIAGNOSTICSDIR}/bin/lib]) 
##            ],
##            DIAGNOSTICSLEVEL=-1
##           )
##AC_SUBST(DIAGNOSTICSDIR)
##AC_SUBST(DIAGNOSTICSLEVEL)
#AM_CONDITIONAL(DIAGNOSTICS, [test -n "$DIAGNOSTICSDIR"])           

AC_CHECK_PROG([PKGCONFIG],[pkg-config],[1],[0])

if test "x$PKGCONFIG" = "x0" ; then
  AC_MSG_ERROR([pkg-config not found in PATH. Please install it first.])
fi

PKG_PROG_PKG_CONFIG

PKG_CHECK_MODULES(ACE,ACE,
                  [LDFLAGS="$LDFLAGS -lACE -ldl -lpthread -lrt"],
                  [CXXFLAGS="-DDIAGNOSTICS_HAVE_ACE=0 \
                   -DDIAGNOSTICS_SWITCH_SYSTEM_CALLS_ENABLED=0 \
                   -DDIAGNOSTICS_SWITCH_MULTITHREADING_ENABLED=0"])

# Checks for header files.
AC_CHECK_HEADERS([string \
                  algorithm \
                  exception \
                  cstdio \
                  cstdlib \
                  cassert \
                  fstream \
                  map \
                  stack \
                  sstream \
                  iostream \
                  utility \
                  vector],
                  [],
                  AC_MSG_ERROR([Essential header $ac_header missing]))
# ltdl.h

# Checks for typedefs, structures, and compiler characteristics.
AC_TYPE_PID_T
AC_TYPE_SIZE_T
AC_CHECK_TYPES([ptrdiff_t])

# Checks for library functions.
AC_FUNC_MALLOC
AC_CHECK_FUNCS([atexit gettimeofday])

AC_CONFIG_FILES([Makefile
                 diagnostics/Makefile
                 diagnostics/extensions/Makefile
                 diagnostics/extensions/instrumentation/Makefile
                 diagnostics/extensions/memory/Makefile
                 diagnostics/frame/Makefile
                 diagnostics/logger/Makefile
                 diagnostics/macros/Makefile
                 diagnostics/unittest/Makefile
                 diagnostics/unittest/test_system/Makefile
                 diagnostics/util/Makefile])

DX_HTML_FEATURE(ON)
DX_CHM_FEATURE(OFF)
DX_CHI_FEATURE(OFF)
DX_MAN_FEATURE(OFF)
DX_RTF_FEATURE(OFF)
DX_XML_FEATURE(OFF)
DX_PDF_FEATURE(OFF)
DX_PS_FEATURE(OFF)
DX_INIT_DOXYGEN(diagnostics, config/doxygen.cfg, doc/dx)

AC_OUTPUT

