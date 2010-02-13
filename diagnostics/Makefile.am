# This Makefile.am is maintained by config/update_makefiles, modifications may
# get lost. You need only change and maintain the "SUBDIRS =" line and possibly
# some LDADD for test cases, as directed by comments in case a test case is
# detected.
include $(top_srcdir)/model.am

# Add all desired subdirectories here, like
# SUBDIRS = dir1 dir2 dirX
SUBDIRS = extensions frame logger macros unittest util basic_exceptions

check_PROGRAMS = lib_annotations 
lib_annotations_SOURCES = lib_annotations.t.cpp
# add additional objects required to build lib_annotations here, like 
# lib_annotations_LDADD = ../base/libbase.la libbla.la
lib_annotations_LDADD = libdiagnostics.la unittest/test_system/libtest_system_ts.la util/libutil_ts.la

include_diagnosticsdir = $(includedir)/diagnostics
include_diagnostics_HEADERS = annotations.hpp configuration.hpp features.hpp instrumentation.hpp lib_annotations.hpp memory.hpp unittest.hpp 

lib_LTLIBRARIES = libdiagnostics.la
libdiagnostics_la_SOURCES =
libdiagnostics_la_LIBADD = extensions/instrumentation/libinstrumentation.la extensions/memory/libmemory.la frame/libframe.la logger/liblogger.la unittest/libunittest.la unittest/test_system/libtest_system.la util/libutil.la basic_exceptions/libbasic_exceptions.la

if STACKTRACE
libdiagnostics_la_LIBADD += extensions/stacktrace/libstacktrace.la
endif

libdiagnostics_la_LDFLAGS = -version-info 1:2:1 $(LIBLTDL)
TESTS = lib_annotations 
