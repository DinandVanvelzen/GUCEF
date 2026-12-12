/*
 *  assetpluginUNREAL: Reads the foliage instances of an InstancedFoliageActor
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
//      INCLUDES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALFOLIAGEACTORREADER_H
#include "assetpluginUNREAL_CUnrealFoliageActorReader.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALFOLIAGEACTORREADER_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALFOLIAGEACTORREADER_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALPROPERTYREADER_H
#include "assetpluginUNREAL_CUnrealPropertyReader.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALPROPERTYREADER_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALPROPERTYREADER_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALCUSTOMVERSIONIDS_H
#include "assetpluginUNREAL_CUnrealCustomVersionIds.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALCUSTOMVERSIONIDS_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALCUSTOMVERSIONIDS_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_UNREALVERSIONS_H
#include "assetpluginUNREAL_UnrealVersions.h"
#define GUCEF_ASSETPLUGIN_UNREAL_UNREALVERSIONS_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_UNREALVERSIONS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                         //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETPLUGIN {
namespace UNREAL {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                    //
//                                                                         //
//-------------------------------------------------------------------------*/

static const UInt32 FoliageInstanceDeleted = 0x00000008;

/** The values of FFoliageCustomVersion that change the layout */
static const Int32 FoliageUsingHierarchicalISMC = 1;
static const Int32 FoliageProceduralGuid = 4;
static const Int32 FoliageCrossLevelBase = 5;
static const Int32 FoliageActorSupport = 12;
static const Int32 FoliageAssumedOfUe5 = 15;

/*-------------------------------------------------------------------------*/

CUnrealFoliageActorReader::SInstance::SInstance( void )
    : flags( 0 )
    , procedural( false )
{GUCEF_TRACE;

    for ( UInt32 a=0; a<3; ++a )
    {
        location[ a ] = 0.0;
        rotation[ a ] = 0.0;
        scale[ a ] = 1.0f;
    }
}

/*-------------------------------------------------------------------------*/

CUnrealFoliageActorReader::SInfo::SInfo( void )
    : foliageType( 0 )
    , implType( 0 )
    , component( 0 )
    , instances()
    , deleted( 0 )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CUnrealFoliageActorReader::CUnrealFoliageActorReader( void )
    : m_infos()
    , m_baseCount( 0 )
    , m_incomplete( false )
    , m_error()
    , m_notes()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CUnrealFoliageActorReader::Clear( void )
{GUCEF_TRACE;

    m_infos.clear();
    m_baseCount = 0;
    m_incomplete = false;
    m_error.Clear();
    m_notes.clear();
}

/*-------------------------------------------------------------------------*/

const GUCEF::vector< CUnrealFoliageActorReader::SInfo >&
CUnrealFoliageActorReader::GetInfos( void ) const
{GUCEF_TRACE;

    return m_infos;
}

/*-------------------------------------------------------------------------*/

UInt32
CUnrealFoliageActorReader::GetBaseCount( void ) const
{GUCEF_TRACE;

    return m_baseCount;
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CUnrealFoliageActorReader::GetError( void ) const
{GUCEF_TRACE;

    return m_error;
}

/*-------------------------------------------------------------------------*/

const CORE::CString::StringVector&
CUnrealFoliageActorReader::GetNotes( void ) const
{GUCEF_TRACE;

    return m_notes;
}

/*-------------------------------------------------------------------------*/

bool
CUnrealFoliageActorReader::IsIncomplete( void ) const
{GUCEF_TRACE;

    return m_incomplete;
}

/*-------------------------------------------------------------------------*/

namespace {

/** Three components of an FVector or FRotator: doubles from UE5 version 1004, floats before */
void
ReadTriple( CUnrealArchiveReader& reader, bool doubles, Float64 out[ 3 ] )
{GUCEF_TRACE;

    for ( UInt32 a=0; a<3; ++a )
        out[ a ] = doubles ? reader.ReadFloat64() : (Float64) reader.ReadFloat32();
}

}

/*-------------------------------------------------------------------------*/

bool
CUnrealFoliageActorReader::Read( CUnrealPackage& package, UInt32 foliageActorExport )
{GUCEF_TRACE;

    Clear();
    const CUnrealPackage::TExportVector& exports = package.GetExports();
    if ( foliageActorExport >= exports.size() )
    {
        m_error = "The export " + CORE::UInt32ToString( foliageActorExport ) + " does not exist";
        return false;
    }
    const CORE::CString subject = exports[ foliageActorExport ].objectName;

    CUnrealArchiveReader reader;
    if ( !package.OpenExportRange( foliageActorExport, reader ) )
    {
        m_error = "The data of " + subject + " cannot be opened";
        return false;
    }
    CORE::CDataNode root( "root" );
    CUnrealPropertyReader properties( package );
    if ( !properties.ReadExport( reader, root, "InstancedFoliageActor" ) )
    {
        m_error = "The properties of " + subject + " cannot be read: " + reader.GetError();
        return false;
    }

    // the native data starts where the script part of the export ends when the package states that
    const CUnrealVersionContext& versions = package.GetVersions();
    if ( versions.IsAtLeast( UE5_SCRIPT_SERIALIZATION_OFFSET ) && exports[ foliageActorExport ].scriptSerializationEndOffset > 0 )
    {
        const UInt64 nativeStart = reader.GetStart() + (UInt64) exports[ foliageActorExport ].scriptSerializationEndOffset;
        if ( nativeStart > reader.GetPosition() && !reader.Seek( nativeStart ) )
        {
            m_error = "The script end offset of " + subject + " lies outside the export";
            return false;
        }
    }

    const bool ue5 = versions.GetUe5Version() > 0;
    const bool doubles = versions.IsAtLeast( UE5_LARGE_WORLD_COORDINATES );
    Int32 foliageVersion = versions.GetCustomVersion( CUnrealCustomVersionIds::FoliageCustomVersion() );
    if ( foliageVersion < 0 )
    {
        if ( !ue5 )
        {
            m_error = "The foliage of " + subject + " cannot be read: the package does not state the version of its foliage layout";
            return false;
        }
        foliageVersion = FoliageAssumedOfUe5;
        m_notes.push_back( "The package of " + subject + " does not state the foliage version: version " + CORE::Int32ToString( FoliageAssumedOfUe5 ) + " is assumed" );
    }
    if ( foliageVersion < FoliageUsingHierarchicalISMC )
    {
        m_error = "The foliage of " + subject + " is of an engine version that is not read (foliage version " + CORE::Int32ToString( foliageVersion ) + ")";
        return false;
    }

    // UObject: the object guid, then a value that is 0 in all store levels
    if ( reader.ReadBool32() )
    {
        CUnrealGuid guid;
        reader.ReadGuid( guid );
    }
    const Int32 unknown = reader.ReadInt32();
    if ( reader.HasError() )
    {
        m_error = "The header of the foliage data of " + subject + " cannot be read: " + reader.GetError();
        return false;
    }
    if ( 0 != unknown )
        m_notes.push_back( "The foliage data of " + subject + " starts with the value " + CORE::Int32ToString( unknown ) + " where 0 is expected" );

    // the instance base cache
    if ( foliageVersion >= FoliageCrossLevelBase )
    {
        reader.ReadInt32();     // NextBaseId
        const Int32 baseCount = reader.ReadInt32();
        const UInt64 baseBytes = 4 + ( ue5 ? 4 : 16 ) + 3 * ( doubles ? 24 : 12 );
        if ( reader.HasError() || baseCount < 0 || !reader.CheckCount( (UInt64) baseCount, baseBytes, "InstanceBaseMap" ) )
        {
            m_error = "The base cache of " + subject + " is damaged: " + reader.GetError();
            return false;
        }
        m_baseCount = (UInt32) baseCount;
        for ( Int32 b=0; b<baseCount; ++b )
        {
            reader.ReadInt32();     // BaseId
            if ( ue5 )
            {
                CUnrealSoftObjectPath path;
                if ( !path.Read( reader, package.GetNames(), versions, &package.GetSoftObjectPaths() ) )
                {
                    m_error = "A base of the base cache of " + subject + " cannot be read: " + reader.GetError();
                    return false;
                }
            }
            else
            {
                CUnrealGuid lazyPointer;    // TLazyObjectPtr of the engines before UE 5
                reader.ReadGuid( lazyPointer );
            }
            Float64 ignored[ 3 ];
            for ( UInt32 v=0; v<3; ++v )    // cached location, rotation and draw scale
                ReadTriple( reader, doubles, ignored );
            if ( reader.HasError() )
            {
                m_error = "The base cache of " + subject + " cannot be read: " + reader.GetError();
                return false;
            }
        }
        const Int32 levelCount = reader.ReadInt32();
        if ( reader.HasError() || levelCount < 0 || !reader.CheckCount( (UInt64) levelCount, 8, "InstanceBaseLevelMap" ) )
        {
            m_error = "The level map of the base cache of " + subject + " is damaged: " + reader.GetError();
            return false;
        }
        for ( Int32 l=0; l<levelCount; ++l )
        {
            CUnrealSoftObjectPath world;
            if ( !world.Read( reader, package.GetNames(), versions, &package.GetSoftObjectPaths() ) )
            {
                m_error = "A world of the level map of " + subject + " cannot be read: " + reader.GetError();
                return false;
            }
            const Int32 count = reader.ReadInt32();     // the paths of the components of the world that serve as base
            if ( reader.HasError() || count < 0 || !reader.CheckCount( (UInt64) count, 4, "InstanceBaseLevelMap" ) )
            {
                m_error = "The level map of the base cache of " + subject + " is damaged: " + reader.GetError();
                return false;
            }
            for ( Int32 c=0; c<count; ++c )
            {
                CUnrealSoftObjectPath component;
                if ( !component.Read( reader, package.GetNames(), versions, &package.GetSoftObjectPaths() ) )
                {
                    m_error = "A base component of the level map of " + subject + " cannot be read: " + reader.GetError();
                    return false;
                }
            }
        }
    }

    // the foliage infos
    const Int32 infoCount = reader.ReadInt32();
    if ( reader.HasError() || infoCount < 0 || !reader.CheckCount( (UInt64) infoCount, 8, "FoliageInfos" ) )
    {
        m_error = "The count of the foliage infos of " + subject + " is damaged: " + reader.GetError();
        return false;
    }
    const UInt64 instanceBytes = (UInt64) ( 3 * ( doubles ? 24 : 12 ) ) + 12 + ( foliageVersion >= FoliageProceduralGuid ? 16 : 0 ) + 12;
    for ( Int32 i=0; i<infoCount; ++i )
    {
        SInfo info;
        info.foliageType = reader.ReadInt32();
        info.implType = foliageVersion >= FoliageActorSupport ? reader.ReadUInt8() : (UInt8) 1;
        if ( reader.HasError() )
        {
            m_infos.clear();
            m_error = "The foliage info " + CORE::Int32ToString( i ) + " of " + subject + " cannot be read: " + reader.GetError();
            return false;
        }
        if ( 1 != info.implType )
        {
            // the layout of the data of foliage of actors is not known: what follows cannot be placed
            m_notes.push_back( "The foliage info " + CORE::Int32ToString( i ) + " of " + subject + " holds foliage of actors (implementation " + CORE::UInt32ToString( info.implType ) +
                               "): the infos from it on are not read" );
            m_infos.push_back( info );
            m_incomplete = true;
            return true;
        }
        info.component = reader.ReadInt32();
        const Int32 instanceCount = reader.ReadInt32();
        if ( reader.HasError() || instanceCount < 0 || !reader.CheckCount( (UInt64) instanceCount, instanceBytes, "FoliageInstances" ) )
        {
            m_infos.clear();
            m_error = "The instances of the foliage info " + CORE::Int32ToString( i ) + " of " + subject + " lie past the end of the export (" + CORE::Int32ToString( instanceCount ) +
                      " instances of " + CORE::UInt64ToString( instanceBytes ) + " bytes): " + reader.GetError();
            return false;
        }
        info.instances.reserve( (size_t) instanceCount );
        for ( Int32 n=0; n<instanceCount; ++n )
        {
            SInstance instance;
            ReadTriple( reader, doubles, instance.location );
            ReadTriple( reader, doubles, instance.rotation );
            for ( UInt32 a=0; a<3; ++a )
                instance.scale[ a ] = reader.ReadFloat32();
            Float64 preAlign[ 3 ];
            ReadTriple( reader, doubles, preAlign );
            if ( foliageVersion >= FoliageProceduralGuid )
            {
                CUnrealGuid guid;
                reader.ReadGuid( guid );
                instance.procedural = !guid.IsZero();
            }
            instance.flags = reader.ReadUInt32();
            reader.ReadFloat32();   // ZOffset: Location holds it already
            reader.ReadInt32();     // BaseId, or the base component before the cross level base
            if ( reader.HasError() )
            {
                m_infos.clear();
                m_error = "Instance " + CORE::Int32ToString( n ) + " of the foliage info " + CORE::Int32ToString( i ) + " of " + subject + " cannot be read: " + reader.GetError();
                return false;
            }
            if ( 0 != ( instance.flags & FoliageInstanceDeleted ) )
            {
                ++info.deleted;
                continue;
            }
            info.instances.push_back( instance );
        }
        CUnrealGuid updateGuid;
        reader.ReadGuid( updateGuid );
        if ( reader.HasError() )
        {
            m_infos.clear();
            m_error = "The foliage info " + CORE::Int32ToString( i ) + " of " + subject + " ends damaged: " + reader.GetError();
            return false;
        }
        m_infos.push_back( info );
    }
    return true;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                         //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace UNREAL */
}; /* namespace ASSETPLUGIN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
