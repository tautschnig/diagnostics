include $(top_srcdir)/diagnostics.am

noinst_LTLIBRARIES = libutil.la
libutil_la_SOURCES = \
diff.cpp \
diff_generator.cpp \
diff_generator.hpp \
diff.hpp \
from_string.hpp \
marshaling.cpp \
marshaling.hpp \
preprocessor.hpp \
to_string.hpp

noinst_LTLIBRARIES += libutil_ts.la
libutil_ts_la_SOURCES = \
blind_test_run_result.ts.cpp \
dummy_logger.ts.cpp \
dummy_test_case.ts.cpp \
dummy_test_data_source.ts.cpp \
dummy_test_data.ts.cpp \
dummy_test_suite_traversal.ts.cpp \
dump_test_suite.ts.cpp \
record_vectors.ts.cpp \
test_suites.ts.cpp

pkginclude_utildir = $(pkgincludedir)/util
pkginclude_util_HEADERS = \
diff_generator.hpp \
diff.hpp \
from_string.hpp \
marshaling.hpp \
preprocessor.hpp \
to_string.hpp

