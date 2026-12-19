/*
 *  assetpluginUNREAL: reads Chaos cloth assets (ChaosClothAsset) and Chaos outfit assets (ChaosOutfitAsset)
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

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALCHAOSCLOTHREADER_H
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALCHAOSCLOTHREADER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CDATANODE_H
#include "CDataNode.h"
#define GUCEF_CORE_CDATANODE_H
#endif /* GUCEF_CORE_CDATANODE_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALPACKAGE_H
#include "assetpluginUNREAL_CUnrealPackage.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALPACKAGE_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALPACKAGE_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALREFERENCESKELETON_H
#include "assetpluginUNREAL_CUnrealReferenceSkeleton.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALREFERENCESKELETON_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALREFERENCESKELETON_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALMANAGEDARRAYCOLLECTION_H
#include "assetpluginUNREAL_CUnrealManagedArrayCollection.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALMANAGEDARRAYCOLLECTION_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALMANAGEDARRAYCOLLECTION_H ? */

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
 *  The data of a Chaos cloth asset (CA_*) or Chaos outfit asset (OA_*) of every engine release that has them (string
 *  paths in the collections up to 5.6, soft object paths from 5.7):
 *  - ChaosClothAsset: tagged properties (Skeleton, DataflowInstance, Materials), then the native data: the guid flag of
 *    the object, the reference skeleton, the number of LODs and a cloth collection (CUnrealManagedArrayCollection) per LOD.
 *    The asset is read as an outfit of one piece named after the asset.
 *  - ChaosOutfitAsset: the property Pieces (native: per piece a tag list {Name, AssetGuid, PhysicsAsset}, a tag list
 *    {ClothSimulationLodModels, UsedBoneNames, UsedBoneIndices, ReferenceBoneIndex}, the number of LODs and a cloth
 *    collection per LOD), the property OutfitCollection (a collection: outfits, pieces, body sizes, body parts with the
 *    RBF resizing data, measurements), Materials, DataflowInstance; the native data: the guid flag, the reference skeleton.
 *  Every collection keeps all its attributes. The skeleton, the positions and the bone indices are those of the asset:
 *  centimetres, the axes of the engine, the reference pose of the asset's skeleton.
 */
class GUCEF_ASSETPLUGIN_UNREAL_EXPORT_CPP CUnrealChaosClothReader
{
    public:

    typedef GUCEF::vector< CUnrealManagedArrayCollection > TCollectionVector;

    /** A piece of the outfit as the package stores it (an element of Pieces): its cloth collection of every LOD */
    class GUCEF_ASSETPLUGIN_UNREAL_EXPORT_CPP CPiece
    {
        public:

        CPiece( void );

        const CORE::CString& GetName( void ) const;

        /** The object path of the physics asset of the piece, empty for none */
        const CORE::CString& GetPhysicsAsset( void ) const;

        const CORE::CString::StringVector& GetUsedBoneNames( void ) const;

        /** The cloth collection of every LOD */
        const TCollectionVector& GetLods( void ) const;

        private:

        friend class CUnrealChaosClothReader;

        CORE::CString m_name;
        CORE::CString m_physicsAsset;
        CORE::CString::StringVector m_usedBoneNames;
        TCollectionVector m_lods;
    };
    typedef GUCEF::vector< CPiece > TPieceVector;

    /** An element of the property Materials as the package stores it (SkeletalMaterial) */
    class GUCEF_ASSETPLUGIN_UNREAL_EXPORT_CPP CMaterialSlot
    {
        public:

        CMaterialSlot( void );

        const CUnrealPackageIndex& GetMaterial( void ) const;

        /** "/Package/Path.Object", empty when the slot has none */
        const CORE::CString& GetMaterialPath( void ) const;

        const CORE::CString& GetSlotName( void ) const;

        private:

        friend class CUnrealChaosClothReader;

        CUnrealPackageIndex m_material;
        CORE::CString m_materialPath;
        CORE::CString m_slotName;
    };
    typedef GUCEF::vector< CMaterialSlot > TMaterialSlotVector;

    CUnrealChaosClothReader( void );

    void Clear( void );

    /** Reads a ChaosClothAsset export: one piece named after the asset; false with the reason in 'error' */
    bool ReadClothAsset( CUnrealPackage& package, UInt32 exportIndex, CORE::CString& error );

    /** Reads a ChaosOutfitAsset export; false with the reason in 'error' */
    bool ReadOutfitAsset( CUnrealPackage& package, UInt32 exportIndex, CORE::CString& error );

    /** The packages of the skeletal meshes a package imports ("/Game/Path/SKM_Name"): the sources a Dataflow graph imports */
    static void ReadDataflowSources( const CUnrealPackage& package, CORE::CString::StringVector& skeletalMeshPackages );

    const CORE::CString& GetName( void ) const;

    /** "ChaosClothAsset" or "ChaosOutfitAsset" */
    const CORE::CString& GetClassName( void ) const;

    const CUnrealReferenceSkeleton& GetSkeleton( void ) const;

    const TPieceVector& GetPieces( void ) const;

    const TMaterialSlotVector& GetMaterials( void ) const;

    /** The package of the Dataflow asset of DataflowInstance, empty when the asset has none or embeds it */
    const CORE::CString& GetDataflowPackage( void ) const;

    /** The outfit collection of an outfit asset (empty for a cloth asset) */
    const CUnrealManagedArrayCollection& GetOutfitCollection( void ) const;

    /** Facts of the asset that are not converted: kept for the report and the extras */
    const CORE::CString::StringVector& GetNotes( void ) const;

    private:

    bool ReadCommonProperties( CUnrealPackage& package, const CORE::CDataNode& root );
    bool ReadNativeSkeleton( CUnrealPackage& package, CUnrealArchiveReader& reader, CORE::CString& error );
    bool ReadCollections( CUnrealPackage& package, CUnrealArchiveReader& reader, CPiece& piece, CORE::CString& error );
    bool ReadPieces( CUnrealPackage& package, CUnrealArchiveReader& reader, UInt64 end, CORE::CString& error );

    CORE::CString m_name;
    CORE::CString m_className;
    CUnrealReferenceSkeleton m_skeleton;
    TPieceVector m_pieces;
    TMaterialSlotVector m_materials;
    CORE::CString m_dataflowPackage;
    CUnrealManagedArrayCollection m_outfitCollection;
    CORE::CString::StringVector m_notes;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace UNREAL */
}; /* namespace ASSETPLUGIN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALCHAOSCLOTHREADER_H ? */
