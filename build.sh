#! /bin/sh

rm -rf hwm; ${CC:-gcc} -lX11 hwm.c -o hwm
