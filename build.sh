#!/bin/bash
set -eo pipefail

BUILD_ARGS="-O3 --std=c++20 -pedantic -Wall -Wextra"

mkdir -p bin

if [ $# -ge 1 ]; then # Single file
	run_after=false
	file=$1
	if [ $file = "run" ]; then
		file=$2
		run_after=true
	fi

	filename="${file%.*}"
	g++ ${filename}.cpp $BUILD_ARGS -o bin/${filename}

	if [ $run_after = true ]; then
		./bin/${filename}
	fi

else # build everything
	for file in *.cpp; do
		filename="${file%.*}"
		g++ ${filename}.cpp $BUILD_ARGS -o bin/${filename}
	done
fi
