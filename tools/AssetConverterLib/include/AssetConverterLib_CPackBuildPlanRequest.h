/*
 *  AssetConverterLib: what a plan is made for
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

#ifndef ASSETCONVERTERLIB_CPACKBUILDPLANREQUEST_H
#define ASSETCONVERTERLIB_CPACKBUILDPLANREQUEST_H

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

class CIPackBuildObserver;
class CIPackBuildSourceResolver;
class CPackBuildCache;
class CPackProject;
class CPlatformProfileRegistry;

/*-------------------------------------------------------------------------*/

/** what a plan is made for */
class ASSETCONVERTERLIB_PUBLIC_CPP CPackBuildPlanRequest
{
    public:

    CPackBuildPlanRequest( void );

    /** Not owned */
    const CPackProject* GetProject( void ) const { return m_project; }
    void SetProject( const CPackProject* value ) { m_project = value; }

    /** Not owned */
    const CPlatformProfileRegistry* GetProfiles( void ) const { return m_profiles; }
    void SetProfiles( const CPlatformProfileRegistry* value ) { m_profiles = value; }

    /** Not owned */
    CIPackBuildSourceResolver* GetResolver( void ) const { return m_resolver; }
    void SetResolver( CIPackBuildSourceResolver* value ) { m_resolver = value; }

    /** Not owned, may be NULL */
    CPackBuildCache* GetCache( void ) const { return m_cache; }
    void SetCache( CPackBuildCache* value ) { m_cache = value; }

    /** Not owned, may be NULL */
    CIPackBuildObserver* GetObserver( void ) const { return m_observer; }
    void SetObserver( CIPackBuildObserver* value ) { m_observer = value; }

    const CORE::CString& GetProjectRevision( void ) const { return m_projectRevision; }
    void SetProjectRevision( const CORE::CString& value ) { m_projectRevision = value; }

    /** The folder of the project file */
    const CORE::CString& GetProjectVfsFolder( void ) const { return m_projectVfsFolder; }
    void SetProjectVfsFolder( const CORE::CString& value ) { m_projectVfsFolder = value; }

    /** Empty for all */
    const CORE::CString::StringVector& GetPacks( void ) const { return m_packs; }
    void SetPacks( const CORE::CString::StringVector& value ) { m_packs = value; }

    /** Selectors, empty for all */
    const CORE::CString::StringVector& GetVariants( void ) const { return m_variants; }
    CORE::CString::StringVector& GetVariants( void ) { return m_variants; }
    void SetVariants( const CORE::CString::StringVector& value ) { m_variants = value; }

    /** Empty for all; else the plan has these and what they need */
    const CORE::CString::StringVector& GetItems( void ) const { return m_items; }
    void SetItems( const CORE::CString::StringVector& value ) { m_items = value; }

    /** A difference with the stored workflow, digests or profiles is an error */
    bool IsLocked( void ) const { return m_locked; }
    void SetIsLocked( bool value ) { m_locked = value; }

    /** Development keys and open outputs are errors */
    bool IsRelease( void ) const { return m_release; }
    void SetIsRelease( bool value ) { m_release = value; }

    private:

    const CPackProject* m_project;
    const CPlatformProfileRegistry* m_profiles;
    CIPackBuildSourceResolver* m_resolver;
    CPackBuildCache* m_cache;
    CIPackBuildObserver* m_observer;
    CORE::CString m_projectRevision;
    CORE::CString m_projectVfsFolder;
    CORE::CString::StringVector m_packs;
    CORE::CString::StringVector m_variants;
    CORE::CString::StringVector m_items;
    bool m_locked;
    bool m_release;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETCONVERTER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETCONVERTERLIB_CPACKBUILDPLANREQUEST_H ? */
