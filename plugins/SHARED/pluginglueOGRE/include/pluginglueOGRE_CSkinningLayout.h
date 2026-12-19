/*
 *  pluginglueOGRE: The vertex layout and the limits of the skinning with more than four influences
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

#ifndef GUCEF_PLUGINGLUE_OGRE_CSKINNINGLAYOUT_H
#define GUCEF_PLUGINGLUE_OGRE_CSKINNINGLAYOUT_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_MACROS_H
#include "pluginglueOGRE_macros.h"
#define GUCEF_PLUGINGLUE_OGRE_MACROS_H
#endif /* GUCEF_PLUGINGLUE_OGRE_MACROS_H ? */

namespace Ogre { class VertexDeclaration; }

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace PLUGINGLUE {
namespace OGRE {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  The vertex layout of meshes that GUCEF_Skinning (CGucefSkinningSubRenderState) draws, and its limits. The mesh cooker, the
 *  shader state and the palette updater take these rules from here.
 *
 *  A vertex has up to MaxInfluences (16) influences, taken in groups of four. Every influence is a global bone handle (the
 *  handle of the bone in the skeleton, which is also the index of the matrix of the bone in the palette of the entity) and a
 *  weight; the weights of a vertex add up to one. The first group of four is in the blend elements of the vertex:
 *  VES_BLEND_INDICES as VET_USHORT4 (the handles) and VES_BLEND_WEIGHTS as VET_FLOAT4. The groups after it are in texture
 *  coordinate sets, two per group in the order of 'sets' (CSkinningLayout::ChooseExtraSets): the handles as VET_USHORT4
 *  then the weights as VET_FLOAT4. A slot that a vertex does not use has weight 0 (and handle 0). A mesh with these
 *  elements has no Ogre bone assignments: Ogre's own blend indices are the 8 bit indices of the map of a submesh, which a
 *  skeleton of more than 256 bones cannot address, and its 4 weight limit cannot hold the influences.
 *
 *  A group that no vertex of the submesh uses is not in the vertex. A submesh with at most four influences per vertex has
 *  the first group only and no texture coordinate sets for it.
 *
 *  The sets are the free sets: those at or above the texture coordinate sets of the material, without TangentSet. The
 *  OpenGL 3+ render system gives the texture coordinate sets the vertex attributes 8 to 15 and the tangent attribute 14
 *  (set 6), so set 6 stays free of influences whether the mesh has tangents or not (set 7 shares attribute 15 with the
 *  binormal, which meshes of the cooker do not have). Up to 4, 8, 12 and 16 influences take 0, 2, 4 and 6 sets, so a mesh
 *  with 16 influences has room for one texture coordinate set (1 to 5 and 7 are free), one with 12 for three and one with 8
 *  for five; a mesh with up to 4 influences is not limited. A mesh that has less room is refused by name by the mesh cooker.
 */
class GUCEF_PLUGINGLUE_OGRE_EXPORT_CPP CSkinningLayout
{
    public:

    enum
    {
        MaxInfluences = 16,         /**< the influences of one vertex */
        InfluencesPerGroup = 4,     /**< the influences in the elements of one group */
        MaxBones = 1024,            /**< the bones of one skeleton that the palette holds (OGRE_MAX_SKELETON_BONES) */
        MaxTexCoordSets = 8,        /**< the texture coordinate sets of a vertex */
        TangentSet = 6              /**< the set whose attribute the tangent takes in the OpenGL 3+ render system */
    };

    typedef GUCEF::vector< UInt32 > TSetVector;

    /** The groups of four that 'influences' influences take, 1 for 0 to 4 and 4 for 13 to 16; 0 above MaxInfluences */
    static UInt32 GetGroupCount( UInt32 influences );

    /** The texture coordinate sets that 'influences' influences take: two per group after the first */
    static UInt32 GetExtraSetCount( UInt32 influences );

    /**
     *  Chooses the sets for the groups after the first of a mesh with 'textureSets' texture coordinate sets: the lowest
     *  free sets from 'textureSets' up, without TangentSet. False (and 'problem' with the reason) when 'influences' is above
     *  MaxInfluences or there are too few free sets; 'sets' is empty for up to four influences.
     */
    static bool ChooseExtraSets( UInt32 textureSets, UInt32 influences, TSetVector& sets, CORE::CString& problem );

    /** Whether 'sets' can be the sets of 'influences' influences: the right count, each below MaxTexCoordSets, no duplicate, not TangentSet when 'withTangents' */
    static bool IsValidSets( UInt32 influences, const TSetVector& sets, bool withTangents, CORE::CString& problem );

    /**
     *  Whether a vertex declaration has the vertex layout of GUCEF_Skinning: VES_BLEND_INDICES as VET_USHORT4 and
     *  VES_BLEND_WEIGHTS as VET_FLOAT4 (Ogre's own blend indices are 8 bit)
     */
    static bool HasLayout( const Ogre::VertexDeclaration& declaration );

    /** The sets as a script value: the numbers separated by spaces ("3 4 5 7"); empty for none */
    static CORE::CString ToString( const TSetVector& sets );

    /** Reads what ToString() writes (numbers separated by spaces and/or commas); false for anything else */
    static bool Parse( const CORE::CString& text, TSetVector& sets );

    private:

    CSkinningLayout( void );
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace OGRE */
}; /* namespace PLUGINGLUE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_PLUGINGLUE_OGRE_CSKINNINGLAYOUT_H ? */
