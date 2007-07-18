
# $Id: Makefile,v 1.15 2005/09/01 19:11:42 schallha Exp $ 

# A standard Makefile for tex documents which involve several further
# files.  

# Place this file in the root directory of the document. Place the
# main tex file there. Usually, I also place the bibtex files there.

# However, everything else I copy into an include-directory.  Using
# find, tex, fig, dia, and gnuplot files are automatically found and
# considered in the build process. 

# Firstly, fig and dia files are converted into eps Files.

# Secondly, gnuplot files are converted into tex files. 

# Thirdly, the tex files in include, and results of the last two steps
# are used to build the final ps file.

# Please, only edit the variables in 'configuration' -- the rest is
# not meant for manual configuration.

################################################################################
#
# configuration
#
################################################################################

# The main tex file of the project
tex_file=main.tex
# The bibtex files of the project, e.g. ../../basext.bib
bibtex_files=

# macros file to be included in for compiliing the fig files must be
# given as path relativ to the base directory of the document
fig_macro_file=

# extra include files not in the include directory
tex_include_files=
fig_include_files=
gnuplot_include_files=
dia_include_files=

#extra source files which are neither tex, fig, dia, nor gnuplot
extra_source_files=todo.sty
#extra clean files which are not caused by tex or fig files
extra_clean_files=

include_path=include

################################################################################
#
# tex and fig from include/
#
################################################################################

tex_include_files+=$(shell find $(include_path) -name "*.tex")
fig_include_files+=$(shell find $(include_path) -name "*.fig")
gnuplot_include_files+=$(shell find $(include_path) -name "*.gnuplot")
dia_include_files+=$(shell find $(include_path) -name "*.dia")

################################################################################
#
# derived variables
#
################################################################################

fig_macro_file_absolut=$(PWD)/$(fig_macro_file)

source_files=$(tex_file)
source_files+=$(bibtex_files)

clean_files=$(tex_file:.tex=.bbl) \
            $(tex_file:.tex=.blg) \
            $(tex_file:.tex=.dvi) \
            $(tex_file:.tex=.log) \
            $(tex_file:.tex=.aux) \
            $(tex_file:.tex=.ps) \
            $(tex_file:.tex=.pdf) \
            $(tex_file:.tex=.sdx) \
            $(tex_file:.tex=.toc) \
            $(tex_file:.tex=.ilg) \
            $(tex_file:.tex=.ind) \
            $(tex_file:.tex=.idx) \
            $(tex_file:.tex=.lot) \
            $(tex_file:.tex=.lof) 

clean_files+=$(fig_include_files:.fig=.fig.tex) \
			$(fig_include_files:.fig=.fig.log) \
			$(fig_include_files:.fig=.fig.aux) \
			$(fig_include_files:.fig=.fig.dvi) \
			$(fig_include_files:.fig=.fig.eps) \
			$(fig_include_files:.fig=.fig.pstex_t) \
			$(fig_include_files:.fig=.fig.pstex) 

eps_include_files+=$(dia_include_files:.dia=.eps)
eps_include_files=$(fig_include_files:.fig=.eps)
gnuplot_tex_include_files=$(gnuplot_include_files:.gnuplot=.gnuplot.tex)

source_files+=$(eps_include_files)
source_files+=$(tex_include_files)
source_files+=$(gnuplot_tex_include_files)

aux_include_files=$(tex_include_files:.tex=.aux)

clean_files+=$(eps_include_files)
clean_files+=$(aux_include_files)
clean_files+=$(gnuplot_tex_include_files)

source_files+=$(extra_source_files)
clean_files+=$(extra_clean_files)

################################################################################
#
# rules (customize)
#
################################################################################

all: $(tex_file:.tex=.ps)

$(tex_file:.tex=.dvi): $(source_files)
ifeq ($(bibtex_files),)
	latex $(tex_file)
	latex $(tex_file)
else
	latex $(tex_file)
	bibtex $(tex_file:.tex=)
	latex $(tex_file)
	latex $(tex_file)
endif


################################################################################
#
# generic rules (do not change)
#
################################################################################

clean:
	rm -f $(clean_files)

%.pdf: %.ps
	ps2pdf $<

%.ps: %.dvi
	dvips -o $@ $<

%.eps: $.dvi
	dvips -E $< -o $@

# dia -> eps ###################################################################

%.eps: %.dia
	dia -t eps $< 

# gnuplot -> eps ###############################################################

%.gnuplot.tex: %.gnuplot
	gnuplot $< > $@

# fig -> eps ###################################################################

%.fig.pstex: %.fig
	cd $(dir $@) ; fig2dev -Lpstex $(notdir $<) > $(notdir $@)

%.fig.pstex_t: %.fig %.fig.pstex
	cd $(dir $@) ; fig2dev -Lpstex_t -p $(notdir $*.fig.pstex) $(notdir $<)  > $(notdir $@)

ifeq ($(fig_macro_file),)
%.fig.tex:
	echo "\documentclass{article}              \
              \usepackage{color}               \
              \usepackage{epsfig}              \
              \setlength{\textwidth}{100cm}    \
              \setlength{\textheight}{100cm}   \
              \begin{document}                 \
              \pagestyle{empty}                \
              \input{$(notdir $*.fig.pstex_t)} \
              \end{document}" > $@
else
%.fig.tex: 
	echo "\documentclass{article}              \
              \usepackage{color}               \
              \usepackage{epsfig}              \
              \setlength{\textwidth}{100cm}    \
              \setlength{\textheight}{100cm}   \
			  \input{$(fig_macro_file_absolut)}          \
              \begin{document}                 \
              \pagestyle{empty}                \
              \input{$(notdir $*.fig.pstex_t)} \
              \end{document}" > $@
endif

%.fig.dvi: %.fig.tex %.fig.pstex_t %.fig.pstex $(fig_macro_file_absolut)
	cd $(dir $@) ; latex $(notdir $<)
	cd $(dir $@) ; latex $(notdir $<)
	cd $(dir $@) ; rm -f $(notdir $*).fig.aux $(notdir $*).fig.log

# a copy which is not cleaned away -- on some hosts, it might be a
# problem to build the eps files. Thus we maintain backups in the CVS
# repository, too.
%.eps: %.fig.dvi %.fig.pstex
	cd $(dir $@) ; dvips -E $(notdir $<) -o $(notdir $@)
	cp $@ $@.bak
