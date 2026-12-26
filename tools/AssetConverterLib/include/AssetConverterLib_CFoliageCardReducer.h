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
 *  edges over a whole mesh is no use for them: a quad has no edge to spare, so whole leaves go and the crown gets thin.
 *
 *  Here every card stays at its place and with its size, and only gets fewer triangles of its own. Layers that lie on each other with the same
 *  texture are one layer to the eye, so the copies go first and at no cost. Then a curved or cut out card is reduced within its outline, its
 *  front and its back the same way, and the steps that change the least for the triangles they save go first.
 *
 *  When every card has its fewest triangles the reduction ends, also above the target. Fewer triangles need a level of another kind:
 *  CFoliageClusterBuilder. The vertices of the submesh stay as they are.
 */
class ASSETCONVERTERLIB_PUBLIC_CPP CFoliageCardReducer
{
    public:

    typedef CAssetSubMesh::TUInt32Vector TUInt32Vector;

    /** What is known of the material of the submesh */
    enum EMaterial
    {
        MATERIAL_SOLID ,    /**< opaque: no foliage unless the settings say so */
        MATERIAL_CUT_OUT ,  /**< masked or double sided */
        MATERIAL_BLENDED ,  /**< every layer adds to the picture */
        MATERIAL_UNKNOWN    /**< the scene does not have it: the shape decides */
    };

    static const UInt32 MaxCardTriangles = 256; /**< a loose part of more triangles is no card */
    static const UInt32 MaxOpenTriangles = 32;  /**< a part of more triangles has to be a sheet, to have an open edge is not enough: a twig has one too */
    static const UInt32 MinCards = 32;          /**< fewer cards are not taken for foliage without being told */

    /**
     *  @param subMesh the vertices; they are read here only
     *  @param indices the triangles, with one vertex for those that are equal
     *  @param places per vertex the first vertex at its place (CMeshSimplifier::FindPlaces())
     */
    CFoliageCardReducer( const CAssetSubMesh& subMesh, const TUInt32Vector& indices, const TUInt32Vector& places, const CMeshSimplifySettings& settings, EMaterial material );

    ~CFoliageCardReducer();

    /** Whether the submesh is foliage by the settings; the other methods give its cards only then */
    bool IsFoliage( void ) const;

    UInt32 GetCardCount( void ) const;

    /** The triangles of the cards */
    UInt32 GetTriangleCount( void ) const;

    /** The triangles of the cards without the copies that lie on another one */
    UInt32 GetDistinctTriangleCount( void ) const;

    /** The triangles that belong to no card: stems and twigs */
    const TUInt32Vector& GetOtherIndices( void ) const;

    /**
     *  Reduces the cards from the full detail to 'targetTriangles' triangles, or as near to it as the cards allow.
     *  @param maxDistance the largest distance of a card to its full detail, 0 for no limit
     *  @param indices gets the triangles behind those it has
     *  @return the number of triangles added
     */
    UInt32 Reduce( UInt32 targetTriangles, Float64 maxDistance, TUInt32Vector& indices ) const;

    /** The triangles of a card with its full detail */
    const TUInt32Vector& GetCardIndices( UInt32 card ) const;

    /** The mean place of a card by its area: 3 values */
    const Float64* GetCardCentre( UInt32 card ) const;

    /** The unit normal of a card, the mean of its triangles as one side */
    const Float64* GetCardNormal( UInt32 card ) const;

    /** The area of all layers of a card that can be told apart */
    Float64 GetCardArea( UInt32 card ) const;

    private:

    /** A card with fewer triangles */
    class CStep
    {
        public:

        Float64 error;                  /**< the distance to the full card */
        TUInt32Vector indices;
    };
    typedef GUCEF::vector< CStep > TStepVector;

    class CCard
    {
        public:

        Float64 centre[ 3 ];
        Float64 normal[ 3 ];
        Float64 area;                   /**< of all layers that can be told apart */
        TUInt32Vector indices;          /**< its triangles */
        TStepVector steps;              /**< from all layers that can be told apart to the fewest triangles */
    };
    typedef GUCEF::vector< CCard > TCardVector;

    /** The step of a card that follows another */
    class CStepChoice
    {
        public:

        Float64 cost;                   /**< the change per triangle that it saves */
        UInt32 card;
        UInt32 step;

        bool operator<( const CStepChoice& other ) const;
    };
    typedef GUCEF::vector< CStepChoice > TStepChoiceVector;

    CFoliageCardReducer( const CFoliageCardReducer& src );              /**< not implemented */
    CFoliageCardReducer& operator=( const CFoliageCardReducer& src );   /**< not implemented */

    void FindCards( const CAssetSubMesh& subMesh, const TUInt32Vector& indices, const TUInt32Vector& places, bool onlySheets );
    void MeasureCard( const CAssetSubMesh& subMesh, CCard& card ) const;
    void MakeSteps( const CAssetSubMesh& subMesh, const TUInt32Vector& places, bool hasCopies );

    TCardVector m_cards;
    TStepChoiceVector m_choices;        /**< the steps of all cards, the best first */
    TUInt32Vector m_otherIndices;
    UInt32 m_cardTriangles;
    UInt32 m_distinctTriangles;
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
