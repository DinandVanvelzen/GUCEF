/*
 *  assetpluginUNREAL: The parameters of a material after its instance chain is resolved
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

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALRESOLVEDMATERIAL_H
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALRESOLVEDMATERIAL_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALMATERIALGRAPH_H
#include "assetpluginUNREAL_CUnrealMaterialGraph.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALMATERIALGRAPH_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALMATERIALGRAPH_H ? */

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
 *  What a material instance means after its parents are followed: the value of every scalar, vector, texture and static
 *  switch parameter (the instance overrides its parent instance, which overrides the master material, whose expressions
 *  hold the defaults), the base properties (blend mode, shading model, two sided, mask clip value) of the chain, and the
 *  expression graph of the master material.
 *  The names are the names of the parameters as authored.
 */
class GUCEF_ASSETPLUGIN_UNREAL_EXPORT_CPP CUnrealResolvedMaterial
{
    public:

    class SColour
    {
        public:

        Float64 r;
        Float64 g;
        Float64 b;
        Float64 a;
    };
    typedef GUCEF::map< CORE::CString, Float64 > TScalarMap;
    typedef GUCEF::map< CORE::CString, SColour > TColourMap;
    typedef GUCEF::map< CORE::CString, CORE::CString > TTextureMap;     /**< parameter name to object path */
    typedef GUCEF::map< CORE::CString, bool > TSwitchMap;

    /**
     *  A material layer stack (FMaterialLayersFunctions): the layer functions and the blend functions between them as
     *  object paths; blends[ i - 1 ] blends layer i over the stack below it. 'visible' tells per layer whether it is part of
     *  the stack (the first layer always is); layers without a state are visible.
     */
    class GUCEF_ASSETPLUGIN_UNREAL_EXPORT_CPP SLayerStack
    {
        public:

        CORE::CString::StringVector layers;
        CORE::CString::StringVector blends;
        GUCEF::vector< bool > visible;

        bool IsEmpty( void ) const;
        bool IsVisible( UInt32 layer ) const;

        SLayerStack( void )
            : layers()
            , blends()
            , visible()
        {}
    };

    CUnrealResolvedMaterial( void );

    CORE::CString name;                         /**< object name of the material the chain started with */
    CORE::CString masterPath;                   /**< object path of the master material, empty when the chain ends before it */
    CORE::CString::StringVector chain;          /**< package names, the instance first */
    CORE::CString::StringVector problems;       /**< what was not found or not understood */
    TScalarMap scalars;
    TColourMap colours;
    TTextureMap textures;
    TTextureMap sampledTextures;                /**< the textures the master samples without a parameter: expression name to object path */
    TSwitchMap switches;
    TScalarMap collectionScalars;               /**< the defaults of the parameter collections the graph reads: "<collection object path>:<parameter name>" to value */
    TColourMap collectionColours;               /**< the vector parameters of those collections, same keys */
    CORE::CString blendMode;                    /**< BLEND_Opaque, BLEND_Masked, ..., empty when not stated: opaque */
    CORE::CString shadingModel;                 /**< MSM_DefaultLit, ..., empty when not stated */
    CORE::CString materialDomain;               /**< MD_Surface, MD_DeferredDecal, ..., empty when not stated: a surface; from the master material, an instance does not override it */
    CORE::CString decalBlendMode;               /**< DBM_Translucent, DBM_DBuffer_ColorNormalRoughness, ..., empty when not stated: translucent */
    bool twoSided;
    Float64 opacityMaskClipValue;
    bool hasTwoSided;
    bool hasClipValue;
    CORE::CString translucencyLightingMode;     /**< TLM_VolumetricNonDirectional, TLM_SurfacePerPixelLighting, ..., empty when not stated: TLM_VolumetricNonDirectional */
    CORE::CString refractionMode;               /**< RM_IndexOfRefraction, RM_PixelNormalOffset, ... (RefractionMethod of UE 5), empty when not stated */
    CORE::CString subsurfaceProfile;            /**< object path of the subsurface profile of the material or of the instance that overrides it, empty: none */
    bool tangentSpaceNormal;                    /**< bTangentSpaceNormal of the master, true unless it says false */
    bool ditherOpacityMask;                     /**< DitherOpacityMask of the master */
    bool fullyRough;                            /**< bFullyRough of the master */
    UInt32 numCustomizedUVs;                    /**< NumCustomizedUVs of the master, 0 .. 8: the inputs CustomizedUVs0 .. n-1 are active, 0 when not stored */
    CUnrealMaterialGraph graph;                 /**< the expressions of the master material, empty when the chain ends before it */
    TTextureMap atlasPaths;                     /**< the parameter key of a curve atlas row parameter to the object path of the atlas texture its value selects a row of */
    TScalarMap atlasRows;                       /**< the same keys to the texture coordinate v of the centre of the row: (row + 0.5) / TextureHeight */
    SLayerStack layerStack;                     /**< the stack of the instance nearest to the material that sets one, empty: the stack of the MaterialAttributeLayers expression */

    bool HasScalar( const CORE::CString& parameter ) const;
    bool HasColour( const CORE::CString& parameter ) const;
    bool HasTexture( const CORE::CString& parameter ) const;
    bool HasSwitch( const CORE::CString& parameter ) const;

    /**
     *  The key of a parameter in scalars, colours, textures and switches: the name for a global parameter (association
     *  GlobalParameter or none), "name@L<index>" for a parameter of material layer 'index', "name@B<index>" for one of
     *  the blend of that layer. 'association' is the EMaterialParameterAssociation value with or without the enum prefix.
     */
    static CORE::CString ParameterKey( const CORE::CString& name, const CORE::CString& association, Int32 index );

    /**
     *  Reads a layer stack from the decoded properties of an FMaterialLayersFunctions (or its runtime part): the arrays
     *  Layers and Blends of object references, and LayerStates when it is there, directly or in EditorOnly / EditorOnlyData.
     *  False when the properties hold no layers.
     */
    static bool ReadLayerStack( const CORE::CDataNode& layers, SLayerStack& stack );

    /** The key of a parameter of a collection in collectionScalars and collectionColours */
    static CORE::CString CollectionKey( const CORE::CString& collectionPath, const CORE::CString& parameter );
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

#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALRESOLVEDMATERIAL_H ? */
