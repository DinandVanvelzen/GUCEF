/*
 *  AssetWorkbenchLib: the editable light rig of a stage and the rigs the workbench ships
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

#ifndef ASSETWORKBENCHLIB_CSTAGELIGHTRIG_H
#define ASSETWORKBENCHLIB_CSTAGELIGHTRIG_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CICONFIGURABLE_H
#include "gucefCORE_CIConfigurable.h"
#define GUCEF_CORE_CICONFIGURABLE_H
#endif /* GUCEF_CORE_CICONFIGURABLE_H ? */

#ifndef GUCEF_CORE_CDATANODE_H
#include "CDataNode.h"
#define GUCEF_CORE_CDATANODE_H
#endif /* GUCEF_CORE_CDATANODE_H ? */

#ifndef ASSETWORKBENCHLIB_SSTAGELIGHT_H
#include "AssetWorkbenchLib_SStageLight.h"
#define ASSETWORKBENCHLIB_SSTAGELIGHT_H
#endif /* ASSETWORKBENCHLIB_SSTAGELIGHT_H ? */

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

/**
 *  The lights of a stage as data: an ambient colour and up to MaxLights lights, which is what the shader generator lights in
 *  one pass. COgreWorkbenchStage::SetLightRig() shows a rig.
 *
 *  SaveConfig() and LoadConfig() use the "LightRig" schema: the node "LightRig" with the attributes "name", "ambient",
 *  "shadows" and "shadowMapSize" and a list "Lights" of children "Light" (the list keeps the names of the members unique in
 *  JSON; LoadConfig() also takes "Light" children of the rig node itself). A "Light" has one attribute per member of
 *  SStageLight, under the name of the member; "type" is "directional", "point" or "spot", "space" is "camera" or "world".
 *  Colours are "r,g,b" with channels of 0 to 1, written so that they read back as the same Float32 ("#rrggbb" is read too).
 *
 *  Five rigs are built in (the seeded rigs): "Studio", "Three point", "Flat", "Dim" and "Product", each with the lights "Fill",
 *  "Key" and "Rim" in this order; the order of the lights is the order their light is added up in. "Product" is the bright one,
 *  for dark metal and other dark surfaces, which reflect little of the light of the others; it burns out the highlights of light ones.
 */
class ASSETWORKBENCHLIB_PUBLIC_CPP CStageLightRig : public CORE::CIConfigurable
{
    public:

    static const UInt32 MaxLights = 8;
    static const UInt32 DefaultShadowMapSize = 2048;
    static const UInt32 SeededRigCount = 5;

    static const CORE::CString ClassTypeName;

    static const CORE::CString RigNodeName;                 /**< "LightRig" */
    static const CORE::CString LightListNodeName;           /**< "Lights" */
    static const CORE::CString LightNodeName;               /**< "Light" */
    static const CORE::CString NameAttribute;               /**< "name", of a rig and of a light */
    static const CORE::CString AmbientAttribute;            /**< "ambient" */
    static const CORE::CString ShadowsAttribute;            /**< "shadows" */
    static const CORE::CString ShadowMapSizeAttribute;      /**< "shadowMapSize" */
    static const CORE::CString TypeAttribute;               /**< "type" */
    static const CORE::CString SpaceAttribute;              /**< "space" */
    static const CORE::CString EnabledAttribute;            /**< "enabled" */
    static const CORE::CString AzimuthAttribute;            /**< "azimuthDegrees" */
    static const CORE::CString ElevationAttribute;          /**< "elevationDegrees" */
    static const CORE::CString DistanceAttribute;           /**< "distance" */
    static const CORE::CString ColourAttribute;             /**< "colour" */
    static const CORE::CString IntensityAttribute;          /**< "intensity" */
    static const CORE::CString SpecularFactorAttribute;     /**< "specularFactor" */
    static const CORE::CString RangeAttribute;              /**< "range" */
    static const CORE::CString SpotInnerAttribute;          /**< "spotInnerDegrees" */
    static const CORE::CString SpotOuterAttribute;          /**< "spotOuterDegrees" */
    static const CORE::CString CastShadowsAttribute;        /**< "castShadows" */

    CORE::CString name;
    Float32 ambient[ 3 ];                                   /**< 0 .. 1 */
    bool shadows;
    UInt32 shadowMapSize;                                   /**< 1024, 2048 or 4096 */
    TStageLightVector lights;

    CStageLightRig( void );

    virtual ~CStageLightRig();

    /** Adds a light; false when the rig holds MaxLights lights already */
    bool AddLight( const SStageLight& light );

    /** The name of the built-in rig of this index; empty for an index that is not there */
    static const CORE::CString& GetSeededRigName( UInt32 index );

    /** The index of the built-in rig of this name, -1 when there is none */
    static Int32 FindSeededRig( const CORE::CString& rigName );

    /** The built-in rig of this index; false (the rig stays) for an index that is not there */
    static bool MakeSeeded( UInt32 index, CStageLightRig& rig );

    bool operator==( const CStageLightRig& other ) const;
    bool operator!=( const CStageLightRig& other ) const;

    /** Writes the rig into 'config', which gets the name "LightRig" */
    virtual bool SaveConfig( CORE::CDataNode& config ) const GUCEF_VIRTUAL_OVERRIDE;

    /**
     *  Reads a "LightRig" node, or the one that 'config' holds. What the node does not say gets its default and every value is
     *  put into its range. False without a rig node or a name (the rig stays), and when the node has more than MaxLights
     *  lights (the first MaxLights are read)
     */
    virtual bool LoadConfig( const CORE::CDataNode& config ) GUCEF_VIRTUAL_OVERRIDE;

    virtual const CORE::CString& GetClassTypeName( void ) const GUCEF_VIRTUAL_OVERRIDE;
};

typedef GUCEF::vector< CStageLightRig > TStageLightRigVector;

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETWORKBENCH */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETWORKBENCHLIB_CSTAGELIGHTRIG_H ? */
