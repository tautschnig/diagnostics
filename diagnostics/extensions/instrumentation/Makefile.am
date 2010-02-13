# This Makefile.am is maintained by config/update_makefiles, modifications may
# get lost. You need only change and maintain the "SUBDIRS =" line and possibly
# some LDADD for test cases, as directed by comments in case a test case is
# detected.
include $(top_srcdir)/model.am

# Add all desired subdirectories here, like
# SUBDIRS = dir1 dir2 dirX
SUBDIRS =

AM_CPPFLAGS += $(LTDLINCL)

noinst_LTLIBRARIES = libinstrumentation.la
libinstrumentation_la_SOURCES = load_symbol.cpp 
pkginclude_HEADERS = annotations.hpp load_symbol.hpp 
include_diagnostics_extensions_instrumentationdir = $(includedir)/diagnostics/extensions/instrumentation
include_diagnostics_extensions_instrumentation_HEADERS = annotations.hpp load_symbol.hpp 
