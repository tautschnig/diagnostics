# This Makefile.am is maintained by config/update-makefiles, modifications may
# get lost. You need only change and maintain the "SUBDIRS =" line and possibly
# some LDADD for test cases, as directed by comments in case a test case is
# detected.
include $(top_srcdir)/model.am

# Add all desired subdirectories here, like
# SUBDIRS = dir1 dir2 dirX
SUBDIRS =

noinst_LTLIBRARIES = libbasic_exceptions.la
libbasic_exceptions_la_SOURCES = invalid_argument.cpp invalid_protocol.cpp low_level_exception.cpp not_implemented.cpp parse_error.cpp violated_invariance.cpp 
include_diagnostics_basic_exceptionsdir = $(includedir)/diagnostics/basic_exceptions
include_diagnostics_basic_exceptions_HEADERS = invalid_argument.hpp invalid_protocol.hpp low_level_exception.hpp not_implemented.hpp parse_error.hpp violated_invariance.hpp 
