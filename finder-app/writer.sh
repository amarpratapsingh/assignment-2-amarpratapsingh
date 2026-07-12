#!/bin/sh

if [ $# -lt 2 ]; then
    echo "Error: Two arguments required: <writefile> <writestr>"
    exit 1
fi

writefile=$1
writestr=$2
dirpath=$(dirname "$writefile")

mkdir -p "$dirpath"
echo "$writestr" > "$writefile"

if [ $? -ne 0 ]; then
    echo "Error: File could not be created at '$writefile'"
    exit 1
fi

exit 0
