#pragma once
// Version de compilacion inyectada por platforms/psp/Makefile y build_pc.bat desde VERSION + git.

#ifndef CUPHEAD_VERSION_STR
#define CUPHEAD_VERSION_STR "0.2.0-dev"
#endif

#ifndef CUPHEAD_GIT_SHA
#define CUPHEAD_GIT_SHA "dev"
#endif

#if defined(__PSP__)
#ifdef CUPHEAD_PSP_DEV
#define CUPHEAD_EDITION_STR "PSP-Dev"
#else
#define CUPHEAD_EDITION_STR "PSP"
#endif
#else
#define CUPHEAD_EDITION_STR "PC"
#endif

#define CUPHEAD_BUILD_LABEL "v" CUPHEAD_VERSION_STR " (" CUPHEAD_GIT_SHA ") " CUPHEAD_EDITION_STR
