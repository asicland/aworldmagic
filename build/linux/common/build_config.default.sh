#!/bin/csh
# Default C shell configuration for Linux build hosts.
# Uses /home/awmroot toolchains when present; otherwise keeps system PATH/compiler.

set AWM_LOCAL = /home/awmroot/bin/local
set AWM_GCC = ${AWM_LOCAL}/gcc-11
set AWM_QT = ${AWM_LOCAL}/QT/6.9.3/release

if ( -d ${AWM_LOCAL}/bin ) then
    setenv PATH ${AWM_LOCAL}/bin:${AWM_LOCAL}/include:$PATH
endif

if ( -d ${AWM_GCC}/bin ) then
    setenv PATH ${AWM_GCC}/bin:$PATH
    setenv CC  ${AWM_GCC}/bin/gcc
    setenv CXX ${AWM_GCC}/bin/g++
    if ( $?LD_LIBRARY_PATH ) then
        setenv LD_LIBRARY_PATH ${AWM_GCC}/lib64:${AWM_GCC}/lib:${LD_LIBRARY_PATH}
    else
        setenv LD_LIBRARY_PATH ${AWM_GCC}/lib64:${AWM_GCC}/lib
    endif
    setenv LDFLAGS "-Wl,-rpath,${AWM_GCC}/lib64"
endif

if ( -d ${AWM_QT}/lib ) then
    if ( $?LD_LIBRARY_PATH ) then
        setenv LD_LIBRARY_PATH ${AWM_QT}/lib:${LD_LIBRARY_PATH}
    else
        setenv LD_LIBRARY_PATH ${AWM_QT}/lib
    endif
    setenv AWM_QT_PREFIX ${AWM_QT}
endif

if ( -d ${AWM_LOCAL}/lib ) then
    if ( $?LD_LIBRARY_PATH ) then
        setenv LD_LIBRARY_PATH ${AWM_LOCAL}/lib64:${AWM_LOCAL}/lib:${LD_LIBRARY_PATH}
    else
        setenv LD_LIBRARY_PATH ${AWM_LOCAL}/lib64:${AWM_LOCAL}/lib
    endif
endif

if ( -d ${AWM_LOCAL}/lib64/pkgconfig ) then
    if ( $?PKG_CONFIG_PATH ) then
        setenv PKG_CONFIG_PATH ${AWM_LOCAL}/lib64/pkgconfig:${AWM_LOCAL}/lib/pkgconfig:${AWM_LOCAL}/share/pkgconfig:${PKG_CONFIG_PATH}
    else
        setenv PKG_CONFIG_PATH ${AWM_LOCAL}/lib64/pkgconfig:${AWM_LOCAL}/lib/pkgconfig:${AWM_LOCAL}/share/pkgconfig
    endif
endif

setenv CXXFLAGS "-std=c++20"
