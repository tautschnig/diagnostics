# This Makefile.am is maintained by config/update_makefiles, modifications may
# get lost. You need only change and maintain the "SUBDIRS =" line and possibly
# some LDADD for test cases, as directed by comments in case a test case is
# detected.
include $(top_srcdir)/model.am

# Add all desired subdirectories here, like
# SUBDIRS = dir1 dir2 dirX
SUBDIRS =

noinst_LTLIBRARIES = libframe.la
libframe_la_SOURCES = exception.cpp logger.cpp logging_config.cpp logging_config_exception.cpp logging_facility.cpp logging_implementation.cpp logging_mutex.cpp record.cpp std_exception.cpp version.cpp 
pkginclude_HEADERS = exception.hpp level.hpp logger.hpp logging_config.hpp logging_config_exception.hpp logging_facility.hpp logging_implementation.hpp logging_mutex.hpp namespace.hpp platform.hpp platform_config.hpp pp_config.hpp record.hpp set_initial_loggers.hpp std_exception.hpp type.hpp version.hpp 
check_PROGRAMS = level logging_config logging_facility record type 
level_SOURCES = level.t.cpp
# add additional objects required to build level here, like 
# level_LDADD = ../base/libbase.la libbla.la
level_LDADD = $(top_builddir)/diagnostics/libdiagnostics.la ../unittest/test_system/libtest_system_ts.la ../util/libutil_ts.la

logging_config_SOURCES = logging_config.t.cpp
# add additional objects required to build logging_config here, like 
# logging_config_LDADD = ../base/libbase.la libbla.la
logging_config_LDADD = $(top_builddir)/diagnostics/libdiagnostics.la ../unittest/test_system/libtest_system_ts.la ../util/libutil_ts.la

logging_facility_SOURCES = logging_facility.t.cpp
# add additional objects required to build logging_facility here, like 
# logging_facility_LDADD = ../base/libbase.la libbla.la
logging_facility_LDADD = $(top_builddir)/diagnostics/libdiagnostics.la ../unittest/test_system/libtest_system_ts.la ../util/libutil_ts.la

record_SOURCES = record.t.cpp
# add additional objects required to build record here, like 
# record_LDADD = ../base/libbase.la libbla.la
record_LDADD = $(top_builddir)/diagnostics/libdiagnostics.la ../unittest/test_system/libtest_system_ts.la ../util/libutil_ts.la

type_SOURCES = type.t.cpp
# add additional objects required to build type here, like 
# type_LDADD = ../base/libbase.la libbla.la
type_LDADD = $(top_builddir)/diagnostics/libdiagnostics.la ../unittest/test_system/libtest_system_ts.la ../util/libutil_ts.la

include_diagnostics_framedir = $(includedir)/diagnostics/frame
include_diagnostics_frame_HEADERS = exception.hpp level.hpp logger.hpp logging_config.hpp logging_config_exception.hpp logging_facility.hpp logging_implementation.hpp logging_mutex.hpp namespace.hpp platform.hpp platform_config.hpp pp_config.hpp record.hpp set_initial_loggers.hpp std_exception.hpp type.hpp version.hpp 
TESTS = level logging_config logging_facility record type 
