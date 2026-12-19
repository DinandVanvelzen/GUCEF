/*
 *  AssetWorkbenchLib: the resource locations and material scripts of a backend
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

#ifndef ASSETWORKBENCHLIB_CISTAGERESOURCELOCATIONS_H
#define ASSETWORKBENCHLIB_CISTAGERESOURCELOCATIONS_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef GUCEF_CORE_CDYNAMICBUFFER_H
#include "CDynamicBuffer.h"
#define GUCEF_CORE_CDYNAMICBUFFER_H
#endif /* GUCEF_CORE_CDYNAMICBUFFER_H ? */

#ifndef ASSETWORKBENCHLIB_MACROS_H
#include "AssetWorkbenchLib_macros.h"
#define ASSETWORKBENCHLIB_MACROS_H
#endif /* ASSETWORKBENCHLIB_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETWORKBENCH {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/** The places a backend finds resources in, and the material scripts it reads (from the engine part of CAssetMounter and the material helpers of COgreStageParticlePreview) */
class ASSETWORKBENCHLIB_PUBLIC_CPP CIStageResourceLocations
{
    public:

    virtual ~CIStageResourceLocations();

    /** Whether the engine is up and can hold resource groups; without it every other call does nothing and answers no */
    virtual bool IsAvailable( void ) const = 0;

    /**
     *  A folder of the VFS as a place of a resource group, with the names of the resources relative to it; the group is made when it
     *  does not exist. A place that the group has already is not added again; true when the group has the place afterwards
     */
    virtual bool AddLocation( const CORE::CString& group, const CORE::CString& vfsPath, bool recursive ) = 0;

    /** The VFS folder 'cookedArea' in the group with only the files below 'packFolder' listed, found by their paths relative to 'cookedArea' */
    virtual bool AddScopedLocation( const CORE::CString& group, const CORE::CString& cookedArea, const CORE::CString& packFolder ) = 0;

    /** Drops the group with its places and what was made of it; nothing happens for a group that does not exist */
    virtual void RemoveGroup( const CORE::CString& group ) = 0;

    virtual bool GroupExists( const CORE::CString& group ) const = 0;

    virtual bool InitialiseGroup( const CORE::CString& group ) = 0;

    virtual bool Exists( const CORE::CString& group, const CORE::CString& name ) const = 0;

    virtual void List( const CORE::CString& group, const CORE::CString& pattern, CORE::CString::StringVector& names ) const = 0;

    virtual bool Open( const CORE::CString& group, const CORE::CString& name, CORE::CDynamicBuffer& content ) const = 0;

    /**
     *  Makes the places that read the VFS folders at and below a path, and the folders that hold it, list their files again at their
     *  next query: what was written or transferred to a folder that was listed before is not in the listing otherwise. The number of
     *  places that were told
     */
    virtual UInt32 InvalidateListings( const CORE::CString& vfsPath ) = 0;

    /** Reads the material scripts of the folder of a file of a group, each file once per group; the number of scripts of the folder */
    virtual UInt32 LoadMaterialScriptsNear( const CORE::CString& group, const CORE::CString& fileName ) = 0;

    /** Reads the material scripts among cooked files (VFS paths) by their names below the root of the group, each file once per group; the number of scripts */
    virtual UInt32 LoadCookedMaterialScripts( const CORE::CString& group, const CORE::CString& resourceRoot, const CORE::CString::StringVector& files ) = 0;

    protected:

    CIStageResourceLocations( void );

    private:

    CIStageResourceLocations( const CIStageResourceLocations& src );
    CIStageResourceLocations& operator=( const CIStageResourceLocations& src );
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETWORKBENCH */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETWORKBENCHLIB_CISTAGERESOURCELOCATIONS_H ? */
