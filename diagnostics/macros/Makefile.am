# This Makefile.am is maintained by config/update_makefiles, modifications may
# get lost. You need only change and maintain the "SUBDIRS =" line and possibly
# some LDADD for test cases, as directed by comments in case a test case is
# detected.
include $(top_srcdir)/model.am

# Add all desired subdirectories here, like
# SUBDIRS = dir1 dir2 dirX
SUBDIRS =

pkginclude_HEADERS = assert_annotation.hpp block_annotation.hpp check_annotation.hpp exceptionless_block_annotation.hpp invariance_annotation.hpp relation_modifier.hpp test_front_end.hpp throwing_block_annotation.hpp 
check_PROGRAMS = assert_annotation block_annotation check_annotation exceptionless_block_annotation invariance_annotation relation_modifier test_front_end throwing_block_annotation 
assert_annotation_SOURCES = assert_annotation.t.cpp
# add additional objects required to build assert_annotation here, like 
# assert_annotation_LDADD = ../base/libbase.la libbla.la
assert_annotation_LDADD = $(top_builddir)/diagnostics/libdiagnostics.la ../unittest/test_system/libtest_system_ts.la ../util/libutil_ts.la

block_annotation_SOURCES = block_annotation.t.cpp
# add additional objects required to build block_annotation here, like 
# block_annotation_LDADD = ../base/libbase.la libbla.la
block_annotation_LDADD = $(top_builddir)/diagnostics/libdiagnostics.la ../unittest/test_system/libtest_system_ts.la ../util/libutil_ts.la

check_annotation_SOURCES = check_annotation.t.cpp
# add additional objects required to build check_annotation here, like 
# check_annotation_LDADD = ../base/libbase.la libbla.la
check_annotation_LDADD = $(top_builddir)/diagnostics/libdiagnostics.la ../unittest/test_system/libtest_system_ts.la ../util/libutil_ts.la

exceptionless_block_annotation_SOURCES = exceptionless_block_annotation.t.cpp
# add additional objects required to build exceptionless_block_annotation here, like 
# exceptionless_block_annotation_LDADD = ../base/libbase.la libbla.la
exceptionless_block_annotation_LDADD = $(top_builddir)/diagnostics/libdiagnostics.la ../unittest/test_system/libtest_system_ts.la ../util/libutil_ts.la

invariance_annotation_SOURCES = invariance_annotation.t.cpp
# add additional objects required to build invariance_annotation here, like 
# invariance_annotation_LDADD = ../base/libbase.la libbla.la
invariance_annotation_LDADD = $(top_builddir)/diagnostics/libdiagnostics.la ../unittest/test_system/libtest_system_ts.la ../util/libutil_ts.la

relation_modifier_SOURCES = relation_modifier.t.cpp
# add additional objects required to build relation_modifier here, like 
# relation_modifier_LDADD = ../base/libbase.la libbla.la
relation_modifier_LDADD = $(top_builddir)/diagnostics/libdiagnostics.la ../unittest/test_system/libtest_system_ts.la ../util/libutil_ts.la

test_front_end_SOURCES = test_front_end.t.cpp
# add additional objects required to build test_front_end here, like 
# test_front_end_LDADD = ../base/libbase.la libbla.la
test_front_end_LDADD = $(top_builddir)/diagnostics/libdiagnostics.la ../unittest/test_system/libtest_system_ts.la ../util/libutil_ts.la

throwing_block_annotation_SOURCES = throwing_block_annotation.t.cpp
# add additional objects required to build throwing_block_annotation here, like 
# throwing_block_annotation_LDADD = ../base/libbase.la libbla.la
throwing_block_annotation_LDADD = $(top_builddir)/diagnostics/libdiagnostics.la ../unittest/test_system/libtest_system_ts.la ../util/libutil_ts.la

include_diagnostics_macrosdir = $(includedir)/diagnostics/macros
include_diagnostics_macros_HEADERS = assert_annotation.hpp block_annotation.hpp check_annotation.hpp exceptionless_block_annotation.hpp invariance_annotation.hpp relation_modifier.hpp test_front_end.hpp throwing_block_annotation.hpp 
TESTS = assert_annotation block_annotation check_annotation exceptionless_block_annotation invariance_annotation relation_modifier test_front_end throwing_block_annotation 
