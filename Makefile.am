include $(top_srcdir)/model.am

# add further subdirectories here
SUBDIRS = . diagnostics

# just a hint for autoproject
# _SOURCES = model.am ChangeLog NEWS README

ACLOCAL_AMFLAGS = -I m4

include $(top_srcdir)/doxygen.am

AUX_DIST = $(ac_aux_dir)/config.guess $(ac_aux_dir)/config.sub $(ac_aux_dir)/install-sh $(ac_aux_dir)/ltmain.sh $(ac_aux_dir)/missing $(ac_aux_dir)/depcomp m4/libtool.m4 m4/ltoptions.m4 m4/ltsugar.m4 m4/ltversion.m4 m4/lt~obsolete.m4 m4/ltdl.m4 m4/argz.m4

EXTRA_DIST = $(DX_CONFIG) debian test/test.dat config/runtest.sh

MAINTAINERCLEANFILES += aclocal.m4 configure config.h.in $(AUX_DIST)
# add features.h here, like 
# DISTCLEANFILES = config.h.in~ _configs.sed shared/config/features.h
DISTCLEANFILES = config.h.in~ _configs.sed diagnostics/features.hpp \
	test/blub.dat test/file_test_data_source.testfile test/file_test_data_source.testfile2 \
	test/diagnostic.log test/file_logger.log test/result.log test/result_log_file

maintainer-clean-local:
	$(RM) -rf $(DX_DOCDIR)
	$(RM) -rf build/audit/* build/debug/*
	-dh_clean
	rm -f config.guess config.sub build-stamp debian/substvars
				
dist-hook:
	(cd $(distdir) && mkdir -p $(ac_aux_dir))
	for file in $(AUX_DIST) $(AUX_DIST_EXTRA) ; do cp $$file $(distdir)/$$file ; done
	rm -rf `find $(distdir)/debian -name .svn`
	rm -f $(distdir)/diagnostics/features.hpp

# add the source directories here, like
# $(top_srcdir)/config/update-makefiles @enable_install_headers@ @disable_update_makefiles@ main/ shared/
all-local:
	if test -f $(top_srcdir)/config/update-makefiles ; then \
		$(top_srcdir)/config/update-makefiles @enable_install_headers@ @disable_update_makefiles@ diagnostics/ ; fi

