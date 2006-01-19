include $(top_srcdir)/diagnostics.am

TESTS = \
block_annotation.t \
assert_annotation.t \
check_annotation.t \
exceptionless_block_annotation.t \
invariance_annotation.t \
relation_modifier.t \
test_front_end.t \
throwing_block_annotation.t

check_PROGRAMS = \
block_annotation.t \
assert_annotation.t \
check_annotation.t \
exceptionless_block_annotation.t \
invariance_annotation.t \
relation_modifier.t \
test_front_end.t \
throwing_block_annotation.t

block_annotation_t_SOURCES = block_annotation.t.cpp
block_annotation_t_LDADD = $(top_srcdir)/diagnostics/libdiagnostics_ts.la
assert_annotation_t_SOURCES = assert_annotation.t.cpp
assert_annotation_t_LDADD = $(top_srcdir)/diagnostics/libdiagnostics_ts.la
check_annotation_t_SOURCES = check_annotation.t.cpp
check_annotation_t_LDADD = $(top_srcdir)/diagnostics/libdiagnostics_ts.la
exceptionless_block_annotation_t_SOURCES = exceptionless_block_annotation.t.cpp
exceptionless_block_annotation_t_LDADD = $(top_srcdir)/diagnostics/libdiagnostics_ts.la
invariance_annotation_t_SOURCES = invariance_annotation.t.cpp
invariance_annotation_t_LDADD = $(top_srcdir)/diagnostics/libdiagnostics_ts.la
relation_modifier_t_SOURCES = relation_modifier.t.cpp
relation_modifier_t_LDADD = $(top_srcdir)/diagnostics/libdiagnostics_ts.la
test_front_end_t_SOURCES = test_front_end.t.cpp
test_front_end_t_LDADD = $(top_srcdir)/diagnostics/libdiagnostics_ts.la
throwing_block_annotation_t_SOURCES = throwing_block_annotation.t.cpp
throwing_block_annotation_t_LDADD = $(top_srcdir)/diagnostics/libdiagnostics_ts.la

pkginclude_macrosdir = $(pkgincludedir)/macros
pkginclude_macros_HEADERS = \
assert_annotation.hpp \
block_annotation.hpp \
check_annotation.hpp \
exceptionless_block_annotation.hpp \
invariance_annotation.hpp \
relation_modifier.hpp \
test_front_end.hpp \
throwing_block_annotation.hpp

