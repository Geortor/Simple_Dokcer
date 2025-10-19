#!/bin/bash

service nginx start
gcc hello.c -lfcgi
spawn-fcgi -p 8080 ./a.out
