/*
 *  gucefMATERIAL: the plan of a material graph for a compiler that writes shader text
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

#ifndef GUCEF_MATERIAL_CMATERIALGRAPHSTAGEPLAN_H
#define GUCEF_MATERIAL_CMATERIALGRAPHSTAGEPLAN_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_MATERIAL_CMATERIALGRAPH_H
#include "gucefMATERIAL_CMaterialGraph.h"
#define GUCEF_MATERIAL_CMATERIALGRAPH_H
#endif /* GUCEF_MATERIAL_CMATERIALGRAPH_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace MATERIAL {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  What a compiler of an engine needs to write a CMaterialGraph as shader text, worked out once and in terms of no shader language:
 *  the nodes that a set of outputs needs in the order to write them, the inputs that these nodes read, and the parameters,
 *  collection entries and textures of the material with their places.
 *
 *  The plan has a copy of the graph with the same node ids, simplified:
 *  - a 'custom' node is the ops of its code when CMaterialGraphCustomCode can read it;
 *  - a node whose value depends on constants only is a 'const' node with the value of CMaterialGraphEvaluator, unless the value
 *    is not finite;
 *  - an 'if' node with constants for a and b is a 'swizzle' of the branch that they choose. A graph that has its static
 *    switches as constants gives a plan, and so a shader, for each combination.
 *  Nodes that nothing uses any more are in no list.
 *
 *  A pass takes the nodes of its outputs only: GetNodes() with "opacityMask" gives what a shadow map needs of a masked material.
 *
 *  The block of values: one array of floats with the parameters and after them the collection entries that some output uses. No value
 *  goes across the border of a group of four, so that a shader can read it from an array of float4. The layout follows from the
 *  graph alone: materials with equal graphs have equal layouts.
 */
class GUCEF_MATERIAL_PUBLIC_CPP CMaterialGraphStagePlan
{
    public:

    /** What the nodes of a pass read from outside of the graph: bits. The bits 0 to 7 are the UV sets */
    enum ENeed
    {
        NEED_UV0                = 1,
        NEED_UV_MASK            = 0xff,
        NEED_VERTEXCOLOUR       = 1 << 8,
        NEED_TIME               = 1 << 9,
        NEED_WORLDPOSITION      = 1 << 10,
        NEED_WORLDPOSITIONNOOFFSETS = 1 << 11,  /**< the position before the world position offset */
        NEED_CAMERAPOSITION     = 1 << 12,
        NEED_NORMAL             = 1 << 13,
        NEED_TANGENT            = 1 << 14,
        NEED_OBJECTMATRIX       = 1 << 15,      /**< the pivot and the orientation of the object included */
        NEED_OBJECTBOUNDS       = 1 << 16,
        NEED_VIEWMATRIX         = 1 << 17,
        NEED_SCREENPOSITION     = 1 << 18,
        NEED_PIXELDEPTH         = 1 << 19,
        NEED_SCENETEXTURES      = 1 << 20,      /**< the colour or the depth of the opaque scene */
        NEED_FACESIGN           = 1 << 21,
        NEED_INSTANCE           = 1 << 22,      /**< the random value and the fade factor of the object */
        NEED_VIEWSIZE           = 1 << 23,
        NEED_EXPOSURE           = 1 << 24,
        NEED_SUN                = 1 << 25,
        NEED_LIGHTVECTOR        = 1 << 26,
        NEED_DECALPOSITION      = 1 << 27,
        NEED_PARTICLE           = 1 << 28,      /**< particle colour and random value, dynamic parameters */
        NEED_DERIVATIVES        = 1 << 29,
        NEED_TEXTURES           = 1 << 30
    };

    /** A parameter or a collection entry in the block of values */
    class GUCEF_MATERIAL_PUBLIC_CPP SValue
    {
        public:

        CORE::CString name;             /**< the parameter; for a collection entry the parameter in the collection */
        CORE::CString collection;       /**< the resource of the collection; empty for a parameter of the graph */
        Int32 collectionIndex;          /**< the entry of "collections"; -1 for a parameter of the graph */
        UInt32 width;                   /**< 1 to 4 floats */
        UInt32 offset;                  /**< in floats from the start of the block */
        Float32 defaults[ 4 ];

        SValue( void );
    };
    typedef GUCEF::vector< SValue > TValueVector;

    /** A texture that some output uses */
    class GUCEF_MATERIAL_PUBLIC_CPP STexture
    {
        public:

        CORE::CString name;
        CORE::CString kind;             /**< "2d", "cube" or "2dArray" */
        CORE::CString defaultResource;
        CORE::CString address[ 2 ];     /**< "wrap", "clamp" or "mirror" */
        CORE::CString filter;           /**< "point", "linear" or "trilinear" */
        UInt32 anisotropy;              /**< 1 for none */
        bool srgb;
        UInt32 uvSets;                  /**< the bits of the UV sets that the coordinates of its samples read directly or through other nodes */
        bool inOpacityMask;             /**< the opacity mask needs it: it has to be there in shadow maps too */
        bool inVertexOutputs;           /**< an output of the vertex stage needs it */

        STexture( void );
    };
    typedef GUCEF::vector< STexture > TTextureVector;

    typedef GUCEF::vector< Int32 >          TNodeIdVector;
    typedef GUCEF::vector< CORE::CString >  TNameVector;

    CMaterialGraphStagePlan( void );

    ~CMaterialGraphStagePlan();

    /** Makes the plan of a graph. False with the reason when the graph is not valid */
    bool Build( const CMaterialGraph& graph, CORE::CString& problem );

    /** The simplified copy of the graph */
    const CMaterialGraph& GetGraph( void ) const;

    /** Why the plan has a 'custom' node; empty when it has none */
    const CORE::CString& GetCustomCodeProblem( void ) const;

    /** The nodes that the outputs of the list need, operands first, each once. Names that are not outputs of the graph are left out. 'needs' gets the ENeed bits */
    void GetNodes( const TNameVector& outputNames, TNodeIdVector& nodes, UInt32& needs ) const;

    /** The names of the outputs of the graph in one stage, in the order of CMaterialGraph::GetOutputNames() */
    void GetStageOutputs( CMaterialGraph::EStage stage, TNameVector& outputNames ) const;

    /** What one node reads from outside of the graph: ENeed bits */
    static UInt32 GetNeedsOfNode( const CMaterialGraph::SNode& node );

    /** Whether the value of an op follows from its operands and attributes alone, with a value on the CPU */
    static bool IsFoldable( Int32 op );

    /** The value of a node that is constant in the plan: up to four floats, the others 0. False for another node */
    bool GetConstant( Int32 node, Float32 value[ 4 ] ) const;

    /** The parameters, then the collection entries, that some output uses, in the order of their offsets */
    const TValueVector& GetValues( void ) const;

    /** The size of the block of values in floats, a multiple of 4 */
    UInt32 GetValueBlockSize( void ) const;

    /** The value of a 'param' or 'collectionParam' node; NULL for another node */
    const SValue* FindValueOfNode( Int32 node ) const;

    /** The textures that some output uses: first those that the opacity mask needs, then in the order of the graph */
    const TTextureVector& GetTextures( void ) const;

    /** The index in GetTextures() of the texture of a 'textureObject' node or of a node whose first operand is one; -1 for another node */
    Int32 GetTextureOfNode( Int32 node ) const;

    private:

    void Fold( void );
    void FoldBranch( UInt32 node );
    void CollectValues( const GUCEF::vector< bool >& used );
    void CollectTextures( const GUCEF::vector< bool >& used );
    void PlaceValue( SValue& value );

    private:

    CMaterialGraph m_graph;
    CORE::CString m_customCodeProblem;
    TValueVector m_values;
    TTextureVector m_textures;
    GUCEF::vector< Int32 > m_valueOfNode;       /**< for each node the index in m_values, -1 for none */
    GUCEF::vector< Int32 > m_textureOfNode;     /**< for each node the index in m_textures, -1 for none */
    GUCEF::vector< UInt32 > m_freeOffsets;      /**< while the values are placed: the first free float of each group of four */
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace MATERIAL */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_MATERIAL_CMATERIALGRAPHSTAGEPLAN_H ? */
