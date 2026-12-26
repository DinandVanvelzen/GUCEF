/*
 *  AssetConverterLib: the options of a build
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

#ifndef ASSETCONVERTERLIB_CPACKBUILDRUNOPTIONS_H
#define ASSETCONVERTERLIB_CPACKBUILDRUNOPTIONS_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef ASSETCONVERTERLIB_MACROS_H
#include "AssetConverterLib_macros.h"
#define ASSETCONVERTERLIB_MACROS_H
#endif /* ASSETCONVERTERLIB_MACROS_H ? */

#ifndef ASSETCONVERTERLIB_ETYPES_H
#include "AssetConverterLib_ETypes.h"
#define ASSETCONVERTERLIB_ETYPES_H
#endif /* ASSETCONVERTERLIB_ETYPES_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETCONVERTER {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/** the options of a build */
class ASSETCONVERTERLIB_PUBLIC_CPP CPackBuildRunOptions
{
    public:

    CPackBuildRunOptions( void );

    const CORE::CString& GetOutputVfsFolder( void ) const { return m_outputVfsFolder; }
    void SetOutputVfsFolder( const CORE::CString& value ) { m_outputVfsFolder = value; }

    /** 0 takes those of the pool */
    UInt32 GetMaxThreads( void ) const { return m_maxThreads; }
    void SetMaxThreads( UInt32 value ) { m_maxThreads = value; }

    const CORE::CString& GetThreadPoolName( void ) const { return m_threadPoolName; }
    void SetThreadPoolName( const CORE::CString& value ) { m_threadPoolName = value; }

    bool WritesRecord( void ) const { return m_writeRecord; }
    void SetWritesRecord( bool value ) { m_writeRecord = value; }

    /** Ids of steps of the plan: their results are made, and no output. Empty for the outputs */
    const CORE::CString::StringVector& GetSteps( void ) const { return m_steps; }
    void SetSteps( const CORE::CString::StringVector& value ) { m_steps = value; }

    private:

    CORE::CString m_outputVfsFolder;
    UInt32 m_maxThreads;
    CORE::CString m_threadPoolName;
    bool m_writeRecord;
    CORE::CString::StringVector m_steps;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETCONVERTER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETCONVERTERLIB_CPACKBUILDRUNOPTIONS_H ? */
