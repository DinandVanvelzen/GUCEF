/*
 *  gucefANIMATION: GUCEF module providing skeletal animation: skeletons, poses, clips and retargeting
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

#ifndef GUCEF_ANIMATION_CCLOTHDEFINITION_H
#define GUCEF_ANIMATION_CCLOTHDEFINITION_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CDATANODE_H
#include "CDataNode.h"
#define GUCEF_CORE_CDATANODE_H
#endif /* GUCEF_CORE_CDATANODE_H ? */

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef GUCEF_ANIMATION_MACROS_H
#include "gucefANIMATION_macros.h"
#define GUCEF_ANIMATION_MACROS_H
#endif /* GUCEF_ANIMATION_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ANIMATION {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  The data of one simulated garment (the form a cloth asset is cooked to) and its persistent form, a data node document
 *  (format "cloth", version 1, arrays as base64 little-endian text, see CDataNodeArrays) that Serialize() writes and
 *  Deserialize() reads, stored as "<name>.gupcloth.<codec>". A value type.
 *
 *  The simulation mesh: positions and normals (3 floats per vertex) in the reference pose of the skeleton, triangles
 *  (3 indices), optionally the flat 2D pattern (2 floats per pattern vertex, triangles of pattern vertices and the
 *  simulation vertex of every pattern vertex) for warp and weft. The skinning of the simulation vertices is
 *  'influences' pairs per vertex of a bone (an index into 'boneNames') and a weight. The tethers are compressed rows:
 *  the anchors of vertex v are tetherAnchors[ tetherStarts[ v ] .. tetherStarts[ v + 1 ] ) with their rest lengths.
 *
 *  The render mapping covers the vertices of the submeshes 'renderSubMeshes' of the mesh named 'renderMesh' (all of the mesh
 *  when the list is empty), in the order of the vertices of the submeshes. It is direct (renderToSim names the simulation vertex of each render vertex, RenderKinematic for
 *  a vertex that follows the skinned mesh) or by proxy: 'proxyInfluences' entries per render vertex, each a triangle
 *  of the simulation mesh and ProxyDataStride floats ( b0, b1, b2, offset along the triangle normal, weight ).
 *
 *  Weight maps hold one value per simulation vertex. A parameter has a value low, or low..high by the weight map it
 *  names (the vertex value 0 gives low, 1 gives high). The parameter names that the solver reads are listed at
 *  CClothSolver. The colliders are shapes in the frame of a bone.
 */
class GUCEF_ANIMATION_PUBLIC_CPP CClothDefinition
{
    public:

    typedef GUCEF::vector< Float32 > TFloat32Vector;
    typedef GUCEF::vector< UInt32 > TUInt32Vector;

    static const UInt32 ProxyDataStride = 5;
    static const UInt32 RenderKinematic = 0xFFFFFFFFu;
    static const UInt32 InvalidIndex = 0xFFFFFFFFu;

    /** The kind of the document: the file extension of the cooked asset (before the codec extension) */
    static const char* const FileExtension;

    /** The format name and the version of the data node document */
    static const char* const FormatName;
    static const UInt32 FormatVersion = 1;

    enum EColliderShape
    {
        COLLIDERSHAPE_SPHERE = 0 ,
        COLLIDERSHAPE_CAPSULE    ,      /**< the cylinder runs along the local Y axis, 'halfHeight' either side of the centre */
        COLLIDERSHAPE_BOX
    };
    typedef enum EColliderShape TColliderShape;

    /** A weight map. The layout of a map in the document */
    class GUCEF_ANIMATION_PUBLIC_CPP SWeightMap
    {
        public:

        CORE::CString name;
        TFloat32Vector values;

        SWeightMap( void );
    };

    /** A parameter. The layout of a parameter in the document */
    class GUCEF_ANIMATION_PUBLIC_CPP SParameter
    {
        public:

        CORE::CString name;
        Float32 low;
        Float32 high;
        CORE::CString weightMap;                        /**< empty: the value is 'low' everywhere */
        CORE::CString text;

        SParameter( void );
    };

    /** A collision shape in the frame of a bone. The layout of a collider in the document */
    class GUCEF_ANIMATION_PUBLIC_CPP SCollider
    {
        public:

        CORE::CString boneName;
        TColliderShape shape;
        Float32 position[ 3 ];                          /**< the centre in the frame of the bone */
        Float32 rotation[ 4 ];                          /**< xyzw, the orientation in the frame of the bone */
        Float32 radius;                                 /**< sphere and capsule */
        Float32 halfHeight;                             /**< capsule */
        Float32 halfExtents[ 3 ];                       /**< box */

        SCollider( void );
    };

    /** Everything the definition holds; the layout of the document */
    class GUCEF_ANIMATION_PUBLIC_CPP SContent
    {
        public:

        CORE::CString name;
        CORE::CString renderMesh;                       /**< the mesh whose vertices the render mapping covers; empty: not stated */
        TUInt32Vector renderSubMeshes;                  /**< the submeshes of 'renderMesh' the mapping covers, the render vertices are those of the submeshes in this order; empty: the whole mesh */

        TFloat32Vector simPositions;
        TFloat32Vector simNormals;
        TUInt32Vector simTriangles;
        TFloat32Vector simPatternPositions;
        TUInt32Vector simPatternTriangles;
        TUInt32Vector simPatternToSim;

        CORE::CString::StringVector boneNames;
        UInt32 influences;
        TUInt32Vector simBones;                         /**< 'influences' per simulation vertex, indices into boneNames */
        TFloat32Vector simWeights;

        TUInt32Vector tetherStarts;
        TUInt32Vector tetherAnchors;
        TFloat32Vector tetherLengths;

        bool isProxyMapping;
        TUInt32Vector renderToSim;
        UInt32 proxyInfluences;
        TUInt32Vector proxyTriangles;
        TFloat32Vector proxyData;

        GUCEF::vector< SWeightMap > weightMaps;
        GUCEF::vector< SParameter > parameters;
        GUCEF::vector< SCollider > colliders;

        SContent( void );
    };

    CClothDefinition( void );

    const SContent& GetContent( void ) const;

    /** Replaces the content; the definition is not checked, see IsValid() */
    void SetContent( const SContent& content );

    UInt32 GetSimVertexCount( void ) const;

    /** The render vertices the mapping covers */
    UInt32 GetRenderVertexCount( void ) const;

    /** The weight map or parameter with the name; InvalidIndex when there is none */
    UInt32 FindWeightMap( const CORE::CString& name ) const;
    UInt32 FindParameter( const CORE::CString& name ) const;

    /** Whether the sizes and indices agree; the problem tells the first rule that fails */
    bool IsValid( CORE::CString& problem ) const;

    /** Writes the document form; false when the lists do not fit 32 bits */
    bool Serialize( CORE::CDataNode& node ) const;

    /** Reads the document form that Serialize() writes; the definition is checked with IsValid() and left unchanged when that or the reading fails, the reason in 'problem' */
    bool Deserialize( const CORE::CDataNode& node, CORE::CString& problem );

    private:

    SContent m_content;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace ANIMATION */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ANIMATION_CCLOTHDEFINITION_H ? */
