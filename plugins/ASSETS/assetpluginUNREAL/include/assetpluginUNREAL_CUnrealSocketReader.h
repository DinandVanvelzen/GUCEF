/*
 *  assetpluginUNREAL: Reads the sockets of a Skeleton or SkeletalMesh export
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

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALSOCKETREADER_H
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALSOCKETREADER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALPACKAGE_H
#include "assetpluginUNREAL_CUnrealPackage.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALPACKAGE_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALPACKAGE_H ? */

#ifndef ASSETCONVERTERLIB_CASSETSOCKET_H
#include "AssetConverterLib_CAssetSocket.h"
#define ASSETCONVERTERLIB_CASSETSOCKET_H
#endif /* ASSETCONVERTERLIB_CASSETSOCKET_H ? */

#ifndef ASSETCONVERTERLIB_CASSETSCENE_H
#include "AssetConverterLib_CAssetScene.h"
#define ASSETCONVERTERLIB_CASSETSCENE_H
#endif /* ASSETCONVERTERLIB_CASSETSCENE_H ? */

#ifndef ASSETCONVERTERLIB_CCONVERSIONREPORT_H
#include "AssetConverterLib_CConversionReport.h"
#define ASSETCONVERTERLIB_CCONVERSIONREPORT_H
#endif /* ASSETCONVERTERLIB_CCONVERSIONREPORT_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALOBJECTPATHRESOLVER_H
#include "assetpluginUNREAL_CUnrealObjectPathResolver.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALOBJECTPATHRESOLVER_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALOBJECTPATHRESOLVER_H ? */

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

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
 *  Reads the SkeletalMeshSocket exports that the property 'Sockets' of a Skeleton or SkeletalMesh export names: the name, the
 *  bone, the relative location (cm), rotation (to a quaternion) and scale.
 */
class GUCEF_ASSETPLUGIN_UNREAL_EXPORT_CPP CUnrealSocketReader
{
    public:

    /** Appends the sockets of 'ownerExport' to 'sockets' (the node of a socket is set by the caller from its bone name); the number read */
    static UInt32 ReadSockets( CUnrealPackage& package, UInt32 ownerExport, ASSETCONVERTER::CAssetSocket::TSocketVector& sockets, CORE::CString::StringVector& notes );

    /**
     *  As above; 'boneNames' receives the bone of each socket that was appended, in the order of 'sockets' from the position it
     *  had at the call on, so the caller can set the node of the socket
     */
    static UInt32 ReadSockets( CUnrealPackage& package, UInt32 ownerExport, ASSETCONVERTER::CAssetSocket::TSocketVector& sockets, CORE::CString::StringVector& boneNames, CORE::CString::StringVector& notes );

    /**
     *  Puts the sockets of a skeletal mesh on the scene: those of the Skeleton asset that the mesh uses (found through the resolver),
     *  then those of the mesh itself, which replace a skeleton socket of the same name. The node of a socket is the bone below
     *  'rootNode' that its bone name names; a socket whose bone is not in the scene is reported and left out.
     *  @param skeletonAsset the Skeleton object the mesh uses, null for none
     *  @return the number of sockets that were added to the scene
     */
    static UInt32 AddToScene( CUnrealPackage& meshPackage, UInt32 meshExport, const CUnrealPackageIndex& skeletonAsset, const CUnrealObjectPathResolver& resolver, UInt32 rootNode, ASSETCONVERTER::CAssetScene& scene, ASSETCONVERTER::CConversionReport& report );

    /**
     *  Puts the sockets of a static mesh (the property Sockets of the StaticMesh export, StaticMeshSocket objects) on the scene:
     *  the node of every socket is 'meshNode', the root node of the mesh; the bone of a socket does not exist for a static mesh and is
     *  not read. The sockets hang on no joint, so the conversion writes them as sockets on the origin of the model.
     *  @return the number of sockets that were added to the scene
     */
    static UInt32 AddStaticMeshSockets( CUnrealPackage& package, UInt32 meshExport, UInt32 meshNode, ASSETCONVERTER::CAssetScene& scene, ASSETCONVERTER::CConversionReport& report );

    /**
     *  The sockets of the StaticMesh that an object path names (the first static mesh of its package when the path names none that is
     *  there): the name, location (cm), rotation and scale of each, as the mesh holds them. False when the mesh is not in the pack or
     *  holds no static mesh.
     */
    static bool ReadStaticMeshSockets( const CUnrealObjectPathResolver& resolver, const CORE::CString& meshObjectPath, ASSETCONVERTER::CAssetSocket::TSocketVector& sockets );

    /** The socket of this name that hangs on a node of the subtree of 'belowNode' (the sockets of a skeletal mesh that were put on the scene); NULL for none */
    static const ASSETCONVERTER::CAssetSocket* FindSceneSocket( const ASSETCONVERTER::CAssetScene& scene, UInt32 belowNode, const CORE::CString& socketName );

    private:
    CUnrealSocketReader( void );            /**< only static members */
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

#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALSOCKETREADER_H ? */
