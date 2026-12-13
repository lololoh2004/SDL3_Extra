#pragma once

#if defined(SDLE_SHARED)
#   if defined(_WIN32) || defined(__CYGWIN__)
#       if defined(SDLE_BUILD_SHARED)
#           define SDLE_API __declspec(dllexport)
#       else
#           define SDLE_API __declspec(dllimport)
#       endif
#   elif defined(__GNUC__) || defined(__clang__)
#       define SDLE_API __attribute__((__visibility__("default")))
#   else
#       define SDLE_API
#   endif
#else
#   define SDLE_API
#endif

#ifdef __cplusplus
#   define SDLE_BEGIN_DEF extern "C" {
#   define SDLE_END_DEF   }
#else
#   define SDLE_BEGIN_DEF
#   define SDLE_END_DEF
#endif
