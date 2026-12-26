/*
 *  assetpluginUNREAL: A skeletal mesh as read from a package: bounds, material slots, skeleton and the LOD models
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

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALSKELETALMESH_H
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALSKELETALMESH_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALREFERENCESKELETON_H
#include "assetpluginUNREAL_CUnrealReferenceSkeleton.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALREFERENCESKELETON_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALREFERENCESKELETON_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALPACKAGEINDEX_H
#include "assetpluginUNREAL_CUnrealPackageIndex.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALPACKAGEINDEX_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALPACKAGEINDEX_H ? */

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
 *  The data of a skeletal mesh that the importer needs, in the units and axes of the engine: centimetres, Z up, left
 *  handed. The LOD models are the editor models of the package: per section the vertices with tangent basis, up to four
 *  UV sets, a colour and up to twelve bone influences, and the triangle indices of the whole LOD.
 */
class GUCEF_ASSETPLUGIN_UNREAL_EXPORT_CPP CUnrealSkeletalMesh
{
    public:

    static const UInt32 MaxUvSets = 4;
    static const UInt32 MaxInfluences = 12;

    /** One entry of the material slots: the material is an object reference of the package */
    class SMaterialSlot
    {
        public:

        CUnrealPackageIndex material;
        CORE::CString slotName;
        CORE::CString importedSlotName;
        Float32 uvDensities[ 4 ];
    };
    typedef GUCEF::vector< SMaterialSlot > TMaterialSlotVector;

    /** A vertex of an editor LOD model. The weights are 16 bit: 65535 is a weight of one */
    class SVertex
    {
        public:

        Float32 position[ 3 ];
        Float32 tangentX[ 3 ];
        Float32 tangentY[ 3 ];
        Float32 tangentZ[ 4 ];      /**< the normal, and in w the handedness of the tangent basis */
        Float32 uv[ MaxUvSets ][ 2 ];
        UInt8 colour[ 4 ];          /**< R, G, B, A */
        UInt16 bones[ MaxInfluences ];      /**< indices into the bone map of the section */
        UInt16 weights[ MaxInfluences ];
    };
    typedef GUCEF::vector< SVertex > TVertexVector;
    typedef GUCEF::vector< UInt16 > TUInt16Vector;
    typedef GUCEF::vector< UInt32 > TUInt32Vector;

    class SSection
    {
        public:

        UInt32 materialIndex;       /**< index of the material slot */
        UInt32 baseIndex;           /**< first index of the section in the indices of the LOD */
        UInt32 triangleCount;
        UInt32 baseVertexIndex;     /**< the indices of the LOD count vertices from the start of the first section */
        UInt32 maxInfluences;
        UInt32 clothVertexCount;    /**< vertices a cloth simulation of the source moves, 0 for a section without cloth; the bone weights hold for them as well */
        bool castShadow;
        bool disabled;
        TVertexVector vertices;
        TUInt16Vector boneMap;      /**< bone of the reference skeleton per local bone index */

        SSection( void )
            : materialIndex( 0 )
            , baseIndex( 0 )
            , triangleCount( 0 )
            , baseVertexIndex( 0 )
            , maxInfluences( 0 )
            , clothVertexCount( 0 )
            , castShadow( false )
            , disabled( false )
            , vertices()
            , boneMap()
        {}
    };
    typedef GUCEF::vector< SSection > TSectionVector;

    class SLod
    {
        public:

        TSectionVector sections;
        TUInt32Vector indices;
        TUInt16Vector activeBones;
        TUInt16Vector requiredBones;
        UInt32 uvSetCount;
        Float32 screenSize;         /**< the screen size from which this LOD is used, 0 when the mesh does not state it */

        SLod( void )
            : sections()
            , indices()
            , activeBones()
            , requiredBones()
            , uvSetCount( 0 )
            , screenSize( 0.0f )
        {}
    };
    typedef GUCEF::vector< SLod > TLodVector;

    /** The change of one vertex by a morph target; vertex counts across the sections of the LOD, from the start of the first section */
    class SMorphDelta
    {
        public:

        Float32 position[ 3 ];
        Float32 normal[ 3 ];
        UInt32 vertex;
    };
    typedef GUCEF::vector< SMorphDelta > TMorphDeltaVector;

    /** A morph target: the deltas per LOD model of the mesh. The editor packages hold them for LOD 0 only; a LOD whose data is stripped has an empty list */
    struct SMorphTarget
    {
        CORE::CString name;
        GUCEF::vector< TMorphDeltaVector > lods;
    };
    typedef GUCEF::vector< SMorphTarget > TMorphTargetVector;

    CUnrealSkeletalMesh( void );

    void Clear( void );

    UInt32 GetVertexCount( UInt32 lod ) const;

    UInt32 GetTriangleCount( UInt32 lod ) const;

    const CORE::CString& GetName( void ) const { return m_name; }
    void SetName( const CORE::CString& value ) { m_name = value; }

    Float64 GetBoundsOrigin( UInt32 index ) const { return m_boundsOrigin[ index ]; }
    void SetBoundsOrigin( UInt32 index, Float64 value ) { m_boundsOrigin[ index ] = value; }

    Float64 GetBoundsExtent( UInt32 index ) const { return m_boundsExtent[ index ]; }
    void SetBoundsExtent( UInt32 index, Float64 value ) { m_boundsExtent[ index ] = value; }

    Float64 GetBoundsRadius( void ) const { return m_boundsRadius; }
    void SetBoundsRadius( Float64 value ) { m_boundsRadius = value; }

    const TMaterialSlotVector& GetMaterialSlots( void ) const { return m_materialSlots; }
    TMaterialSlotVector& GetMaterialSlots( void ) { return m_materialSlots; }

    const CUnrealReferenceSkeleton& GetSkeleton( void ) const { return m_skeleton; }
    CUnrealReferenceSkeleton& GetSkeleton( void ) { return m_skeleton; }
    void SetSkeleton( const CUnrealReferenceSkeleton& value ) { m_skeleton = value; }

    const TLodVector& GetLods( void ) const { return m_lods; }
    TLodVector& GetLods( void ) { return m_lods; }

    /** The Skeleton object the mesh uses, null when the package does not say */
    const CUnrealPackageIndex& GetSkeletonAsset( void ) const { return m_skeletonAsset; }
    void SetSkeletonAsset( const CUnrealPackageIndex& value ) { m_skeletonAsset = value; }

    /** The SkeletalMeshLODSettings object the mesh names (the property LODSettings), null for none */
    const CUnrealPackageIndex& GetLodSettingsAsset( void ) const { return m_lodSettingsAsset; }
    void SetLodSettingsAsset( const CUnrealPackageIndex& value ) { m_lodSettingsAsset = value; }

    /** Morph targets the mesh declares (the MorphTargets property) */
    UInt32 GetMorphTargetCount( void ) const { return m_morphTargetCount; }
    void SetMorphTargetCount( UInt32 value ) { m_morphTargetCount = value; }

    /** The MorphTargets property, in order */
    const GUCEF::vector< CUnrealPackageIndex >& GetMorphTargetObjects( void ) const { return m_morphTargetObjects; }
    GUCEF::vector< CUnrealPackageIndex >& GetMorphTargetObjects( void ) { return m_morphTargetObjects; }

    /** The morph targets that were read, see CUnrealMorphTargetReader */
    const TMorphTargetVector& GetMorphTargets( void ) const { return m_morphTargets; }
    TMorphTargetVector& GetMorphTargets( void ) { return m_morphTargets; }
    void SetMorphTargets( const TMorphTargetVector& value ) { m_morphTargets = value; }

    UInt32 GetSocketCount( void ) const { return m_socketCount; }
    void SetSocketCount( UInt32 value ) { m_socketCount = value; }

    private:

    CORE::CString m_name;
    Float64 m_boundsOrigin[ 3 ];
    Float64 m_boundsExtent[ 3 ];
    Float64 m_boundsRadius;
    TMaterialSlotVector m_materialSlots;
    CUnrealReferenceSkeleton m_skeleton;
    TLodVector m_lods;
    CUnrealPackageIndex m_skeletonAsset;
    CUnrealPackageIndex m_lodSettingsAsset;
    UInt32 m_morphTargetCount;
    GUCEF::vector< CUnrealPackageIndex > m_morphTargetObjects;
    TMorphTargetVector m_morphTargets;
    UInt32 m_socketCount;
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

#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALSKELETALMESH_H ? */
