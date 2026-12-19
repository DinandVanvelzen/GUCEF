/*
 *  a baked reflection probe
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

#ifndef ASSETCONVERTERLIB_CASSETREFLECTIONPROBE_H
#define ASSETCONVERTERLIB_CASSETREFLECTIONPROBE_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CDATANODE_H
#include "CDataNode.h"
#define GUCEF_CORE_CDATANODE_H
#endif /* GUCEF_CORE_CDATANODE_H ? */

#ifndef ASSETCONVERTERLIB_MACROS_H
#include "AssetConverterLib_macros.h"
#define ASSETCONVERTERLIB_MACROS_H
#endif /* ASSETCONVERTERLIB_MACROS_H ? */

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

/**
 *  A baked reflection probe: a cube texture of the surroundings of a point, with the volume in which it applies and how
 *  it blends with the probes around it. The distances are in scene units. A value type.
 */
class ASSETCONVERTERLIB_PUBLIC_CPP CAssetReflectionProbe
{
    public:

    typedef GUCEF::vector< CAssetReflectionProbe > TReflectionProbeVector;

    enum EShape
    {
        SHAPE_SPHERE = 0,
        SHAPE_BOX
    };

    /** Which roughness to mip level mapping the prefiltered mips of the cube follow */
    enum EMipConvention
    {
        MIPS_UNREAL = 0,
        MIPS_UNITY,
        MIPS_FILAMENT
    };

    Int32 node;                             /**< CAssetScene::nodes; the probe sits at the node */
    EShape shape;
    Float32 influenceRadius;                /**< sphere shape */
    Float32 boxExtents[ 3 ];                /**< box shape: full size along the axes of the node */
    Float32 boxOffset[ 3 ];                 /**< box shape: the centre relative to the node, in the frame of the node */
    Float32 blendDistance;                  /**< Unity blend distance, Unreal box transition distance */
    bool boxProjection;                     /**< the reflection is projected on the box (parallax correction) */
    Float32 captureOffset[ 3 ];             /**< where the cube was captured relative to the node, in the frame of the node */
    Float32 intensity;
    Float32 averageBrightness;
    Int32 priority;                         /**< Unity importance; Unreal: the smaller radius goes first */
    CORE::CString cubeFile;                 /**< intermediate-relative path of the cube texture (baked/...) */
    EMipConvention mips;
    bool prefiltered;                       /**< the mip chain holds the roughness levels already */

    CAssetReflectionProbe( void );

    static const char* GetShapeName( EShape shape );
    static const char* GetMipConventionName( EMipConvention mips );

    bool Serialize( CORE::CDataNode& node ) const;

    /** Reads what Serialize() writes; false when the shape or the mip convention is not known */
    bool Deserialize( const CORE::CDataNode& node );

    /** Scales the distances: radius, box, offsets and blend distance */
    void ScaleDistances( Float32 scale );

    /**
     *  Converts to another coordinate system: 'p' is the column major 3x3 that takes the source axes to the target axes
     *  (position' = scale * P * position), 'scale' the factor of the units. The offsets are vectors in the frame of the
     *  node and follow the axes, the box sizes follow them as sizes (no sign), the radius and the blend distance scale.
     */
    void ConvertSpace( const Float32 p[ 9 ], Float32 scale );
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETCONVERTER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETCONVERTERLIB_CASSETREFLECTIONPROBE_H ? */
