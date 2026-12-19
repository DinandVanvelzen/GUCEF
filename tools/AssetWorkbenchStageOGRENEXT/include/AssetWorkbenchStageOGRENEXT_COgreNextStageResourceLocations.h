/*
 *  AssetWorkbenchStageOGRENEXT: the resource locations of the cook target "ogrenext"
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

#ifndef ASSETWORKBENCHSTAGEOGRENEXT_COGRENEXTSTAGERESOURCELOCATIONS_H
#define ASSETWORKBENCHSTAGEOGRENEXT_COGRENEXTSTAGERESOURCELOCATIONS_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef ASSETWORKBENCHLIB_CISTAGERESOURCELOCATIONS_H
#include "AssetWorkbenchLib_CIStageResourceLocations.h"
#define ASSETWORKBENCHLIB_CISTAGERESOURCELOCATIONS_H
#endif /* ASSETWORKBENCHLIB_CISTAGERESOURCELOCATIONS_H ? */

#ifndef ASSETWORKBENCHSTAGEOGRENEXT_MACROS_H
#include "AssetWorkbenchStageOGRENEXT_macros.h"
#define ASSETWORKBENCHSTAGEOGRENEXT_MACROS_H
#endif /* ASSETWORKBENCHSTAGEOGRENEXT_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                         //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETWORKBENCHSTAGEOGRENEXT {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  The resource groups of the OgreNext line over the VFS. A location is a folder of the VFS read by the archive type "GucefVFS"
 *  of OgreNextPlugin_GucefVFS; a group is initialised through ResourceGroupManager, which loads the "*.material.json" scripts of
 *  the group into the Hlms datablocks of the HlmsManager. Without a Root of OgreNext every call answers no and does nothing.
 *  The material scripts that LoadMaterialScriptsNear and LoadCookedMaterialScripts read are read once per group and file
 */
class ASSETWORKBENCHSTAGEOGRENEXT_PUBLIC_CPP COgreNextStageResourceLocations : public ASSETWORKBENCH::CIStageResourceLocations
{
    public:

    COgreNextStageResourceLocations( void );

    virtual ~COgreNextStageResourceLocations() GUCEF_VIRTUAL_OVERRIDE;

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

    COgreNextStageResourceLocations( const COgreNextStageResourceLocations& src );
    COgreNextStageResourceLocations& operator=( const COgreNextStageResourceLocations& src );

    /** Reads one material script of a group unless it was read before; false when it cannot be read */
    bool LoadMaterialScriptOnce( const CORE::CString& group, const CORE::CString& fileName );

    private:

    CORE::CString::StringSet m_loadedScripts;   /**< "<group>|<root of the archive>/<file>" of the scripts read */
    const void* m_loadedScriptsOwner;           /**< the HlmsManager the scripts were read into; the set is dropped when it is another one */
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                         //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETWORKBENCHSTAGEOGRENEXT */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETWORKBENCHSTAGEOGRENEXT_COGRENEXTSTAGERESOURCELOCATIONS_H ? */
