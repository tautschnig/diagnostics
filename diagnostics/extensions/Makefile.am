# This Makefile.am is maintained by config/update_makefiles, modifications may
# get lost. You need only change and maintain the "SUBDIRS =" line and possibly
# some LDADD for test cases, as directed by comments in case a test case is
# detected.
include $(top_srcdir)/model.am

# Add all desired subdirectories here, like
# SUBDIRS = dir1 dir2 dirX
SUBDIRS = instrumentation memory

if STACKTRACE
SUBDIRS += stacktrace
endif

include_diagnostics_extensionsdir = $(includedir)/diagnostics/extensions
