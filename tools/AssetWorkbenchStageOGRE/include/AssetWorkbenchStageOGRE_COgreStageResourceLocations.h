/*
 *  AssetWorkbenchStageOGRE: the resource groups and the material scripts of the Ogre 1.x stage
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

#ifndef ASSETWORKBENCHSTAGEOGRE_COGRESTAGERESOURCELOCATIONS_H
#define ASSETWORKBENCHSTAGEOGRE_COGRESTAGERESOURCELOCATIONS_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef ASSETWORKBENCHLIB_CISTAGERESOURCELOCATIONS_H
#include "AssetWorkbenchLib_CIStageResourceLocations.h"
#define ASSETWORKBENCHLIB_CISTAGERESOURCELOCATIONS_H
#endif /* ASSETWORKBENCHLIB_CISTAGERESOURCELOCATIONS_H ? */

#ifndef ASSETWORKBENCHSTAGEOGRE_MACROS_H
#include "AssetWorkbenchStageOGRE_macros.h"
#define ASSETWORKBENCHSTAGEOGRE_MACROS_H
#endif /* ASSETWORKBENCHSTAGEOGRE_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETWORKBENCHSTAGEOGRE {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  The resource groups of the Ogre 1.x ResourceGroupManager over the VFS: a place is a VFS folder read through the GucefVFS
 *  archive type of the Ogre plugin, a scoped place lists only the files below a folder (COgreVfsArchive::MakeScopedName()), and a
 *  group made here is not in the global resource pool. The class holds no state of its own besides the material scripts that were
 *  parsed (kept per process, as Ogre keeps the materials), so every instance gives the same answers.
 *
 *  Material scripts (.material) are parsed by the Ogre material manager, each file once per group; a script that was parsed is
 *  parsed again only when its materials are gone (a group that was made again has none of them).
 */
class ASSETWORKBENCHSTAGEOGRE_PUBLIC_CPP COgreStageResourceLocations : public ASSETWORKBENCH::CIStageResourceLocations
{
    public:

    COgreStageResourceLocations( void );

    virtual ~COgreStageResourceLocations() GUCEF_VIRTUAL_OVERRIDE;

    /** An instance for the callers that have no stage backend to ask for its resource locations */
    static COgreStageResourceLocations& GetDefault( void );

    /**
     *  Parses one material script of a group unless that was done already; false with an error in the log when Ogre refuses the
     *  script. Used by the particle script helpers, which parse the scripts next to a particle script as well
     */
    static bool ParseMaterialScriptOnce( const CORE::CString& group, const CORE::CString& fileName );

    virtual bool IsAvailable( void ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual bool AddLocation( const CORE::CString& group, const CORE::CString& vfsPath, bool recursive ) GUCEF_VIRTUAL_OVERRIDE;

    virtual bool AddScopedLocation( const CORE::CString& group, const CORE::CString& cookedArea, const CORE::CString& packFolder ) GUCEF_VIRTUAL_OVERRIDE;

    virtual void RemoveGroup( const CORE::CString& group ) GUCEF_VIRTUAL_OVERRIDE;

    virtual bool GroupExists( const CORE::CString& group ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual bool InitialiseGroup( const CORE::CString& group ) GUCEF_VIRTUAL_OVERRIDE;

    virtual bool Exists( const CORE::CString& group, const CORE::CString& name ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual void List( const CORE::CString& group, const CORE::CString& pattern, CORE::CString::StringVector& names ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual bool Open( const CORE::CString& group, const CORE::CString& name, CORE::CDynamicBuffer& content ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual UInt32 InvalidateListings( const CORE::CString& vfsPath ) GUCEF_VIRTUAL_OVERRIDE;

    virtual UInt32 LoadMaterialScriptsNear( const CORE::CString& group, const CORE::CString& fileName ) GUCEF_VIRTUAL_OVERRIDE;

    virtual UInt32 LoadCookedMaterialScripts( const CORE::CString& group, const CORE::CString& resourceRoot, const CORE::CString::StringVector& files ) GUCEF_VIRTUAL_OVERRIDE;

    private:

    COgreStageResourceLocations( const COgreStageResourceLocations& src );
    COgreStageResourceLocations& operator=( const COgreStageResourceLocations& src );
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETWORKBENCHSTAGEOGRE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETWORKBENCHSTAGEOGRE_COGRESTAGERESOURCELOCATIONS_H ? */
