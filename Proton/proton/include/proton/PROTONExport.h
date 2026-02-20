#pragma once

/*
 * Proton Engine
 * Author: htcdevk0 (Horizon)
 * Repository: https://github.com/htcdevk0/horizon
 * License: MIT (see LICENSE file for details)
 */

#if defined(_WIN32) || defined(__CYGWIN__)
  #ifdef PROTON_BUILD_DLL
    #define PROTON_API __declspec(dllexport)
  #else
    #define PROTON_API __declspec(dllimport)
  #endif
#else
  #define PROTON_API
#endif
