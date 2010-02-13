# This Makefile.am is maintained by config/update_makefiles, modifications may
# get lost. You need only change and maintain the "SUBDIRS =" line and possibly
# some LDADD for test cases, as directed by comments in case a test case is
# detected.
include $(top_srcdir)/model.am

# Add all desired subdirectories here, like
# SUBDIRS = dir1 dir2 dirX
SUBDIRS = test_system

noinst_LTLIBRARIES = libunittest.la
libunittest_la_SOURCES = name_separators.cpp std_test_case.cpp stream_test_system_main.cpp test_case.cpp test_data.cpp test_exception.cpp test_suite.cpp test_system_exception.cpp 
pkginclude_HEADERS = build_test_suite.hpp func_test_case.hpp name_separators.hpp namespace.hpp std_test_case.hpp stream_test_system_main.hpp test_case.hpp test_case_cstr.hpp test_data.hpp test_exception.hpp test_suite.hpp test_system_exception.hpp testing_namespaces.hpp 
check_PROGRAMS = func_test_case name_separators std_test_case test_case_cstr test_suite 
func_test_case_SOURCES = func_test_case.t.cpp
# add additional objects required to build func_test_case here, like 
# func_test_case_LDADD = ../base/libbase.la libbla.la
func_test_case_LDADD = $(top_builddir)/diagnostics/libdiagnostics.la test_system/libtest_system_ts.la ../util/libutil_ts.la

name_separators_SOURCES = name_separators.t.cpp
# add additional objects required to build name_separators here, like 
# name_separators_LDADD = ../base/libbase.la libbla.la
name_separators_LDADD = $(top_builddir)/diagnostics/libdiagnostics.la test_system/libtest_system_ts.la ../util/libutil_ts.la

std_test_case_SOURCES = std_test_case.t.cpp
# add additional objects required to build std_test_case here, like 
# std_test_case_LDADD = ../base/libbase.la libbla.la
std_test_case_LDADD = $(top_builddir)/diagnostics/libdiagnostics.la test_system/libtest_system_ts.la ../util/libutil_ts.la

test_case_cstr_SOURCES = test_case_cstr.t.cpp
# add additional objects required to build test_case_cstr here, like 
# test_case_cstr_LDADD = ../base/libbase.la libbla.la
test_case_cstr_LDADD = $(top_builddir)/diagnostics/libdiagnostics.la test_system/libtest_system_ts.la ../util/libutil_ts.la

test_suite_SOURCES = test_suite.t.cpp
# add additional objects required to build test_suite here, like 
# test_suite_LDADD = ../base/libbase.la libbla.la
test_suite_LDADD = $(top_builddir)/diagnostics/libdiagnostics.la test_system/libtest_system_ts.la ../util/libutil_ts.la

include_diagnostics_unittestdir = $(includedir)/diagnostics/unittest
include_diagnostics_unittest_HEADERS = build_test_suite.hpp func_test_case.hpp name_separators.hpp namespace.hpp std_test_case.hpp stream_test_system_main.hpp test_case.hpp test_case_cstr.hpp test_data.hpp test_exception.hpp test_suite.hpp test_system_exception.hpp testing_namespaces.hpp 
TESTS = func_test_case name_separators std_test_case test_case_cstr test_suite 
