#!/bin/sh

echo "======================================"
echo "   HIGH-SEVERITY ISSUE DETECTION"
echo "======================================"

if ! command -v cppcheck >/dev/null 2>&1
then
    echo "ERROR: Cppcheck is not installed."
    exit 1
fi

echo "Scanning C source files..."

cppcheck --enable=warning,performance,portability --error-exitcode=1 --inline-suppr --suppress=missingIncludeSystem --suppress=missingInclude --template=gcc *.c

RESULT=$?

if [ "$RESULT" -ne 0 ]
then
    echo "FAILED: Cppcheck detected issues."
    echo "Please review and fix the reported problems."
    exit 1
fi

echo "SUCCESS: No Cppcheck issues detected."
exit 0