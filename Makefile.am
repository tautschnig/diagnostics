
SUBDIRS = diagnostics 

ACLOCAL_AMFLAGS = -I m4

include $(top_srcdir)/doxygen.am

AUX_DIST = $(ac_aux_dir)/config.guess $(ac_aux_dir)/config.sub \
						$(ac_aux_dir)/install-sh $(ac_aux_dir)/ltmain.sh \
						$(ac_aux_dir)/missing $(ac_aux_dir)/depcomp \
						$(ac_aux_dir)/mkinstalldirs

MAINTAINERCLEANFILES = Makefile.in aclocal.m4 configure config.h.in \
												$(AUX_DIST)
DISTCLEANFILES = config.h.in~

## Extra files which should be included in the distribution.
EXTRA_DIST = license.txt $(DX_CONFIG)

maintainer-clean-local:
	$(RM) -r $(DX_DOCDIR)
	-dh_clean
	rm -f config.guess config.sub absolver.1 build-stamp debian/substvars
				
dist-hook:
	(cd $(distdir) && mkdir -p $(ac_aux_dir))
	for file in $(AUX_DIST) $(AUX_DIST_EXTRA) ; do \
		cp $$file $(distdir)/$$file ; \
	done

