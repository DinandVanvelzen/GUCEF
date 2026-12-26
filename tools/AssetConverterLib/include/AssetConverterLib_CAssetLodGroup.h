/*
 *  AssetConverterLib: a level of detail group of the intermediate model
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

#ifndef ASSETCONVERTERLIB_CASSETLODGROUP_H
#define ASSETCONVERTERLIB_CASSETLODGROUP_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef GUCEF_CORE_CDATANODE_H
#include "CDataNode.h"
#define GUCEF_CORE_CDATANODE_H
#endif /* GUCEF_CORE_CDATANODE_H ? */

#ifndef ASSETCONVERTERLIB_CMESHSIMPLIFYWEIGHTS_H
#include "AssetConverterLib_CMeshSimplifyWeights.h"
#define ASSETCONVERTERLIB_CMESHSIMPLIFYWEIGHTS_H
#endif /* ASSETCONVERTERLIB_CMESHSIMPLIFYWEIGHTS_H ? */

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
 *  A level of detail group, as MSFT_lod: the nodes of the levels, best first, each with the screen-relative height
 *  below which the next level takes over. A height below 0 means the source gives none; the LOD policy of the cooker
 *  decides then.
 *
 *  Levels that the source generates itself from another level (Unreal source models without a mesh description but with
 *  reduction settings) have no node: they are SGeneratedLevel entries. 'lodIndex' is the position of the level in the
 *  source (0 is the first level); the authored levels and the generated levels together are the levels of the source in
 *  the order of 'lodIndex'. A screen height below 0 means "computed": the source computes it itself
 *  ('autoScreenSize') or states none.
 *
 *  Serialization: the nodes of the levels depend on the scene, so the sidecar writes the levels itself; the rest of the
 *  group is SerializeSettings / DeserializeSettings.
 */
class ASSETCONVERTERLIB_PUBLIC_CPP CAssetLodGroup
{
    public:

    struct SLevel
    {
        UInt32 node;
        Float32 screenRelativeHeight;
    };
    typedef GUCEF::vector< SLevel > TLevelVector;

    /** A level the source generates by reduction of another level */
    class ASSETCONVERTERLIB_PUBLIC_CPP SGeneratedLevel
    {
        public:

        UInt32 lodIndex;                    /**< the position of the level in the source */
        Float32 screenRelativeHeight;       /**< below 0: not stated */
        Float32 percentTriangles;           /**< the part of the triangles of the base level that stays, 0..1 */
        Float32 percentVertices;            /**< the part of the vertices of the base level that stays, 0..1 */
        Float32 maxDeviation;               /**< the largest deviation the reduction may make, in the units of the source (0 for none) */
        Float32 pixelError;                 /**< the pixel error the source uses to compute the screen size of the level */
        UInt32 baseLevel;                   /**< the lodIndex of the level the reduction starts from */
        CORE::CString criterion;            /**< what ends the reduction: "triangles", "vertices" or "any" */
        CMeshSimplifyWeights weights;       /**< what the reduction weighs otherwise than the rules of the cooker have it */

        SGeneratedLevel( void );
    };
    typedef GUCEF::vector< SGeneratedLevel > TGeneratedVector;

    CORE::CString m_name;
    TLevelVector m_levels;
    TGeneratedVector m_generated;
    bool m_autoScreenSize;                    /**< the source computes the screen sizes of the levels from their deviation */
    CORE::CString m_sourceGroup;              /**< the LOD group (a named setting) of the source asset, empty for none */
    bool m_nanite;                            /**< the source renders the mesh with continuous detail (Nanite) */
    CORE::CDataNode m_extras;                 /**< the settings of the continuous detail as the source states them */

    CAssetLodGroup( void );

    void AddLevel( UInt32 node, Float32 screenRelativeHeight );

    /** The number of levels of the source: authored plus generated */
    UInt32 GetSourceLevelCount( void ) const;

    /** Whether the group holds anything beyond its authored levels */
    bool HasGeneration( void ) const;

    /** Writes everything except the levels: "generated", "autoScreenSize", "sourceGroup", "nanite", "extras" */
    void SerializeSettings( CORE::CDataNode& group ) const;

    /** Reads what SerializeSettings wrote; keys that are absent keep their values */
    void DeserializeSettings( const CORE::CDataNode& group );
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETCONVERTER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETCONVERTERLIB_CASSETLODGROUP_H ? */
