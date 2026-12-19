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

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALCHAOSCLOTHREADER_H
#include "assetpluginUNREAL_CUnrealChaosClothReader.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALCHAOSCLOTHREADER_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALCHAOSCLOTHREADER_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALPROPERTYREADER_H
#include "assetpluginUNREAL_CUnrealPropertyReader.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALPROPERTYREADER_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALPROPERTYREADER_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALPROPERTYTAG_H
#include "assetpluginUNREAL_CUnrealPropertyTag.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALPROPERTYTAG_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALPROPERTYTAG_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALOBJECTPROPERTIES_H
#include "assetpluginUNREAL_CUnrealObjectProperties.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALOBJECTPROPERTIES_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALOBJECTPROPERTIES_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALGUID_H
#include "assetpluginUNREAL_CUnrealGuid.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALGUID_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALGUID_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_UNREALVERSIONS_H
#include "assetpluginUNREAL_UnrealVersions.h"
#define GUCEF_ASSETPLUGIN_UNREAL_UNREALVERSIONS_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_UNREALVERSIONS_H ? */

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
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

/** The object path of a package index of the package, empty for null */
static CORE::CString
ObjectPathOf( const CUnrealPackage& package, const CUnrealPackageIndex& index )
{
    if ( index.IsImport() && index.ToImportIndex() < package.GetImports().size() )
        return package.GetImportPath( index.ToImportIndex() );
    if ( index.IsExport() && index.ToExportIndex() < package.GetExports().size() )
        return package.GetExportPath( index.ToExportIndex() );
    return CORE::CString::Empty;
}

/*-------------------------------------------------------------------------*/

/** The package part of an object path: "/Game/A/B.B:Sub" gives "/Game/A/B" */
static CORE::CString
PackageOfPath( const CORE::CString& path )
{
    const Int32 dot = path.HasChar( '.' );
    return dot < 0 ? path : path.SubstrToIndex( (UInt32) dot, true );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CUnrealChaosClothReader::CPiece::CPiece( void )
    : m_name()
    , m_physicsAsset()
    , m_usedBoneNames()
    , m_lods()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CUnrealChaosClothReader::CPiece::GetName( void ) const
{GUCEF_TRACE;

    return m_name;
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CUnrealChaosClothReader::CPiece::GetPhysicsAsset( void ) const
{GUCEF_TRACE;

    return m_physicsAsset;
}

/*-------------------------------------------------------------------------*/

const CORE::CString::StringVector&
CUnrealChaosClothReader::CPiece::GetUsedBoneNames( void ) const
{GUCEF_TRACE;

    return m_usedBoneNames;
}

/*-------------------------------------------------------------------------*/

const CUnrealChaosClothReader::TCollectionVector&
CUnrealChaosClothReader::CPiece::GetLods( void ) const
{GUCEF_TRACE;

    return m_lods;
}

/*-------------------------------------------------------------------------*/

CUnrealChaosClothReader::CMaterialSlot::CMaterialSlot( void )
    : m_material()
    , m_materialPath()
    , m_slotName()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

const CUnrealPackageIndex&
CUnrealChaosClothReader::CMaterialSlot::GetMaterial( void ) const
{GUCEF_TRACE;

    return m_material;
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CUnrealChaosClothReader::CMaterialSlot::GetMaterialPath( void ) const
{GUCEF_TRACE;

    return m_materialPath;
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CUnrealChaosClothReader::CMaterialSlot::GetSlotName( void ) const
{GUCEF_TRACE;

    return m_slotName;
}

/*-------------------------------------------------------------------------*/

CUnrealChaosClothReader::CUnrealChaosClothReader( void )
    : m_name()
    , m_className()
    , m_skeleton()
    , m_pieces()
    , m_materials()
    , m_dataflowPackage()
    , m_outfitCollection()
    , m_notes()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CUnrealChaosClothReader::Clear( void )
{GUCEF_TRACE;

    m_name = CORE::CString::Empty;
    m_className = CORE::CString::Empty;
    m_skeleton.SetBones( CUnrealReferenceSkeleton::TBoneVector() );
    m_pieces.clear();
    m_materials.clear();
    m_dataflowPackage = CORE::CString::Empty;
    m_outfitCollection.Clear();
    m_notes.clear();
}

/*-------------------------------------------------------------------------*/

bool
CUnrealChaosClothReader::ReadCommonProperties( CUnrealPackage& package, const CORE::CDataNode& root )
{GUCEF_TRACE;

    const CUnrealObjectProperties properties( root );
    const UInt32 materialCount = properties.GetCount( "Materials" );
    for ( UInt32 m=0; m<materialCount; ++m )
    {
        const CORE::CString prefix = "Materials/" + CORE::UInt32ToString( m );
        CMaterialSlot slot;
        slot.m_material = CUnrealPackageIndex( properties.GetInt32( prefix + "/MaterialInterface", 0 ) );
        slot.m_materialPath = ObjectPathOf( package, slot.m_material );
        slot.m_slotName = properties.GetString( prefix + "/MaterialSlotName" );
        m_materials.push_back( slot );
    }
    const CUnrealPackageIndex dataflow( properties.GetInt32( "DataflowInstance/DataflowAsset", 0 ) );
    if ( dataflow.IsImport() )
        m_dataflowPackage = PackageOfPath( ObjectPathOf( package, dataflow ) );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CUnrealChaosClothReader::ReadNativeSkeleton( CUnrealPackage& package, CUnrealArchiveReader& reader, CORE::CString& error )
{GUCEF_TRACE;

    // the guid flag of the object, then the reference skeleton of the asset
    if ( reader.ReadBool32() )
    {
        CUnrealGuid guid;
        reader.ReadGuid( guid );
    }
    const bool exportNames = 0 == ( package.GetSummary().packageFlags & 0x80000000 );
    if ( reader.HasError() || !m_skeleton.Read( reader, package.GetNames(), package.GetVersions(), exportNames ) )
    {
        error = "The reference skeleton of " + m_name + " cannot be read: " + reader.GetError();
        return false;
    }

    // the skeleton is followed by a count that is 0 in every asset of UE 5.6 and 5.7; what an element of it holds is not known
    const Int32 trailing = reader.ReadInt32();
    if ( reader.HasError() || 0 != trailing )
    {
        error = "The reference skeleton of " + m_name + " is followed by " + CORE::Int32ToString( trailing ) + " elements of an unknown kind: the layout is not known";
        return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CUnrealChaosClothReader::ReadCollections( CUnrealPackage& package, CUnrealArchiveReader& reader, CPiece& piece, CORE::CString& error )
{GUCEF_TRACE;

    const Int32 lodCount = reader.ReadInt32();
    if ( reader.HasError() || lodCount < 0 || !reader.CheckCount( (UInt64) lodCount, 12, "cloth collections" ) )
    {
        error = "The number of LODs of " + m_name + " piece " + piece.m_name + " is damaged";
        return false;
    }
    piece.m_lods.resize( (size_t) lodCount );
    for ( Int32 l=0; l<lodCount; ++l )
    {
        CORE::CString problem;
        if ( !piece.m_lods[ (size_t) l ].Read( reader, package.GetNames(), package.GetSoftObjectPaths(), problem ) )
        {
            error = "The cloth collection of LOD " + CORE::Int32ToString( l ) + " of " + m_name + " piece " + piece.m_name + " cannot be read: " + problem;
            return false;
        }
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CUnrealChaosClothReader::ReadPieces( CUnrealPackage& package, CUnrealArchiveReader& reader, UInt64 end, CORE::CString& error )
{GUCEF_TRACE;

    const Int32 count = reader.ReadInt32();
    if ( reader.HasError() || count < 0 || !reader.CheckCount( (UInt64) count, 16, "outfit pieces" ) )
    {
        error = "The number of pieces of " + m_name + " is damaged";
        return false;
    }
    for ( Int32 p=0; p<count; ++p )
    {
        CPiece piece;
        CUnrealPropertyReader properties( package );
        CORE::CDataNode identity( "piece" );
        CORE::CDataNode simulation( "simulation" );
        if ( !properties.ReadTagList( reader, identity ) || !properties.ReadTagList( reader, simulation ) )
        {
            error = "The properties of piece " + CORE::Int32ToString( p ) + " of " + m_name + " cannot be read: " + reader.GetError();
            return false;
        }
        const CUnrealObjectProperties identityProperties( identity );
        piece.m_name = identityProperties.GetString( "Name" );
        piece.m_physicsAsset = ObjectPathOf( package, CUnrealPackageIndex( identityProperties.GetInt32( "PhysicsAsset", 0 ) ) );
        const CUnrealObjectProperties simulationProperties( simulation );
        const UInt32 boneCount = simulationProperties.GetCount( "UsedBoneNames" );
        for ( UInt32 b=0; b<boneCount; ++b )
            piece.m_usedBoneNames.push_back( simulationProperties.GetString( "UsedBoneNames/" + CORE::UInt32ToString( b ) ) );
        const UInt32 lodModels = simulationProperties.GetCount( "ClothSimulationLodModels" );
        if ( lodModels > 0 )
            m_notes.push_back( "piece " + piece.m_name + ": " + CORE::UInt32ToString( lodModels ) + " cloth simulation LOD models (derived from the cloth collection)" );
        m_pieces.push_back( piece );
        if ( !ReadCollections( package, reader, m_pieces.back(), error ) )
            return false;
    }
    if ( reader.GetPosition() != end )
    {
        error = "The pieces of " + m_name + " end " + CORE::Int64ToString( (Int64) end - (Int64) reader.GetPosition() ) + " bytes away from the size of the property: the layout is not known";
        return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CUnrealChaosClothReader::ReadClothAsset( CUnrealPackage& package, UInt32 exportIndex, CORE::CString& error )
{GUCEF_TRACE;

    Clear();
    if ( !package.IsExportRangeValid( exportIndex ) )
    {
        error = "The export " + CORE::UInt32ToString( exportIndex ) + " is not valid";
        return false;
    }
    m_name = package.GetExports()[ exportIndex ].objectName;
    m_className = "ChaosClothAsset";
    CUnrealArchiveReader reader;
    if ( !package.OpenExportRange( exportIndex, reader ) )
    {
        error = "The data of the export " + m_name + " cannot be opened";
        return false;
    }
    CORE::CDataNode root( "root" );
    CUnrealPropertyReader properties( package );
    if ( !properties.ReadExport( reader, root, m_className ) )
    {
        error = "The properties of " + m_name + " cannot be read: " + reader.GetError();
        return false;
    }
    ReadCommonProperties( package, root );
    if ( !ReadNativeSkeleton( package, reader, error ) )
        return false;
    CPiece piece;
    piece.m_name = m_name;
    m_pieces.push_back( piece );
    if ( !ReadCollections( package, reader, m_pieces.back(), error ) )
        return false;
    if ( 0 != reader.GetRemaining() )
        m_notes.push_back( CORE::UInt64ToString( reader.GetRemaining() ) + " bytes after the cloth collections are not read" );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CUnrealChaosClothReader::ReadOutfitAsset( CUnrealPackage& package, UInt32 exportIndex, CORE::CString& error )
{GUCEF_TRACE;

    Clear();
    if ( !package.IsExportRangeValid( exportIndex ) )
    {
        error = "The export " + CORE::UInt32ToString( exportIndex ) + " is not valid";
        return false;
    }
    m_name = package.GetExports()[ exportIndex ].objectName;
    m_className = "ChaosOutfitAsset";

    // the tagged properties that the property reader knows, then the native ones (Pieces, OutfitCollection) by their place
    CUnrealArchiveReader reader;
    if ( !package.OpenExportRange( exportIndex, reader ) )
    {
        error = "The data of the export " + m_name + " cannot be opened";
        return false;
    }
    const UInt64 start = reader.GetPosition();
    CORE::CDataNode root( "root" );
    {
        CUnrealPropertyReader properties( package );
        if ( !properties.ReadExport( reader, root, m_className ) )
        {
            error = "The properties of " + m_name + " cannot be read: " + reader.GetError();
            return false;
        }
    }
    const UInt64 nativeStart = reader.GetPosition();
    ReadCommonProperties( package, root );

    reader.Seek( start );
    if ( package.GetVersions().IsAtLeast( UE5_PROPERTY_TAG_EXTENSION_AND_OVERRIDABLE_SERIALIZATION ) )
    {
        const UInt8 control = reader.ReadUInt8();
        if ( control & UE_TAGEXT_OVERRIDABLE_INFORMATION )
            reader.ReadUInt8();
    }
    bool havePieces = false;
    bool haveCollection = false;
    const CUnrealReaderLimits limits;
    while ( !reader.HasError() && reader.GetPosition() < nativeStart )
    {
        CUnrealPropertyTag tag;
        bool isNone = false;
        if ( !tag.Read( reader, package.GetNames(), package.GetVersions(), limits, isNone ) || isNone )
            break;
        const UInt64 valueStart = reader.GetPosition();
        const UInt64 valueEnd = valueStart + (UInt64) tag.size;
        if ( "Pieces" == tag.name && !havePieces )
        {
            havePieces = true;
            const UInt64 previousEnd = reader.NarrowEnd( valueEnd );
            const bool ok = ReadPieces( package, reader, valueEnd, error );
            reader.RestoreEnd( previousEnd );
            if ( !ok )
                return false;
        }
        else
        if ( "OutfitCollection" == tag.name && !haveCollection )
        {
            haveCollection = true;
            const UInt64 previousEnd = reader.NarrowEnd( valueEnd );
            CORE::CString problem;
            const bool ok = m_outfitCollection.Read( reader, package.GetNames(), package.GetSoftObjectPaths(), problem ) && reader.GetPosition() == valueEnd;
            reader.RestoreEnd( previousEnd );
            if ( !ok )
            {
                error = "The outfit collection of " + m_name + " cannot be read: " + ( problem.IsNULLOrEmpty() ? CORE::CString( "it does not fill its property" ) : problem );
                return false;
            }
        }
        reader.Seek( valueEnd );
    }
    if ( reader.HasError() )
    {
        error = "The properties of " + m_name + " cannot be walked: " + reader.GetError();
        return false;
    }
    if ( !havePieces )
        m_notes.push_back( "the outfit has no pieces" );
    reader.Seek( nativeStart );
    if ( !ReadNativeSkeleton( package, reader, error ) )
        return false;
    if ( 0 != reader.GetRemaining() )
        m_notes.push_back( CORE::UInt64ToString( reader.GetRemaining() ) + " bytes after the reference skeleton are not read" );
    return true;
}

/*-------------------------------------------------------------------------*/

void
CUnrealChaosClothReader::ReadDataflowSources( const CUnrealPackage& package, CORE::CString::StringVector& skeletalMeshPackages )
{GUCEF_TRACE;

    const CUnrealPackage::TImportVector& imports = package.GetImports();
    for ( size_t i=0; i<imports.size(); ++i )
    {
        if ( "SkeletalMesh" != imports[ i ].className )
            continue;
        const CORE::CString path = PackageOfPath( package.GetImportPath( (UInt32) i ) );
        if ( !path.IsNULLOrEmpty() )
            skeletalMeshPackages.push_back( path );
    }
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CUnrealChaosClothReader::GetName( void ) const
{GUCEF_TRACE;

    return m_name;
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CUnrealChaosClothReader::GetClassName( void ) const
{GUCEF_TRACE;

    return m_className;
}

/*-------------------------------------------------------------------------*/

const CUnrealReferenceSkeleton&
CUnrealChaosClothReader::GetSkeleton( void ) const
{GUCEF_TRACE;

    return m_skeleton;
}

/*-------------------------------------------------------------------------*/

const CUnrealChaosClothReader::TPieceVector&
CUnrealChaosClothReader::GetPieces( void ) const
{GUCEF_TRACE;

    return m_pieces;
}

/*-------------------------------------------------------------------------*/

const CUnrealChaosClothReader::TMaterialSlotVector&
CUnrealChaosClothReader::GetMaterials( void ) const
{GUCEF_TRACE;

    return m_materials;
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CUnrealChaosClothReader::GetDataflowPackage( void ) const
{GUCEF_TRACE;

    return m_dataflowPackage;
}

/*-------------------------------------------------------------------------*/

const CUnrealManagedArrayCollection&
CUnrealChaosClothReader::GetOutfitCollection( void ) const
{GUCEF_TRACE;

    return m_outfitCollection;
}

/*-------------------------------------------------------------------------*/

const CORE::CString::StringVector&
CUnrealChaosClothReader::GetNotes( void ) const
{GUCEF_TRACE;

    return m_notes;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace UNREAL */
}; /* namespace ASSETPLUGIN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
