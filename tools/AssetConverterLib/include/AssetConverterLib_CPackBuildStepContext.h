/*
 *  AssetConverterLib: what an executor of steps works with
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

#ifndef ASSETCONVERTERLIB_CPACKBUILDSTEPCONTEXT_H
#define ASSETCONVERTERLIB_CPACKBUILDSTEPCONTEXT_H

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

#ifndef ASSETCONVERTERLIB_CPACKBUILDSTEPRESULT_H
#include "AssetConverterLib_CPackBuildStepResult.h"
#define ASSETCONVERTERLIB_CPACKBUILDSTEPRESULT_H
#endif /* ASSETCONVERTERLIB_CPACKBUILDSTEPRESULT_H ? */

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

class CIPackBuildObserver;
class CIPackBuildSourceResolver;
class CPackBuildPathMap;
class CPackBuildStep;
class CPackProject;
class CPackProjectItem;
class CPlatformProfile;

/*-------------------------------------------------------------------------*/

/**
 *  What an executor gets: the step, the VFS paths of its inputs, the folder it writes to and the resolved profile. An
 *  executor writes below the output folder only.
 */
class ASSETCONVERTERLIB_PUBLIC_CPP CPackBuildStepContext
{
    public:

    CPackBuildStepContext( void );

    /** Not owned */
    const CPackBuildStep* GetStep( void ) const { return m_step; }
    void SetStep( const CPackBuildStep* value ) { m_step = value; }

    /** Not owned, NULL for a step without one */
    const CPackProjectItem* GetItem( void ) const { return m_item; }
    void SetItem( const CPackProjectItem* value ) { m_item = value; }

    /** Not owned, resolved */
    const CPlatformProfile* GetProfile( void ) const { return m_profile; }
    void SetProfile( const CPlatformProfile* value ) { m_profile = value; }

    /** Not owned, of the variant; for rewrite steps */
    const CPackBuildPathMap* GetPathMap( void ) const { return m_pathMap; }
    void SetPathMap( const CPackBuildPathMap* value ) { m_pathMap = value; }

    /** Not owned, a snapshot */
    const CPackProject* GetProject( void ) const { return m_project; }
    void SetProject( const CPackProject* value ) { m_project = value; }

    /** Not owned */
    CIPackBuildSourceResolver* GetResolver( void ) const { return m_resolver; }
    void SetResolver( CIPackBuildSourceResolver* value ) { m_resolver = value; }

    /** "<target>/<variant>" of one variant that uses the step */
    const CORE::CString& GetVariant( void ) const { return m_variant; }
    void SetVariant( const CORE::CString& value ) { m_variant = value; }

    /** VFS paths in the order of the inputs */
    const CORE::CString::StringVector& GetInputPaths( void ) const { return m_inputPaths; }
    CORE::CString::StringVector& GetInputPaths( void ) { return m_inputPaths; }

    /** Of each input step the folder of its result; empty while it is not made */
    const CORE::CString::StringVector& GetInputFolders( void ) const { return m_inputFolders; }
    CORE::CString::StringVector& GetInputFolders( void ) { return m_inputFolders; }

    /** Of each input step its result */
    const TPackBuildStepResultVector& GetInputResults( void ) const { return m_inputResults; }
    TPackBuildStepResultVector& GetInputResults( void ) { return m_inputResults; }

    const CORE::CString& GetOutputVfsFolder( void ) const { return m_outputVfsFolder; }
    void SetOutputVfsFolder( const CORE::CString& value ) { m_outputVfsFolder = value; }

    const CORE::CString::StringVector& GetMountPaths( void ) const { return m_mountPaths; }

    /** Not owned, may be NULL */
    CIPackBuildObserver* GetObserver( void ) const { return m_observer; }
    void SetObserver( CIPackBuildObserver* value ) { m_observer = value; }

    UInt32 GetMaxThreads( void ) const { return m_maxThreads; }
    void SetMaxThreads( UInt32 value ) { m_maxThreads = value; }

    private:

    const CPackBuildStep* m_step;
    const CPackProjectItem* m_item;
    const CPlatformProfile* m_profile;
    const CPackBuildPathMap* m_pathMap;
    const CPackProject* m_project;
    CIPackBuildSourceResolver* m_resolver;
    CORE::CString m_variant;
    CORE::CString::StringVector m_inputPaths;
    CORE::CString::StringVector m_inputFolders;
    TPackBuildStepResultVector m_inputResults;
    CORE::CString m_outputVfsFolder;
    CORE::CString::StringVector m_mountPaths;
    CIPackBuildObserver* m_observer;
    UInt32 m_maxThreads;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETCONVERTER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETCONVERTERLIB_CPACKBUILDSTEPCONTEXT_H ? */
