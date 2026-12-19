/*
 *  assetpluginUNREAL: Reads a SkeletalMeshLODSettings export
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

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALSKELETALMESHLODSETTINGSREADER_H
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALSKELETALMESHLODSETTINGSREADER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALPACKAGE_H
#include "assetpluginUNREAL_CUnrealPackage.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALPACKAGE_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALPACKAGE_H ? */

#ifndef GUCEF_CORE_CDATANODE_H
#include "CDataNode.h"
#define GUCEF_CORE_CDATANODE_H
#endif /* GUCEF_CORE_CDATANODE_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_MACROS_H
#include "assetpluginUNREAL_macros.h"
#define GUCEF_ASSETPLUGIN_UNREAL_MACROS_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETPLUGIN {
namespace UNREAL {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  Reads a SkeletalMeshLODSettings export into a data node ("settings", an object): the attribute "name"; "minLod" (the
 *  default and the per platform values: attribute "default" and the object "platforms"); the array "groups" with per LOD
 *  group "screenSize" (as minLod, a float), the attribute "hysteresis", the bone filter ("boneFilterAction" remove or keep, the
 *  array "bones" of objects with "bone" and "excludeSelf"), "bonesToPrioritize", "sectionsToPrioritize",
 *  "weightOfPrioritization" and the object "reduction" with the settings of the mesh reduction the editor applies to generate
 *  the level. A SkeletalMesh names the asset with its LODSettings reference; the settings are applied through the meshes that
 *  use them (CUnrealLodSettingsConverter).
 */
class GUCEF_ASSETPLUGIN_UNREAL_EXPORT_CPP CUnrealSkeletalMeshLodSettingsReader
{
    public:

    CUnrealSkeletalMeshLodSettingsReader( void );

    bool Read( CUnrealPackage& package, UInt32 exportIndex, CORE::CDataNode& out );

    const CORE::CString& GetError( void ) const;

    const CORE::CString::StringVector& GetNotes( void ) const;

    private:

    CUnrealSkeletalMeshLodSettingsReader( const CUnrealSkeletalMeshLodSettingsReader& src );            /**< not implemented */
    CUnrealSkeletalMeshLodSettingsReader& operator=( const CUnrealSkeletalMeshLodSettingsReader& src ); /**< not implemented */

    CORE::CString m_error;
    CORE::CString::StringVector m_notes;
};

/*-------------------------------------------------------------------------*/


/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace UNREAL */
}; /* namespace ASSETPLUGIN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALSKELETALMESHLODSETTINGSREADER_H ? */
