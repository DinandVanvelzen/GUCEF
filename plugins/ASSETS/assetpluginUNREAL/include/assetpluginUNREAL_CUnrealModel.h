/*
 *  assetpluginUNREAL: The BSP model of a level read from an editor package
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

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALMODEL_H
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALMODEL_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALPACKAGE_H
#include "assetpluginUNREAL_CUnrealPackage.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALPACKAGE_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALPACKAGE_H ? */

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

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
 *  The BSP model of a level (the Model export whose outer is the Level, named by the ModelComponents): the plane nodes with their
 *  vertex runs, the surfaces with their material and texture vectors, the vertex pool and the vertex buffer. Positions are in the
 *  space of the level in the source system (centimetres, Z up, left handed). A node with at least 3 vertices is a convex polygon
 *  that is drawn as the triangle fan ( 0, k, k-1 ) for k = 2 .. numVertices-1, which is the front face in the index convention of
 *  the source (CUnrealStaticMeshConverter::TurnsTriangles()). The texture coordinate of a vertex is
 *  dot( P - Points[ surf.pBase ], Vectors[ surf.vTextureU ] ) / 100, the V one with vTextureV.
 */
class GUCEF_ASSETPLUGIN_UNREAL_EXPORT_CPP CUnrealModel
{
    public:

    /** A plane node of the BSP tree: the plane, the surface and the run of vertices of the polygon of the node */
    class GUCEF_ASSETPLUGIN_UNREAL_EXPORT_CPP SNode
    {
        public:

        Float32 plane[ 4 ];
        Int32 iVertPool;                    /**< index of the first vertex of the polygon in 'verts' (pool of vertex references) */
        Int32 iSurf;                        /**< index in 'surfs' */
        Int32 iVertexIndex;                 /**< index of the first vertex of the polygon in the vertex buffer 'vertices' */
        UInt32 componentIndex;              /**< the ModelComponent that draws the node */
        UInt32 componentNodeIndex;
        Int32 componentElementIndex;        /**< the element (one material) of the component */
        UInt32 numVertices;
        UInt32 flags;                       /**< NodeFlags */

        SNode( void );
    };

    /** A surface of the model: its material, the polygon flags (EPolyFlags) and the base point and vectors of its texture mapping, as indices in 'points' and 'vectors' */
    class GUCEF_ASSETPLUGIN_UNREAL_EXPORT_CPP SSurf
    {
        public:

        CORE::CString materialPath;         /**< object path; empty: the engine default surface material */
        UInt32 polyFlags;
        Int32 pBase;
        Int32 vNormal;
        Int32 vTextureU;
        Int32 vTextureV;
        CORE::CString actorName;            /**< the brush actor that made the surface; empty when none */

        SSurf( void );
    };

    /** A vertex of the vertex buffer, in the layout of the engine */
    class GUCEF_ASSETPLUGIN_UNREAL_EXPORT_CPP SVertex
    {
        public:

        Float32 position[ 3 ];
        Float32 tangentX[ 3 ];
        Float32 tangentZ[ 4 ];
        Float32 uv[ 2 ];
        Float32 lightMapUv[ 2 ];            /**< the ShadowTexCoord of the vertex */

        SVertex( void );
    };

    /** One element of a ModelComponent: the nodes that share a material and the id of the light map data of the element */
    class GUCEF_ASSETPLUGIN_UNREAL_EXPORT_CPP SElement
    {
        public:

        CORE::CString mapBuildDataId;       /**< the MapBuildDataId as 32 hex digits; empty when the element has none */
        CORE::CString materialPath;
        GUCEF::vector< UInt16 > nodes;      /**< indices of the nodes of the component */

        SElement( void );
    };

    /** A ModelComponent: a part of the model that is drawn as one mesh */
    class GUCEF_ASSETPLUGIN_UNREAL_EXPORT_CPP SComponent
    {
        public:

        Int32 exportIndex;                  /**< the export of the ModelComponent in its package, -1 when not set */
        Int32 componentIndex;               /**< the index nodes name in 'componentIndex' */
        GUCEF::vector< SElement > elements;
        GUCEF::vector< UInt16 > nodes;
        bool hasLegacyLightMaps;            /**< the element light maps are stored inline (engine versions before MapBuildDataSeparatePackage): not read */

        SComponent( void );
    };

    CORE::CString name;
    Float64 boundsOrigin[ 3 ];
    Float64 boundsExtent[ 3 ];
    Float64 boundsRadius;
    GUCEF::vector< Float32 > vectors;       /**< 3 per vector */
    GUCEF::vector< Float32 > points;        /**< 3 per point */
    GUCEF::vector< SNode > nodes;
    GUCEF::vector< SSurf > surfs;
    GUCEF::vector< SVertex > vertices;
    GUCEF::vector< SComponent > components;

    CUnrealModel( void );

    /** The number of triangles the fans of the nodes make */
    UInt32 GetTriangleCount( void ) const;

    /** Whether the model holds no nodes */
    bool IsEmpty( void ) const;

    /** Removes everything and restores the defaults */
    void Clear( void );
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

#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALMODEL_H ? */
