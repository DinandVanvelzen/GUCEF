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

#ifndef GUCEF_ANIMATION_CHAIRSTRANDSDEFINITION_H
#define GUCEF_ANIMATION_CHAIRSTRANDSDEFINITION_H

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
 *  The strands of a groom as the runtime holds them (the form a hair asset is cooked to): groups of strands, their binding to
 *  a skinned mesh and the levels of detail that draw strands. The persistent form is a data node document (format "hair",
 *  version 1, arrays as base64 little-endian text, see CDataNodeArrays) that Serialize() writes and Deserialize() reads, stored
 *  as "<name>.guphair.<codec>". A value type.
 *
 *  A group holds the strands of one set of hair settings. Its points lie in one list; strand s owns the points
 *  strandFirstPoint[ s ] .. strandFirstPoint[ s ] + strandPointCount[ s ] - 1, in order from root to tip. Point data: 'points'
 *  3 floats, 'widths' 1 float (empty: every point has 'width' when 'widthOverride' is set) and 'colours' 3 floats (empty: no
 *  per point colour). Strand data: 'rootUVs' 2 floats (empty: none) and 'guide' flags (empty: no strand is a guide). A guide
 *  strand drives the simulation and is not drawn.
 *
 *  The binding: the strands are bound to the triangles of the submesh 'bindSubMesh' of the mesh named 'bindMesh'. Per strand the
 *  triangle of its root ('bindTriangles', an index into the triangle list of that submesh), the barycentric coordinates of the
 *  root in it ('bindBarycentrics', 3 floats) and 'bindInfluences' skin joints with weights ('bindJoints' indices into
 *  'boneNames', 'bindWeights'), the blend of the joints of the triangle corners. The binding lists are empty for a groom that is
 *  not bound (then 'bindMesh' is empty too).
 *
 *  A level of detail keeps a fraction of the strands and a fraction of the points of every strand. The fractions mean:
 *    - strands: 'curveDecimation' of the drawn (non guide) strands of a group stay: the count is the fraction of the strand count
 *      rounded to the nearest whole number, never less than 1 for a fraction above 0 (KeptStrandCount()); the strands that stay
 *      are spread uniformly over the strand list (GetLodStrands()). Guide strands are not drawn and are not thinned.
 *    - points: 'vertexDecimation' of the points of every strand stay: the count is the fraction of the point count rounded to
 *      the nearest whole number, never less than 2 (root and tip) and never more than the strand holds (KeptPointCount()); the
 *      points that stay are spread uniformly over the strand, root and tip included (GetLodStrandPoints()).
 *  The selection by importance that an authoring tool may apply is not reproduced: the source levels give the two fractions and
 *  this class defines which strands and points they keep. 'thicknessScale' multiplies the strand width at the level, 'visible'
 *  false hides the level, 'screenSize' is the projected size (fraction of the screen height) from which the level applies down to
 *  the next one, 'angularThreshold' (degrees) is carried as authored. Only levels that draw strands are part of the definition
 *  ('sourceLod' is the index of the level in the source list); a level that draws cards or meshes is a scene mesh and is
 *  refused by name when a document names it (Deserialize()).
 *
 *  The simulation and guide interpolation settings of a group are carried as data nodes ('physics', 'interpolation'); the
 *  definition does not interpret them.
 */
class GUCEF_ANIMATION_PUBLIC_CPP CHairStrandsDefinition
{
    public:

    typedef GUCEF::vector< Float32 > TFloat32Vector;
    typedef GUCEF::vector< UInt32 > TUInt32Vector;
    typedef GUCEF::vector< UInt8 > TUInt8Vector;

    static const UInt32 InvalidIndex = 0xFFFFFFFFu;

    /** The kind of the document: the file extension of the cooked asset (before the codec extension) */
    static const char* const FileExtension;

    /** The format name and the version of the data node document */
    static const char* const FormatName;
    static const UInt32 FormatVersion = 1;

    /** One level of detail that draws strands */
    class GUCEF_ANIMATION_PUBLIC_CPP SLod
    {
        public:

        Float32 screenSize;
        Float32 curveDecimation;                        /**< the fraction of the drawn strands of a group that stays */
        Float32 vertexDecimation;                       /**< the fraction of the points of a strand that stays */
        Float32 angularThreshold;                       /**< degrees, as authored */
        Float32 thicknessScale;
        bool visible;
        UInt32 sourceLod;                               /**< the index of the level in the source list */

        SLod( void );
    };

    /** The strands of one set of hair settings */
    class GUCEF_ANIMATION_PUBLIC_CPP SGroup
    {
        public:

        CORE::CString name;
        CORE::CString material;                         /**< the name of the material of the group; empty: none */
        Float32 width;                                  /**< strand width in scene units; the width of every point when 'widthOverride' */
        bool widthOverride;
        Float32 rootScale;                              /**< multiplier of the width at the root */
        Float32 tipScale;                               /**< multiplier of the width at the tip */
        Float32 shadowDensity;                          /**< strength of the shadows of the group, cast and received: 1 as solid strands, 0 none (the HairShadowDensity of the source grooms); a value outside 0..1 is clamped by the renderer */

        TUInt32Vector strandFirstPoint;
        TUInt32Vector strandPointCount;
        TFloat32Vector rootUVs;                         /**< 2 per strand, or none */
        TUInt8Vector guide;                             /**< 1 per strand: 0 drawn strand, 1 guide; or none */
        TFloat32Vector points;                          /**< 3 per point */
        TFloat32Vector widths;                          /**< 1 per point, or none */
        TFloat32Vector colours;                         /**< 3 per point, or none */

        TUInt32Vector bindTriangles;                    /**< 1 per strand, or none */
        TFloat32Vector bindBarycentrics;                /**< 3 per strand */
        UInt32 bindInfluences;
        TUInt32Vector bindJoints;                       /**< 'bindInfluences' per strand, indices into 'boneNames' */
        TFloat32Vector bindWeights;                     /**< the weights of 'bindJoints' */

        CORE::CDataNode physics;
        CORE::CDataNode interpolation;

        SGroup( void );
    };

    /** Everything the definition holds; the layout of the document */
    class GUCEF_ANIMATION_PUBLIC_CPP SContent
    {
        public:

        CORE::CString name;
        CORE::CString nodeName;                         /**< the node the groom sits on (a head joint or the character root); empty: none */
        CORE::CString bindMesh;                         /**< the mesh whose triangles the binding refers to; empty: not bound */
        Int32 bindSubMesh;                              /**< the submesh of 'bindMesh'; -1: none */
        CORE::CString::StringVector boneNames;          /**< the joints of the skin that 'bindJoints' index */
        CORE::CString bakedTexture;                     /**< the name of the baked groom texture of the low levels; empty: none */
        UInt32 bakedTextureMinLod;                      /**< the first level that shows the baked texture on the head material */
        CORE::CString basisType;                        /**< the curve basis of the source; empty: linear */
        CORE::CString curveType;
        GUCEF::vector< SGroup > groups;
        GUCEF::vector< SLod > lods;

        SContent( void );
    };

    CHairStrandsDefinition( void );

    const SContent& GetContent( void ) const;

    /** Replaces the content; the definition is not checked, see IsValid() */
    void SetContent( const SContent& content );

    /** The strands of all groups, the points of all groups */
    UInt32 GetStrandCount( void ) const;
    UInt32 GetPointCount( void ) const;

    /** Whether the strands are bound to a mesh */
    bool IsBound( void ) const;

    /** The group with the name; InvalidIndex when there is none */
    UInt32 FindGroup( const CORE::CString& name ) const;

    /** Whether the sizes and indices agree; the problem tells the first rule that fails */
    bool IsValid( CORE::CString& problem ) const;

    /** The number of strands (of 'count' drawn strands) and points (of a strand of 'count' points) that a fraction keeps, as described above */
    static UInt32 KeptStrandCount( UInt32 count, Float32 fraction );
    static UInt32 KeptPointCount( UInt32 count, Float32 fraction );

    /** The drawn (non guide) strands of the group, ascending strand indices */
    bool GetDrawnStrands( UInt32 group, TUInt32Vector& strands ) const;

    /** The guide strands of the group, ascending strand indices */
    bool GetGuideStrands( UInt32 group, TUInt32Vector& strands ) const;

    /** The drawn strands of the group that the level keeps, ascending strand indices; false for a group or level that does not exist */
    bool GetLodStrands( UInt32 group, UInt32 lod, TUInt32Vector& strands ) const;

    /** The points of the strand that the level keeps: indices into the point list of the group, root to tip; false for a group, strand or level that does not exist */
    bool GetLodStrandPoints( UInt32 group, UInt32 strand, UInt32 lod, TUInt32Vector& points ) const;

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

#endif /* GUCEF_ANIMATION_CHAIRSTRANDSDEFINITION_H ? */
