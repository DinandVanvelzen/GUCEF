/*
 *  AssetConverterLib: reduces the loose cards of foliage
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

#ifndef ASSETCONVERTERLIB_CFOLIAGECARDREDUCER_H
#define ASSETCONVERTERLIB_CFOLIAGECARDREDUCER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_GEOMETRY_CTKDTREE_H
#include "gucefGEOMETRY_CTKdTree.h"
#define GUCEF_GEOMETRY_CTKDTREE_H
#endif /* GUCEF_GEOMETRY_CTKDTREE_H ? */

#ifndef ASSETCONVERTERLIB_CASSETSUBMESH_H
#include "AssetConverterLib_CAssetSubMesh.h"
#define ASSETCONVERTERLIB_CASSETSUBMESH_H
#endif /* ASSETCONVERTERLIB_CASSETSUBMESH_H ? */

#ifndef ASSETCONVERTERLIB_CMESHSIMPLIFYSETTINGS_H
#include "AssetConverterLib_CMeshSimplifySettings.h"
#define ASSETCONVERTERLIB_CMESHSIMPLIFYSETTINGS_H
#endif /* ASSETCONVERTERLIB_CMESHSIMPLIFYSETTINGS_H ? */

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
 *  Reduces the loose cards of a submesh: leaves, needles and blades of grass, each a few triangles that no other touches. The collapse of
 *  edges is no use for them: a quad has no edge to spare, so whole leaves go and the crown gets thin.
 *
 *  Here two leaves that are close to each other become one (leaf collapse): the larger one stays, at the mean place of both by their
 *  area, and grows until it covers what both did, CMeshSimplifySettings::maxCardScale at most. The pairs that change the least go first:
 *  small leaves, near each other, that face the same way. Cards of more triangles than a flat one needs are flattened before that.
 *
 *  A leaf that did not change keeps its vertices. One that did gets vertices of its own behind those of the submesh: copies with every stream,
 *  influence and morph target, at their new places. The pairs do not depend on the target, so a coarser level goes on from a finer one.
 */
class ASSETCONVERTERLIB_PUBLIC_CPP CFoliageCardReducer
{
    public:

    typedef CAssetSubMesh::TUInt32Vector TUInt32Vector;

    static const UInt32 MaxCardTriangles = 32;  /**< a loose part of more triangles is no card */
    static const UInt32 MinCards = 32;          /**< fewer cards are not taken for foliage without being told */

    /**
     *  @param subMesh the vertices; they are read here only
     *  @param indices the triangles, with one vertex for those that are equal
     *  @param places per vertex the first vertex at its place (CMeshSimplifier::FindPlaces())
     *  @param isLeafMaterial whether the material is masked, blended or double sided
     */
    CFoliageCardReducer( const CAssetSubMesh& subMesh, const TUInt32Vector& indices, const TUInt32Vector& places, const CMeshSimplifySettings& settings, bool isLeafMaterial );

    ~CFoliageCardReducer();

    /** Whether the submesh is foliage by the settings; the other methods give its cards only then */
    bool IsFoliage( void ) const;

    UInt32 GetCardCount( void ) const;

    /** The triangles of the cards */
    UInt32 GetTriangleCount( void ) const;

    /** The triangles that belong to no card: stems and twigs */
    const TUInt32Vector& GetOtherIndices( void ) const;

    /**
     *  Reduces the cards from the full detail to 'targetTriangles' triangles; one card stays at least.
     *  @param maxDistance the largest distance of two cards that become one, 0 for no limit
     *  @param target the submesh, which gets the vertices of the cards that changed
     *  @param indices gets the triangles behind those it has
     *  @return the number of cards that stay
     */
    UInt32 Reduce( UInt32 targetTriangles, Float64 maxDistance, CAssetSubMesh& target, TUInt32Vector& indices ) const;

    private:

    typedef GEOMETRY::TFloat64KdTree3D TTree;
    typedef TTree::TPoint TPoint;

    class CCard
    {
        public:

        Float64 centre[ 3 ];
        Float64 normal[ 3 ];
        Float64 area;
        TUInt32Vector indices;          /**< its triangles */
        TUInt32Vector flatIndices;      /**< fewer triangles for the same card */
    };
    typedef GUCEF::vector< CCard > TCardVector;

    class CPair
    {
        public:

        Float64 cost;
        UInt32 first;
        UInt32 second;

        bool operator<( const CPair& other ) const;
    };
    typedef GUCEF::vector< CPair > TPairVector;

    CFoliageCardReducer( const CFoliageCardReducer& src );              /**< not implemented */
    CFoliageCardReducer& operator=( const CFoliageCardReducer& src );   /**< not implemented */

    void FindCards( const CAssetSubMesh& subMesh, const TUInt32Vector& indices, const TUInt32Vector& places );
    void MeasureCard( const CAssetSubMesh& subMesh, CCard& card ) const;
    void FlattenCards( const CAssetSubMesh& subMesh );

    TCardVector m_cards;
    TUInt32Vector m_otherIndices;
    UInt32 m_cardTriangles;
    Float32 m_maxCardScale;
    bool m_isFoliage;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETCONVERTER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETCONVERTERLIB_CFOLIAGECARDREDUCER_H ? */
