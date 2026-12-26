/*
 *  AssetConverterLib: a cloud layer of the sky of a scene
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
#ifndef ASSETCONVERTERLIB_CASSETCLOUDLAYER_H
#define ASSETCONVERTERLIB_CASSETCLOUDLAYER_H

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
 *  The clouds of the sky: a volumetric layer between two altitudes above the ground sphere surface (Unreal VolumetricCloud,
 *  Unity VolumetricClouds) or a thin two dimensional layer (Unity CloudLayer, the clouds of the Unreal sky sphere).
 *  A cloud material of the source is not evaluated: the layer gets the cloud model of the runtime with these values and
 *  'sourceMaterial' names the material for the report. Lengths are metres, speeds are metres per second. A value type;
 *  Serialize() writes only the values that differ from the defaults of the constructor.
 */
class ASSETCONVERTERLIB_PUBLIC_CPP CAssetCloudLayer
{
    public:

    enum EKind
    {
        CLOUDS_NONE = 0,
        CLOUDS_VOLUMETRIC,
        CLOUDS_LAYER2D
    };

    EKind m_kind;
    Float32 m_bottomAltitude;         /**< metres above the surface of the ground sphere */
    Float32 m_thickness;              /**< metres */
    Float32 m_coverage;               /**< 0..1 */
    Float32 m_density;                /**< factor on the density of the cloud model */
    Float32 m_shapeScale;             /**< factor on the size of the shapes of the cloud model */
    Float32 m_erosion;                /**< 0..1, the strength of the detail noise */
    Float32 m_windDirection[ 2 ];     /**< along the horizontal axes of the scene, not normalised */
    Float32 m_windSpeed;              /**< metres per second */
    Float32 m_albedo[ 3 ];            /**< linear */
    Float32 m_opacity;                /**< 0..1, the layer variant */
    bool m_castsShadows;
    CORE::CString m_sourceMaterial;   /**< a cloud material that is not evaluated (for the report); empty: the engine default */

    CAssetCloudLayer( void );

    /** Whether every value is the default: Serialize() writes nothing then */
    bool IsDefault( void ) const;

    /** Writes the values that differ from the defaults */
    bool Serialize( CORE::CDataNode& node ) const;

    /** Reads what Serialize() writes; a value that is not there is the default */
    bool Deserialize( const CORE::CDataNode& node );
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETCONVERTER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETCONVERTERLIB_CASSETCLOUDLAYER_H ? */
