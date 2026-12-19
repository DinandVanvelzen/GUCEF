/*
 *  AssetWorkbenchStageOGRENEXT: the shadow node of the stage of the cook target ogrenext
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

#ifndef ASSETWORKBENCHSTAGEOGRENEXT_COGRENEXTSTAGESHADOWS_H
#define ASSETWORKBENCHSTAGEOGRENEXT_COGRENEXTSTAGESHADOWS_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef ASSETWORKBENCHLIB_CSTAGELIGHTRIG_H
#include "AssetWorkbenchLib_CStageLightRig.h"
#define ASSETWORKBENCHLIB_CSTAGELIGHTRIG_H
#endif /* ASSETWORKBENCHLIB_CSTAGELIGHTRIG_H ? */

#ifndef ASSETWORKBENCHLIB_ESTAGESHADOWTEXTUREFORMAT_H
#include "AssetWorkbenchLib_EStageShadowTextureFormat.h"
#define ASSETWORKBENCHLIB_ESTAGESHADOWTEXTUREFORMAT_H
#endif /* ASSETWORKBENCHLIB_ESTAGESHADOWTEXTUREFORMAT_H ? */

#ifndef ASSETWORKBENCHSTAGEOGRENEXT_MACROS_H
#include "AssetWorkbenchStageOGRENEXT_macros.h"
#define ASSETWORKBENCHSTAGEOGRENEXT_MACROS_H
#endif /* ASSETWORKBENCHSTAGEOGRENEXT_MACROS_H ? */

#include "OgrePrerequisites.h"   /* forward declares the classes of OgreNext in the namespace of the build */
#include "Compositor/OgreCompositorCommon.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETWORKBENCHSTAGEOGRENEXT {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  The shadow node definition of a stage: one shadow map per light of the rig that casts a shadow, the directional lights first and
 *  the spot lights after them, each of the technique that fits the shadow camera to the casters and receivers that the camera of the
 *  view sees (the focused technique of OgreNext). OgreNext makes the shadow cameras of a shadow node from this technique and keeps
 *  them to itself, so the shadow camera cannot be fitted to the bounds of the content directly; the stage bounds the depth range of
 *  the fit instead with the shadow far distance of the lights, which FarDistanceFor() computes from the content bounds and the
 *  position of the camera. Point lights do not cast shadows.
 *
 *  The definition is kept while the layout (the number of directional and spot lights that cast, the size of the maps) stays the
 *  same and neither the format nor the bias of the maps (process-wide, SetTextureFormat() and SetDepthBias()) changed. NeedsUpdate() tells that the layout changed, so that the workspaces that name the definition can go before Update() makes it again.
 */
class ASSETWORKBENCHSTAGEOGRENEXT_PUBLIC_CPP COgreNextStageShadows
{
    public:

    static const UInt32 MinShadowMapSize = 256;     /**< the smallest edge of a shadow map */
    static const UInt32 MaxShadowMapSize = 8192;    /**< the largest edge of a shadow map */

    COgreNextStageShadows( void );

    ~COgreNextStageShadows();

    /** Whether the light of the rig casts a shadow: the rig has shadows on, the light is enabled, casts shadows and is not a point light */
    static bool IsShadowCaster( const ASSETWORKBENCH::CStageLightRig& rig, const ASSETWORKBENCH::SStageLight& light );

    /** How many lights of the rig cast a shadow */
    static UInt32 CountShadowCasters( const ASSETWORKBENCH::CStageLightRig& rig );

    /** The edge of the shadow maps of the rig, within MinShadowMapSize and MaxShadowMapSize */
    static UInt32 GetShadowMapSize( const ASSETWORKBENCH::CStageLightRig& rig );

    /**
     *  The shadow far distance of a light for a camera at 'cameraPosition': the distance from the camera to the farthest point of
     *  the sphere of radius 'radius' around 'centre', so that the shadow camera reaches the whole content and not further
     */
    static Float32 FarDistanceFor( const Float32 cameraPosition[ 3 ], const Float32 centre[ 3 ], Float32 radius );

    /**
     *  The format of the shadow maps of every stage from the next Update() on, 32 bit float at first. OgreNext compares in the sampler and
     *  takes depth formats only: the two formats of 32 bits give a 32 bit float depth map, those of 16 bits a 16 bit one
     */
    static void SetTextureFormat( ASSETWORKBENCH::EStageShadowTextureFormat format );

    /** The bits of a texel of the shadow maps: 16 or 32 */
    static UInt32 GetDepthBits( void );

    /**
     *  The bias of the shadow maps of every stage from the next Update() on. -1 and -4, the values at first, are the bias that OgreNext gives a
     *  shadow map; others scale it: the constant bias its depth bias, the slope scaled one its offset along the normals of the receivers
     */
    static void SetDepthBias( Float32 constantBias, Float32 slopeScaleBias );

    /** Whether Update() with these arguments would make the definition again or take it away: the layout, the format or the bias is not the one it was made with */
    bool NeedsUpdate( const ASSETWORKBENCH::CStageLightRig& rig, bool allowed ) const;

    /**
     *  Makes the definition for the rig, or takes it away when 'allowed' is false or no light of the rig casts a shadow; keeps it as it
     *  is while the layout is the same. The workspaces that name the definition are gone before this is called. A Root is needed to
     *  make one; GetNodeName() is empty when none could be made
     */
    void Update( const ASSETWORKBENCH::CStageLightRig& rig, bool allowed );

    /** Takes the definition out of the compositor manager, if there is one */
    void Release( void );

    /** The name of the shadow node definition that the scene passes name; empty when the stage draws no shadows */
    const CORE::CString& GetNodeName( void ) const;

    /** The number of shadow maps of the definition; 0 without one */
    UInt32 GetShadowMapCount( void ) const;

    private:

    /** The number of directional and of spot lights that cast and the size of their maps; all 0 when not allowed or none casts */
    static void GetLayout( const ASSETWORKBENCH::CStageLightRig& rig, bool allowed, UInt32& directionalCount, UInt32& spotCount, UInt32& mapSize );

    /** Gives the maps of a definition the format and the bias */
    static void ApplySettings( Ogre::CompositorShadowNodeDef& definition );

    COgreNextStageShadows( const COgreNextStageShadows& src );
    COgreNextStageShadows& operator=( const COgreNextStageShadows& src );

    private:

    CORE::CString m_nodeName;
    UInt32 m_directionalCount;
    UInt32 m_spotCount;
    UInt32 m_mapSize;
    UInt32 m_settingsSerial;    /**< the format and bias that the definition was made with */
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETWORKBENCHSTAGEOGRENEXT */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETWORKBENCHSTAGEOGRENEXT_COGRENEXTSTAGESHADOWS_H ? */
