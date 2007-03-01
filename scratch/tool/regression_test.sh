#!/bin/bash

if [ $# -eq 0 ]; then
	cat << EOF
You need to provide the level of the tests you want to run:
regression_test.sh [audit|debug|binary]
EOF
	exit
else
	if [ "x$1" != "xaudit" -a "x$1" != "xdebug" -a "x$1" != "xbinary" ]; then
		echo "The level you provided is invalid"
		exit
	else
		level=$1
		case "x$level" in
			xaudit)		level_i=2;;
			xdebug)		level_i=1;;
			xbinary)	level_i=0;;
			*)		exit
		esac
	fi
fi

if [ ! -d "build/$level" ]; then
	echo "Directory 'build/$level' not found."
	exit
fi

if [ "$(find build/$level -name '*_t')" == "" ]; then
	echo "No tests found at level '$level'"
	exit
fi	

if [ -f "test/result.log" ]; then
	echo "Logfile 'test/result.log' exists. Should I remove it before running the tests?"
	while [ "$answer" != "y" -a "$answer" != 'n' ]; do
		read answer
		case "$answer" in
			[yY][eE][sS])   answer=y;;
			[nN][oO])       answer=n;;
			[yY])           answer=y;;
			[nN])           answer=n;;
			*)              echo "y[es] or n[o] required!"
		esac
        done
	if [ "$answer" == "y" ]; then
		rm "test/result.log"
	fi
fi

find build/$level -name "*_t" -exec {} run "/*" 2 \;

grep '\(^   in test application\)\|SUCCESS' test/result.log | sed 's,   i,I,'
