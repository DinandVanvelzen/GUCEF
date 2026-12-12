#ifndef HALFEXPORT_H
#define HALFEXPORT_H

//
//  Copyright (c) 2008 Lucasfilm Entertainment Company Ltd.
//  All rights reserved.   Used under authorization.
//  This material contains the confidential and proprietary
//  information of Lucasfilm Entertainment Company and
//  may not be copied in whole or in part without the express
//  written permission of Lucasfilm Entertainment Company.
//  This copyright notice does not imply publication.
//

#if defined(OPENEXR_DLL)
    #if defined(HALF_EXPORTS)
    #define HALF_EXPORT __declspec(dllexport)
    #else
    #define HALF_EXPORT __declspec(dllimport)
    #endif
    #define HALF_EXPORT_CONST
#elif defined(__GNUC__) && __GNUC__ >= 4 && !defined(_WIN32)
    // GUCEF local patch: GUCEF compiles with -fvisibility=hidden, the API needs default visibility to be exported from the shared library
    #define HALF_EXPORT __attribute__((visibility("default")))
    #define HALF_EXPORT_CONST const
#else
    #define HALF_EXPORT
    #define HALF_EXPORT_CONST const
#endif

#endif // #ifndef HALFEXPORT_H

