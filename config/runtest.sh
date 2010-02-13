#!/bin/sh

top_srcdir=$1
DIAGNOSTICSLEVEL=$2
t=$3

mkdir -p $top_srcdir/test
check_path="`pwd`"
cd $top_srcdir
$check_path/$t run "/*" $DIAGNOSTICSLEVEL
exit $?

