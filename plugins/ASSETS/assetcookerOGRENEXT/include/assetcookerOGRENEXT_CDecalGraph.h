/*
 *  assetcookerOGRENEXT: the picture that the material graph of a decal makes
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

#ifndef GUCEF_ASSETCOOKER_OGRENEXT_CDECALGRAPH_H
#define GUCEF_ASSETCOOKER_OGRENEXT_CDECALGRAPH_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_MATERIAL_CMATERIALGRAPHEVALUATOR_H
#include "gucefMATERIAL_CMaterialGraphEvaluator.h"
#define GUCEF_MATERIAL_CMATERIALGRAPHEVALUATOR_H
#endif /* GUCEF_MATERIAL_CMATERIALGRAPHEVALUATOR_H ? */

#ifndef ASSETCONVERTERLIB_CASSETDECAL_H
#include "AssetConverterLib_CAssetDecal.h"
#define ASSETCONVERTERLIB_CASSETDECAL_H
#endif /* ASSETCONVERTERLIB_CASSETDECAL_H ? */

#ifndef ASSETCONVERTERLIB_CASSETSCENE_H
#include "AssetConverterLib_CAssetScene.h"
#define ASSETCONVERTERLIB_CASSETSCENE_H
#endif /* ASSETCONVERTERLIB_CASSETSCENE_H ? */

#ifndef GUCEF_ASSETCOOKER_OGRENEXT_MACROS_H
#include "assetcookerOGRENEXT_macros.h"
#define GUCEF_ASSETCOOKER_OGRENEXT_MACROS_H
#endif /* GUCEF_ASSETCOOKER_OGRENEXT_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETCOOKER {
namespace OGRENEXT {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  Runs the material graph of a decal on the CPU for the points of its picture. The decals of OgreNext have no shader of their own: the values of
 *  the graph go into the array textures that CDecalArrayCook makes.
 *
 *  What a point of the picture gives the graph:
 *  - every UV set: the coordinates of the decal, which run from 0 to 1 over its box, with its scale and offset. v runs down;
 *  - the world position: the one on the middle plane of the box, which is where the surface under the decal is expected;
 *  - the normal, the tangent and the size of the box, and the position of the node for decalPosition and objectPosition;
 *  - the inputs that change while the application runs (time, camera, view, sun, instances) have the values of
 *    MATERIAL::CMaterialGraphEvaluator::SContext at the start, with the camera in front of the decal. GetFixedInputs() names them.
 */
class GUCEF_ASSETCOOKER_OGRENEXT_EXPORT_CPP CDecalGraph
{
    public:

    typedef MATERIAL::CMaterialGraphEvaluator::CITextureSampler TSampler;
    typedef MATERIAL::CMaterialGraphEvaluator::SContext TContext;

    /** The sampler has to outlive this object */
    explicit CDecalGraph( TSampler& sampler );

    ~CDecalGraph();

    /** Takes the graph. False with the reason when it cannot be run: it is not valid, reads the scene behind the surface, or has a node without a value on the CPU */
    bool Create( const MATERIAL::CMaterialGraph& graph, CORE::CString& problem );

    /** Sets a parameter of the graph, or the value of an entry of its collections */
    void SetParameter( const CORE::CString& name, const Float32* values, UInt32 count );
    void SetCollectionValue( UInt32 entry, const Float32* values, UInt32 count );

    /** Puts the decal on a node of the scene */
    void SetPlace( const ASSETCONVERTER::CAssetDecal& decal, const ASSETCONVERTER::CAssetScene& scene, UInt32 node );

    /** Whether the values depend on the place of the decal */
    bool DependsOnPlace( void ) const;

    /** The inputs of the graph that change while the application runs, and that the picture has one value of */
    const CORE::CString::StringVector& GetFixedInputs( void ) const;

    /** What of the surface the graph has outputs for: bits of ASSETCONVERTER::CAssetDecal::EAffects */
    UInt32 GetAffects( void ) const;

    /** The base colour in linear light with the opacity in the last value, at a point of the decal: 0 to 1, v runs down */
    void GetColour( Float32 u, Float32 v, Float32 rgba[ 4 ] );

    /** The normal in the space of the decal: x along u, y against v */
    void GetNormal( Float32 u, Float32 v, Float32 normal[ 3 ] );

    void GetEmission( Float32 u, Float32 v, Float32 light[ 3 ] );

    /** The mean roughness and metalness of the decal, each point by its opacity */
    void GetSurface( Float32& roughness, Float32& metalness );

    /** What the graph met while it ran, such as a texture that is not there */
    const CORE::CString::StringSet& GetProblems( void ) const;

    private:

    void SetPoint( Float32 u, Float32 v );
    bool GetOutput( const char* name, UInt32 count, Float32* values );
    Float32 GetOpacity( void );

    CDecalGraph( const CDecalGraph& src );              /**< not implemented */
    CDecalGraph& operator=( const CDecalGraph& src );   /**< not implemented */

    private:

    TSampler& m_sampler;
    MATERIAL::CMaterialGraph m_graph;
    MATERIAL::CMaterialGraphEvaluator* m_evaluator;
    TContext m_context;
    MATH::TFloat32Vector3D m_origin;                    /**< the world position of the upper left corner */
    MATH::TFloat32Vector3D m_along;                     /**< the way along u and along v */
    MATH::TFloat32Vector3D m_down;
    Float32 m_uvScale[ 2 ];
    Float32 m_uvOffset[ 2 ];
    bool m_dependsOnPlace;
    CORE::CString::StringVector m_fixedInputs;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace OGRENEXT */
}; /* namespace ASSETCOOKER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ASSETCOOKER_OGRENEXT_CDECALGRAPH_H ? */
