/*
 *  reads the DecalProjector components of a Unity scene into the decals of the scene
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

#ifndef GUCEF_ASSETPLUGIN_UNITY_CUNITYDECALREADER_H
#define GUCEF_ASSETPLUGIN_UNITY_CUNITYDECALREADER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CDATANODE_H
#include "CDataNode.h"
#define GUCEF_CORE_CDATANODE_H
#endif /* GUCEF_CORE_CDATANODE_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNITY_MACROS_H
#include "assetpluginUNITY_macros.h"
#define GUCEF_ASSETPLUGIN_UNITY_MACROS_H
#endif /* GUCEF_ASSETPLUGIN_UNITY_MACROS_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNITY_CUNITYPROJECT_H
#include "assetpluginUNITY_CUnityProject.h"
#define GUCEF_ASSETPLUGIN_UNITY_CUNITYPROJECT_H
#endif /* GUCEF_ASSETPLUGIN_UNITY_CUNITYPROJECT_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNITY_CUNITYMATERIALREADER_H
#include "assetpluginUNITY_CUnityMaterialReader.h"
#define GUCEF_ASSETPLUGIN_UNITY_CUNITYMATERIALREADER_H
#endif /* GUCEF_ASSETPLUGIN_UNITY_CUNITYMATERIALREADER_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNITY_CUNITYPOSTPROCESSCONVERTER_H
#include "assetpluginUNITY_CUnityPostProcessConverter.h"
#define GUCEF_ASSETPLUGIN_UNITY_CUNITYPOSTPROCESSCONVERTER_H
#endif /* GUCEF_ASSETPLUGIN_UNITY_CUNITYPOSTPROCESSCONVERTER_H ? */

#ifndef ASSETCONVERTERLIB_CASSETDECAL_H
#include "AssetConverterLib_CAssetDecal.h"
#define ASSETCONVERTERLIB_CASSETDECAL_H
#endif /* ASSETCONVERTERLIB_CASSETDECAL_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETPLUGIN {
namespace UNITY {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  Reads the DecalProjector components (the MonoBehaviour of the DecalProjector script of URP or of HDRP) into the decals
 *  of the scene. The projector projects along its +Z through a box of 'm_Size' (full size, metres) centred on 'm_Offset', with
 *  the texture coordinates (x / size.x + 0.5, y / size.y + 0.5) times 'm_UVScale' plus 'm_UVBias'; v runs up in Unity and
 *  down in the intermediate, which turns the bias into 1 - scale - bias. +Z is the forward axis of the scene before the
 *  normalisation, as for a light. With the scale mode 1 the lossy scale of the hierarchy scales the size and the offset.
 *  The decal sits on a child node of the node of the projector with the inverse of the lossy scale, so that the world
 *  transform of the decal holds no scale: the size and the offset hold it already.
 *
 *  The fade factor is the opacity, the draw distance and the fade scale the distance fade, the angle fades are copied,
 *  the draw order of the decal is the '_DrawOrder' of its material and the properties that the decal changes are those
 *  of the material (CUnityMaterialReader marks the decal materials). HDRP adds the decal layer mask and 'affects
 *  transparency'. The decal of a projector without a material is left out.
 */
class GUCEF_ASSETPLUGIN_UNITY_EXPORT_CPP CUnityDecalReader
{
    public:

    static const CORE::CString UrpScriptGuid;       /**< "0777d029ed3dffa4692f417d4aba19ca": the DecalProjector of URP */
    static const CORE::CString HdrpScriptGuid;      /**< "f19d9143a39eb3b46bc4563e9889cfbd": the DecalProjector of HDRP */

    /** A DecalProjector found in a scene: the node of its GameObject, a copy of its body and the file it is in */
    class GUCEF_ASSETPLUGIN_UNITY_EXPORT_CPP CDecalSource
    {
        public:

        CDecalSource( UInt32 node, const CORE::CDataNode& body, const CORE::CString& vfsPath );

        UInt32 GetNode( void ) const;
        const CORE::CDataNode& GetBody( void ) const;
        const CORE::CString& GetVfsPath( void ) const;

        private:

        UInt32 m_node;
        CORE::CDataNode m_body;
        CORE::CString m_vfsPath;
    };

    typedef GUCEF::vector< CDecalSource > TDecalSourceVector;

    CUnityDecalReader( CUnityProject& project, CUnityMaterialReader& materials );

    /**
     *  The pipeline of a MonoBehaviour body that is a DecalProjector, by its script GUID or its class name: PIPELINE_URP,
     *  PIPELINE_HDRP; PIPELINE_UNKNOWN for another component
     */
    static CUnityPostProcessConverter::EPipeline GetProjectorPipeline( const CORE::CDataNode& body );

    /**
     *  Converts the projectors into decals of the scene; the nodes that are not active in Unity are in 'inactive' and left out.
     *  The number of decals made.
     */
    UInt32 ReadDecals( const TDecalSourceVector& projectors, const GUCEF::set< Int64 >& inactive );

    private:

    CUnityDecalReader( const CUnityDecalReader& src );              /**< not implemented */
    CUnityDecalReader& operator=( const CUnityDecalReader& src );   /**< not implemented */

    CUnityProject& m_project;
    CUnityMaterialReader& m_materials;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace UNITY */
}; /* namespace ASSETPLUGIN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ASSETPLUGIN_UNITY_CUNITYDECALREADER_H ? */
