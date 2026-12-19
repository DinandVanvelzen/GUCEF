/*
 *  reads the ReflectionProbe components of a Unity scene into the baked reflection probes of the scene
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

#ifndef GUCEF_ASSETPLUGIN_UNITY_CUNITYREFLECTIONPROBEREADER_H
#define GUCEF_ASSETPLUGIN_UNITY_CUNITYREFLECTIONPROBEREADER_H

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

#ifndef ASSETCONVERTERLIB_CASSETREFLECTIONPROBE_H
#include "AssetConverterLib_CAssetReflectionProbe.h"
#define ASSETCONVERTERLIB_CASSETREFLECTIONPROBE_H
#endif /* ASSETCONVERTERLIB_CASSETREFLECTIONPROBE_H ? */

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
 *  Reads the ReflectionProbe components (class 215) into the reflection probes of the baked lighting of the scene, in two steps.
 *
 *  ReadProbes() makes a probe per component of the box type in the mode Baked (m_Mode 0) or Custom with a baked texture (m_Mode 2,
 *  m_CustomBakedTexture): the node of the component, the shape box with m_BoxSize (the full size) and m_BoxOffset, m_BlendDistance,
 *  m_BoxProjection, m_IntensityMultiplier, m_Importance as the priority, and the mips of Unity (the cube is the unfiltered
 *  capture; the cooker prefilters it). The cube of a custom probe is its baked texture; the cube of a baked probe is named by
 *  the lighting data of the scene (CUnityBakedLightingConverter::AddScene links it by the node of the component). The settings
 *  of the capture itself (m_Resolution, the clip planes, m_CullingMask, m_HDR, m_ShadowDistance, m_ClearFlags) belong to the bake
 *  and are not needed once the cube exists. The probes that are refused by name: a Realtime probe (the engine of Unity captures
 *  it while it runs, no capture file exists), a probe of another type than the box, a Custom probe without a baked texture.
 *
 *  Finish() completes the probes once the lighting data is linked: a Baked probe that has no cube (the scene is not baked, or the
 *  component is in a prefab asset, whose capture belongs to a scene) is removed and reported. The volume of a reflection probe
 *  of Unity is axis aligned in world space and in world units: the rotation and the scale of its transform have no effect. A
 *  probe whose node has a world rotation or scale gets a child node with the inverse of both, so that the box is axis aligned
 *  and in world units under it; a hierarchy that cannot be undone by a TRS node (shear, mirroring, a non-uniform scale under
 *  a rotation) removes the probe, by name.
 */
class GUCEF_ASSETPLUGIN_UNITY_EXPORT_CPP CUnityReflectionProbeReader
{
    public:

    static const Int32 ClassId = 215;       /**< the class ID of ReflectionProbe */

    /** A ReflectionProbe found in a scene: the node of its GameObject, a copy of its body and the file it is in */
    class GUCEF_ASSETPLUGIN_UNITY_EXPORT_CPP CProbeSource
    {
        public:

        CProbeSource( UInt32 node, const CORE::CDataNode& body, const CORE::CString& vfsPath );

        UInt32 GetNode( void ) const;
        const CORE::CDataNode& GetBody( void ) const;
        const CORE::CString& GetVfsPath( void ) const;

        private:

        UInt32 m_node;
        CORE::CDataNode m_body;
        CORE::CString m_vfsPath;
    };

    typedef GUCEF::vector< CProbeSource > TProbeSourceVector;

    /** A probe made by ReadProbes(): its index in the reflection probes of the baked lighting of the scene, the node of the component and the mode */
    class GUCEF_ASSETPLUGIN_UNITY_EXPORT_CPP CMadeProbe
    {
        public:

        CMadeProbe( void );

        Int32 probe;
        UInt32 node;
        Int32 mode;                     /**< m_Mode: 0 baked, 2 custom */
        CORE::CString subject;
    };

    typedef GUCEF::vector< CMadeProbe > TMadeProbeVector;

    CUnityReflectionProbeReader( CUnityProject& project );

    /**
     *  Makes the probes of the components; the nodes that are not active in Unity are in 'inactive' and left out. The probes that are
     *  made are added to 'made'. The number of probes made.
     */
    UInt32 ReadProbes( const TProbeSourceVector& sources, const GUCEF::set< Int64 >& inactive, TMadeProbeVector& made );

    /** Completes the probes of 'made' once their cubes are linked (see the class description); false when a probe was removed */
    bool Finish( const TMadeProbeVector& made );

    private:

    CUnityReflectionProbeReader( const CUnityReflectionProbeReader& src );              /**< not implemented */
    CUnityReflectionProbeReader& operator=( const CUnityReflectionProbeReader& src );   /**< not implemented */

    CUnityProject& m_project;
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

#endif /* GUCEF_ASSETPLUGIN_UNITY_CUNITYREFLECTIONPROBEREADER_H ? */
