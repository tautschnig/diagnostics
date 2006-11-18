# add further subdirectories here
SUBDIRS = . diagnostics

# just a hint for autoproject
# _SOURCES = diagnostics.am ChangeLog NEWS README

ACLOCAL_AMFLAGS = -I m4

include $(top_srcdir)/doxygen.am

AUX_DIST = $(ac_aux_dir)/config.guess $(ac_aux_dir)/config.sub $(ac_aux_dir)/install-sh $(ac_aux_dir)/ltmain.sh $(ac_aux_dir)/missing $(ac_aux_dir)/depcomp 

EXTRA_DIST = $(DX_CONFIG)

MAINTAINERCLEANFILES = Makefile.in aclocal.m4 configure config.h.in $(AUX_DIST)
# add features.h here, like 
# DISTCLEANFILES = config.h.in~ _configs.sed shared/config/features.h
DISTCLEANFILES = config.h.in~ _configs.sed diagnostics/features.h

maintainer-clean-local:
	$(RM) -rf $(DX_DOCDIR)
	-dh_clean
	rm -f config.guess config.sub build-stamp debian/substvars
				
dist-hook:
	(cd $(distdir) && mkdir -p $(ac_aux_dir))
	for file in $(AUX_DIST) $(AUX_DIST_EXTRA) ; do cp $$file $(distdir)/$$file ; done

# add the source directories here, like
# config/update_makefiles @enable_install_headers@ main/ shared/
all-local:
	config/update_makefiles @enable_install_headers@ diagnostics/

