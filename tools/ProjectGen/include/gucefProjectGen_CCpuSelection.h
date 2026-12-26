/*
 *  ProjectGen: GUCEF module providing the business logic to generate module/project files
 *
 *  Copyright (C) 1998 - 2026.  Dinand Vanvelzen
 *
 *  Licensed under the Apache License, Version 2.0 (the "License");
 *  you may not use this file except in compliance with the License.
 *  You may obtain a copy of the License at
 *
 *    http://www.apache.org/licenses/LICENSE-2.0
 *
 *  Unless required by applicable law or agreed to in writing, software
 *  distributed under the License is distributed on an "AS IS" BASIS,
 *  WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 *  See the License for the specific language governing permissions and
 *  limitations under the License.
 */

#ifndef GUCEF_PROJECTGEN_CCPUSELECTION_H
#define GUCEF_PROJECTGEN_CCPUSELECTION_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef GUCEF_PROJECTGEN_MACROS_H
#include "gucefProjectGen_macros.h"
#define GUCEF_PROJECTGEN_MACROS_H
#endif /* GUCEF_PROJECTGEN_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace PROJECTGEN {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  The CPU architectures something is for: either a list of architectures, or every architecture except those of a list.
 *  The CPU a build is for is only known to the build, so the selection ends up in the generated build files.
 *
 *  The names are those of the GUCEF_CPU_ARCHITECTURE_ defines of gucef_platform.h in lowercase, plus "mips" and "mips64".
 *  As text a selection is a list separated by ';', where '!' in front of every name gives all architectures except the
 *  named ones: "mips;mips64" or "!x86;!amd64". "all" (or no text) is every architecture, "none" is no architecture.
 */
class GUCEF_PROJECTGEN_PUBLIC_CPP CCpuSelection
{
    public:

    static const CORE::CString Arm;
    static const CORE::CString Arm64;
    static const CORE::CString X86;
    static const CORE::CString Amd64;
    static const CORE::CString ATmega328P;
    static const CORE::CString ATmega2560;
    static const CORE::CString ATmega4809;
    static const CORE::CString Wasm;
    static const CORE::CString Mips;
    static const CORE::CString Mips64;

    static bool IsKnownCpuName( const CORE::CString& cpuName );

    /** Selects every CPU architecture */
    CCpuSelection( void );

    CCpuSelection( const CCpuSelection& src );

    ~CCpuSelection();

    CCpuSelection& operator=( const CCpuSelection& src );

    bool operator==( const CCpuSelection& other ) const;

    bool operator!=( const CCpuSelection& other ) const;

    /** An order without a meaning of its own, for use as the key of a container */
    bool operator<( const CCpuSelection& other ) const;

    /**
     *  Sets the selection to what the text describes.
     *  Fails, leaving the selection as it was, on an unknown name and on a mixture of names with and without '!'
     */
    bool FromString( const CORE::CString& text );

    CORE::CString ToString( void ) const;

    bool IsEveryCpu( void ) const;

    bool IsNoCpu( void ) const;

    /** Whether the selection is every CPU architecture except the listed ones, instead of the listed ones only */
    bool IsAllExceptListed( void ) const;

    const CORE::CString::StringSet& GetListedCpuNames( void ) const;

    /** Adds the CPU architectures of the other selection to this one */
    void Add( const CCpuSelection& other );

    /** Takes the CPU architectures of the other selection out of this one */
    void Remove( const CCpuSelection& other );

    private:

    CORE::CString::StringSet m_listedCpuNames;
    bool m_allExceptListed;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace PROJECTGEN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_PROJECTGEN_CCPUSELECTION_H ? */
