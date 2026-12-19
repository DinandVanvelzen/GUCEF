/*
 *  pluginglueOGRE_TestApp: Tests of the foliage definition and the instance batch file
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

#include <math.h>
#include <string.h>

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#ifndef GUCEF_CORE_H
#include "gucefCORE.h"
#define GUCEF_CORE_H
#endif /* GUCEF_CORE_H ? */

#ifndef GUCEF_VFS_H
#include "gucefVFS.h"
#define GUCEF_VFS_H
#endif /* GUCEF_VFS_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_CFOLIAGEDEFINITION_H
#include "pluginglueOGRE_CFoliageDefinition.h"
#define GUCEF_PLUGINGLUE_OGRE_CFOLIAGEDEFINITION_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CFOLIAGEDEFINITION_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_CINSTANCEBATCHFILE_H
#include "pluginglueOGRE_CInstanceBatchFile.h"
#define GUCEF_PLUGINGLUE_OGRE_CINSTANCEBATCHFILE_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CINSTANCEBATCHFILE_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_CGRASSSCATTER_H
#include "pluginglueOGRE_CGrassScatter.h"
#define GUCEF_PLUGINGLUE_OGRE_CGRASSSCATTER_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CGRASSSCATTER_H ? */

#include "TestSupport.h"
#include "TestFoliageFormats.h"

#ifdef near
#undef near
#endif
#ifdef far
#undef far
#endif

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

using namespace GUCEF;

#define ERRORHERE       GUCEF_TESTFW_ERRORHERE
#define ASSERT_TRUE(t)  GUCEF_TESTFW_ASSERT_TRUE(t)
#define ASSERT_FALSE(t) GUCEF_TESTFW_ASSERT_FALSE(t)

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

typedef PLUGINGLUE::OGRE::CFoliageDefinition TDefinition;
typedef PLUGINGLUE::OGRE::CInstanceBatchFile TBatchFile;

bool
Near( Float64 a, Float64 b, Float64 tolerance = 1e-6 )
{
    return fabs( a - b ) <= tolerance;
}

/** A foliage type with every member set to something other than its default */
TDefinition::SType
MakeType( const char* name )
{GUCEF_TRACE;

    TDefinition::SType t;
    t.name = name;
    t.mesh = "Content/F/SM_Pine/SM_Pine.scene";
    t.source = "Content/F/SM_Pine.uasset";
    t.densityPerSquareMetre = 0.125f;
    t.radius = 0.5f;
    t.scaling = PLUGINGLUE::OGRE::FOLIAGESCALING_LOCKXY;
    t.scaleMin[ 0 ] = 0.75f; t.scaleMin[ 1 ] = 0.75f; t.scaleMin[ 2 ] = 1.0f;
    t.scaleMax[ 0 ] = 1.25f; t.scaleMax[ 1 ] = 1.25f; t.scaleMax[ 2 ] = 2.0f;
    t.alignToNormal = true;
    t.alignMaxAngle = 10.0f;
    t.randomYaw = true;
    t.randomPitchAngle = 3.0f;
    t.groundSlopeMin = 2.0f;
    t.groundSlopeMax = 45.0f;
    t.heightMin = -100.0f;
    t.heightMax = 500.0f;
    t.zOffsetMin = -0.5f;
    t.zOffsetMax = 0.25f;
    t.visibleFrom = 50.0f;
    t.visibleTo = 210.0f;
    t.windDisableDistance = 25.0f;
    t.castShadows = false;
    t.collisionProfile = "BlockAll";
    t.includeLayers.push_back( "Grass" );
    t.excludeLayers.push_back( "Rock" );
    t.excludeLayers.push_back( "Sand" );
    t.minimumLayerWeight = 0.5f;
    t.minimumExclusionLayerWeight = 0.75f;
    t.useGrid = true;
    t.placementJitter = 0.5f;
    t.extras.SetAttribute( "ShadeRadius", 1.0f );
    t.extras.AddChild( "MeshBounds", GUCEF_DATATYPE_OBJECT )->SetAttribute( "SphereRadius", 4.5f );
    return t;
}

/** A definition with one type, one grass type of two varieties, a spawner and the wind of one material */
TDefinition
MakeDefinition( void )
{GUCEF_TRACE;

    TDefinition d;
    d.types.push_back( MakeType( "Pine" ) );
    TDefinition::SGrassType grass;
    grass.name = "Meadow";
    grass.varieties.push_back( MakeType( "Meadow_0" ) );
    TDefinition::SType second;
    second.name = "Meadow_1";
    second.densityPerSquareMetre = 2.0f;
    grass.varieties.push_back( second );
    grass.extras.SetAttribute( "StateHash", 7 );
    d.grassTypes.push_back( grass );
    CORE::CDataNode* spawner = d.spawners.AddChild( "PFS_Forest", GUCEF_DATATYPE_OBJECT );
    spawner->SetAttribute( "tileSize", 50.0f );
    spawner->SetAttribute( "randomSeed", 42 );
    CORE::CDataNode* material = d.wind.AddChild( "M_Pine", GUCEF_DATATYPE_OBJECT );
    material->SetAttribute( "model", CORE::CString( "simpleGrassWind" ) );
    material->SetAttribute( "intensity", 0.5f );
    return d;
}

bool
SameType( const TDefinition::SType& a, const TDefinition::SType& b )
{GUCEF_TRACE;

    if ( a.name != b.name || a.mesh != b.mesh || a.source != b.source || a.densityPerSquareMetre != b.densityPerSquareMetre || a.radius != b.radius ||
         a.scaling != b.scaling || a.alignToNormal != b.alignToNormal || a.alignMaxAngle != b.alignMaxAngle || a.randomYaw != b.randomYaw ||
         a.randomPitchAngle != b.randomPitchAngle || a.groundSlopeMin != b.groundSlopeMin || a.groundSlopeMax != b.groundSlopeMax ||
         a.heightMin != b.heightMin || a.heightMax != b.heightMax || a.zOffsetMin != b.zOffsetMin || a.zOffsetMax != b.zOffsetMax ||
         a.visibleFrom != b.visibleFrom || a.visibleTo != b.visibleTo || a.windDisableDistance != b.windDisableDistance || a.castShadows != b.castShadows ||
         a.collisionProfile != b.collisionProfile || a.includeLayers != b.includeLayers || a.excludeLayers != b.excludeLayers ||
         a.minimumLayerWeight != b.minimumLayerWeight || a.minimumExclusionLayerWeight != b.minimumExclusionLayerWeight ||
         a.useGrid != b.useGrid || a.placementJitter != b.placementJitter || !( a.extras == b.extras ) )
        return false;
    for ( UInt32 c=0; c<3; ++c )
        if ( a.scaleMin[ c ] != b.scaleMin[ c ] || a.scaleMax[ c ] != b.scaleMax[ c ] )
            return false;
    return true;
}

bool
Same( const TDefinition& a, const TDefinition& b )
{GUCEF_TRACE;

    if ( a.types.size() != b.types.size() || a.grassTypes.size() != b.grassTypes.size() || !( a.spawners == b.spawners ) || !( a.wind == b.wind ) )
        return false;
    for ( size_t t=0; t<a.types.size(); ++t )
        if ( !SameType( a.types[ t ], b.types[ t ] ) )
            return false;
    for ( size_t g=0; g<a.grassTypes.size(); ++g )
    {
        if ( a.grassTypes[ g ].name != b.grassTypes[ g ].name || a.grassTypes[ g ].varieties.size() != b.grassTypes[ g ].varieties.size() || !( a.grassTypes[ g ].extras == b.grassTypes[ g ].extras ) )
            return false;
        for ( size_t v=0; v<a.grassTypes[ g ].varieties.size(); ++v )
            if ( !SameType( a.grassTypes[ g ].varieties[ v ], b.grassTypes[ g ].varieties[ v ] ) )
                return false;
    }
    return true;
}

bool
LoadJsonCodec( void )
{GUCEF_TRACE;

    CORE::CDStoreCodecRegistry::TDStoreCodecPtr codec;
    CORE::CDStoreCodecRegistry& registry = CORE::CCoreGlobal::Instance()->GetDStoreCodecRegistry();
    if ( registry.TryLookup( "json", codec, false ) && !codec.IsNULL() )
        return true;
    CORE::CPluginControl& pluginControl = CORE::CCoreGlobal::Instance()->GetPluginControl();
    if ( !pluginControl.AddPluginFromDir( "$MODULEDIR$/dstorepluginJSONPARSER", "test", true ) )
        pluginControl.AddPluginFromDir( "$MODULEDIR$/dstorepluginJSONPARSER_d", "test", true );
    return registry.TryLookup( "json", codec, false ) && !codec.IsNULL();
}

/** A batch with the given number of instances: instance i at (i, 2i, -i), yaw turned by a quarter, scale 1 + i */
TBatchFile::SBatch
MakeBatch( const char* name, UInt32 count )
{GUCEF_TRACE;

    TBatchFile::SBatch b;
    b.name = name;
    b.mesh = "Content/F/SM_Pine/SM_Pine.scene";
    b.source = "Content/F/SM_Pine.uasset";
    b.materials.push_back( "" );
    b.materials.push_back( "Content/F/MI_Bark.material" );
    b.visibleFrom = 10.0f;
    b.visibleTo = 300.0f;
    b.windDisableDistance = 25.0f;
    b.castShadows = false;
    b.foliageType = 3;
    for ( UInt32 i=0; i<count; ++i )
    {
        const Float32 position[ 3 ] = { (Float32) i, (Float32) ( 2 * i ), -(Float32) i };
        const Float32 rotation[ 4 ] = { 0.0f, 0.0f, 0.7071068f, 0.7071068f };
        const Float32 scale[ 3 ] = { 1.0f + i, 1.0f + i, 0.5f };
        b.AddInstance( position, rotation, scale );
    }
    TBatchFile::ComputeOriginAndBounds( b );
    return b;
}

bool
SameBatch( const TBatchFile::SBatch& a, const TBatchFile::SBatch& b )
{GUCEF_TRACE;

    if ( a.name != b.name || a.mesh != b.mesh || a.source != b.source || a.materials != b.materials || a.castShadows != b.castShadows ||
         a.foliageType != b.foliageType || !Near( a.visibleFrom, b.visibleFrom ) || !Near( a.visibleTo, b.visibleTo ) || !Near( a.windDisableDistance, b.windDisableDistance ) ||
         a.transforms.size() != b.transforms.size() )
        return false;
    for ( UInt32 c=0; c<3; ++c )
        if ( !Near( a.origin[ c ], b.origin[ c ], 1e-12 ) || !Near( a.boundsMin[ c ], b.boundsMin[ c ] ) || !Near( a.boundsMax[ c ], b.boundsMax[ c ] ) )
            return false;
    for ( size_t f=0; f<a.transforms.size(); ++f )
        if ( !Near( a.transforms[ f ], b.transforms[ f ] ) )
            return false;
    return true;
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

typedef PLUGINGLUE::OGRE::CGrassScatter TScatter;

/** Flat ground at height 'user' (a Float32 pointer), normal up */
bool
FlatGround( void* user, Float32 /*x*/, Float32 /*z*/, Float32& height, Float32 normal[ 3 ] )
{
    height = *static_cast< Float32* >( user );
    normal[ 0 ] = 0.0f; normal[ 1 ] = 1.0f; normal[ 2 ] = 0.0f;
    return true;
}

/** A plane that rises 1 per metre along x: normal ( -sin 45, cos 45, 0 ) */
bool
SlopedGround( void* /*user*/, Float32 x, Float32 /*z*/, Float32& height, Float32 normal[ 3 ] )
{
    height = x;
    normal[ 0 ] = -0.70710678f; normal[ 1 ] = 0.70710678f; normal[ 2 ] = 0.0f;
    return true;
}

bool
NoGround( void* /*user*/, Float32 /*x*/, Float32 /*z*/, Float32& /*height*/, Float32 /*normal*/[ 3 ] )
{
    return false;
}

Float32
HalfWeight( void* /*user*/, Float32 /*x*/, Float32 /*z*/ )
{
    return 0.5f;
}

PLUGINGLUE::OGRE::CFoliageDefinition::SType
MakeGrass( bool grid )
{
    PLUGINGLUE::OGRE::CFoliageDefinition::SType type;
    type.name = "Blade";
    type.densityPerSquareMetre = 1.0f;
    type.useGrid = grid;
    type.placementJitter = 0.0f;
    type.scaleMin[ 0 ] = type.scaleMin[ 1 ] = type.scaleMin[ 2 ] = 1.0f;
    type.scaleMax[ 0 ] = type.scaleMax[ 1 ] = type.scaleMax[ 2 ] = 1.0f;
    return type;
}

}

/*-------------------------------------------------------------------------*/

void
PerformFoliageFormatTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "pluginglueOGRE.FoliageFormats" );

    GUCEF_TESTFW_TESTCASE( "Foliage definition: a type, a grass type of two varieties, a spawner and a wind entry survive serialisation and cloning" )
        try
        {
            const TDefinition source = MakeDefinition();
            CORE::CString problem;
            ASSERT_TRUE( source.Validate( problem ) );
            ASSERT_FALSE( source.IsEmpty() );
            ASSERT_TRUE( TDefinition().IsEmpty() );

            CORE::CDataNode document( "foliage", GUCEF_DATATYPE_OBJECT );
            const CORE::CDataNodeSerializableSettings settings;
            ASSERT_TRUE( source.Serialize( document, settings ) );
            ASSERT_TRUE( CORE::CString( "gupfoliage" ) == document.GetAttributeValueOrChildValueByName( "format" ).AsString() );
            ASSERT_TRUE( 1 == document.GetAttributeValueOrChildValueByName( "version" ).AsUInt32( 0 ) );
            TDefinition back;
            ASSERT_TRUE( back.Deserialize( document, settings ) );
            ASSERT_TRUE( Same( source, back ) );
            ASSERT_TRUE( GUCEF_NULL != back.FindType( "Pine" ) && GUCEF_NULL == back.FindType( "Oak" ) );
            ASSERT_TRUE( 2 == back.grassTypes[ 0 ].varieties.size() && Near( back.grassTypes[ 0 ].varieties[ 1 ].densityPerSquareMetre, 2.0 ) );
            ASSERT_TRUE( PLUGINGLUE::OGRE::FOLIAGESCALING_LOCKXY == back.types[ 0 ].scaling && 2 == back.types[ 0 ].excludeLayers.size() );

            CORE::CICloneable* clone = source.Clone();
            ASSERT_TRUE( GUCEF_NULL != clone && Same( source, *static_cast< TDefinition* >( clone ) ) );
            delete clone;
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Foliage definition: another format or a version of a later build is refused" )
        try
        {
            const TDefinition source = MakeDefinition();
            const CORE::CDataNodeSerializableSettings settings;
            CORE::CDataNode document( "foliage", GUCEF_DATATYPE_OBJECT );
            ASSERT_TRUE( source.Serialize( document, settings ) );

            CORE::CDataNode otherFormat( document );
            otherFormat.SetAttribute( "format", CORE::CString( "gupterrain" ) );
            TDefinition refused;
            ASSERT_FALSE( refused.Deserialize( otherFormat, settings ) );

            CORE::CDataNode newer( document );
            newer.SetAttribute( "version", 2 );
            ASSERT_FALSE( refused.Deserialize( newer, settings ) );
            CORE::CDataNode older( document );
            older.SetAttribute( "version", 0 );
            ASSERT_FALSE( refused.Deserialize( older, settings ) );
            ASSERT_TRUE( refused.IsEmpty() );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Foliage definition: Validate rejects a missing or doubled name, a negative density, a scale interval turned around and a jitter above 1" )
        try
        {
            CORE::CString problem;
            TDefinition d = MakeDefinition();
            d.types[ 0 ].name = CORE::CString::Empty;
            ASSERT_FALSE( d.Validate( problem ) );

            d = MakeDefinition();
            d.types.push_back( d.types[ 0 ] );
            ASSERT_FALSE( d.Validate( problem ) );
            ASSERT_TRUE( problem.HasSubstr( "used twice" ) >= 0 );

            d = MakeDefinition();
            d.types[ 0 ].densityPerSquareMetre = -1.0f;
            ASSERT_FALSE( d.Validate( problem ) );

            d = MakeDefinition();
            d.grassTypes[ 0 ].varieties[ 0 ].scaleMin[ 2 ] = 5.0f;
            ASSERT_FALSE( d.Validate( problem ) );
            ASSERT_TRUE( problem.HasSubstr( "Meadow" ) >= 0 );

            d = MakeDefinition();
            d.types[ 0 ].placementJitter = 2.0f;
            ASSERT_FALSE( d.Validate( problem ) );

            d = MakeDefinition();
            d.types[ 0 ].visibleTo = 20.0f;
            ASSERT_FALSE( d.Validate( problem ) );

            // an invalid definition is not written
            CORE::CDataNode document( "foliage", GUCEF_DATATYPE_OBJECT );
            const CORE::CDataNodeSerializableSettings settings;
            ASSERT_FALSE( d.Serialize( document, settings ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Foliage definition: Load reads a .gupfoliage file of the VFS and reports a file that is none" )
        try
        {
            ASSERT_TRUE( LoadJsonCodec() );
            const CORE::CString dir = MakeCleanTestDir( "foliage_vfs" );
            VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
            ASSERT_TRUE( vfs.AddRoot( dir, "ogre_test_foliage", true, false, "/foliage" ) );

            const TDefinition source = MakeDefinition();
            CORE::CDataNode document( "foliage", GUCEF_DATATYPE_OBJECT );
            const CORE::CDataNodeSerializableSettings settings;
            ASSERT_TRUE( source.Serialize( document, settings ) );
            ASSERT_TRUE( vfs.StoreAsFile( "/foliage/pines.gupfoliage", document, "json", true ) );
            ASSERT_TRUE( WriteTestFile( dir + "/broken.gupfoliage", "this is not json" ) );

            TDefinition loaded;
            CORE::CString problem;
            ASSERT_TRUE( TDefinition::Load( "/foliage/pines.gupfoliage", loaded, problem ) );
            ASSERT_TRUE( Same( source, loaded ) );
            ASSERT_FALSE( TDefinition::Load( "/foliage/broken.gupfoliage", loaded, problem ) );
            ASSERT_FALSE( problem.IsNULLOrEmpty() );
            ASSERT_FALSE( TDefinition::Load( "/foliage/missing.gupfoliage", loaded, problem ) );
            vfs.UnmountArchiveByName( "ogre_test_foliage" );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Instance batch file: two batches of three and no instances are saved with the header GUPI and loaded again" )
        try
        {
            TBatchFile file;
            file.batches.push_back( MakeBatch( "Pine", 3 ) );
            file.batches.push_back( MakeBatch( "Empty", 0 ) );

            CORE::CDynamicBuffer buffer;
            CORE::CDynamicBufferAccess access( buffer );
            ASSERT_TRUE( file.Save( access ) );
            ASSERT_TRUE( buffer.GetDataSize() > 12 );
            const char* bytes = static_cast< const char* >( buffer.GetConstBufferPtr() );
            ASSERT_TRUE( 0 == memcmp( bytes, "GUPI", 4 ) && 1 == (UInt8) bytes[ 4 ] && 0 == (UInt8) bytes[ 5 ] && 2 == (UInt8) bytes[ 8 ] );

            CORE::CDynamicBufferAccess reading( buffer );
            TBatchFile back;
            CORE::CString problem;
            ASSERT_TRUE( back.Load( reading, problem ) );
            ASSERT_TRUE( 2 == back.batches.size() );
            ASSERT_TRUE( SameBatch( file.batches[ 0 ], back.batches[ 0 ] ) && SameBatch( file.batches[ 1 ], back.batches[ 1 ] ) );
            ASSERT_TRUE( 3 == back.batches[ 0 ].GetInstanceCount() && 0 == back.batches[ 1 ].GetInstanceCount() && 2 == back.batches[ 0 ].materials.size() );
            ASSERT_TRUE( back.batches[ 0 ].materials[ 0 ].IsNULLOrEmpty() && "Content/F/MI_Bark.material" == back.batches[ 0 ].materials[ 1 ] );
            ASSERT_TRUE( 3 == back.batches[ 0 ].foliageType && !back.batches[ 0 ].castShadows );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Instance batch file: a stream that is cut short, has another magic or version, or counts more than fits is refused with a text" )
        try
        {
            TBatchFile file;
            file.batches.push_back( MakeBatch( "Pine", 3 ) );
            CORE::CDynamicBuffer buffer;
            CORE::CDynamicBufferAccess access( buffer );
            ASSERT_TRUE( file.Save( access ) );
            const UInt32 size = buffer.GetDataSize();

            // every cut of the file, from the magic to one byte short, is refused
            for ( UInt32 cut=0; cut<size; cut += 7 )
            {
                CORE::CDynamicBuffer shortBuffer;
                shortBuffer.CopyFrom( cut, buffer.GetConstBufferPtr() );
                CORE::CDynamicBufferAccess shortAccess( shortBuffer );
                TBatchFile refused;
                CORE::CString problem;
                ASSERT_FALSE( refused.Load( shortAccess, problem ) );
                ASSERT_FALSE( problem.IsNULLOrEmpty() );
            }
            {
                CORE::CDynamicBuffer oneShort;
                oneShort.CopyFrom( size - 1, buffer.GetConstBufferPtr() );
                CORE::CDynamicBufferAccess oneShortAccess( oneShort );
                TBatchFile refused;
                CORE::CString problem;
                ASSERT_FALSE( refused.Load( oneShortAccess, problem ) );
            }

            CORE::CDynamicBuffer damaged( buffer );
            static_cast< char* >( damaged.GetBufferPtr() )[ 0 ] = 'X';
            CORE::CDynamicBufferAccess magicAccess( damaged );
            TBatchFile refused;
            CORE::CString problem;
            ASSERT_FALSE( refused.Load( magicAccess, problem ) );
            ASSERT_TRUE( problem.HasSubstr( "GUPI" ) >= 0 );

            CORE::CDynamicBuffer newer( buffer );
            static_cast< char* >( newer.GetBufferPtr() )[ 4 ] = 2;
            CORE::CDynamicBufferAccess versionAccess( newer );
            ASSERT_FALSE( refused.Load( versionAccess, problem ) );
            ASSERT_TRUE( problem.HasSubstr( "version 2" ) >= 0 );

            // the batch count of a small file cannot be four billion
            CORE::CDynamicBuffer many( buffer );
            for ( UInt32 c=8; c<12; ++c )
                static_cast< char* >( many.GetBufferPtr() )[ c ] = (char) 0xFF;
            CORE::CDynamicBufferAccess manyAccess( many );
            ASSERT_FALSE( refused.Load( manyAccess, problem ) );
            ASSERT_TRUE( refused.batches.empty() );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Instance batch file: ComputeOriginAndBounds takes the rounded centre of the positions as origin and can be repeated" )
        try
        {
            TBatchFile::SBatch b;
            const Float32 rotation[ 4 ] = { 0.0f, 0.0f, 0.0f, 1.0f };
            const Float32 scale[ 3 ] = { 1.0f, 1.0f, 1.0f };
            const Float32 first[ 3 ] = { 10.2f, 0.0f, -3.0f };
            const Float32 second[ 3 ] = { 12.9f, 4.0f, 1.0f };
            b.AddInstance( first, rotation, scale );
            b.AddInstance( second, rotation, scale );
            TBatchFile::ComputeOriginAndBounds( b );
            ASSERT_TRUE( Near( b.origin[ 0 ], 12.0 ) && Near( b.origin[ 1 ], 2.0 ) && Near( b.origin[ 2 ], -1.0 ) );
            ASSERT_TRUE( Near( b.boundsMin[ 0 ], -1.8, 1e-5 ) && Near( b.boundsMin[ 1 ], -2.0 ) && Near( b.boundsMin[ 2 ], -2.0 ) );
            ASSERT_TRUE( Near( b.boundsMax[ 0 ], 0.9, 1e-5 ) && Near( b.boundsMax[ 1 ], 2.0 ) && Near( b.boundsMax[ 2 ], 2.0 ) );
            ASSERT_TRUE( Near( b.transforms[ 0 ], -1.8, 1e-5 ) && Near( b.transforms[ 2 ], -2.0 ) && Near( b.transforms[ TBatchFile::FloatsPerInstance ], 0.9, 1e-5 ) );
            // the world position stays what it was
            ASSERT_TRUE( Near( b.origin[ 0 ] + b.transforms[ 0 ], 10.2, 1e-5 ) );

            const TBatchFile::SBatch once = b;
            TBatchFile::ComputeOriginAndBounds( b );
            ASSERT_TRUE( SameBatch( once, b ) );

            TBatchFile::SBatch empty;
            empty.origin[ 0 ] = 5.0;
            TBatchFile::ComputeOriginAndBounds( empty );
            ASSERT_TRUE( Near( empty.origin[ 0 ], 0.0 ) && Near( empty.boundsMax[ 2 ], 0.0 ) );

            // a batch far from the origin keeps its digits in the stored positions
            TBatchFile::SBatch far;
            const Float32 farFirst[ 3 ] = { 100000.25f, 0.0f, 0.0f };
            const Float32 farSecond[ 3 ] = { 100010.5f, 0.0f, 0.0f };
            far.AddInstance( farFirst, rotation, scale );
            far.AddInstance( farSecond, rotation, scale );
            TBatchFile::ComputeOriginAndBounds( far );
            ASSERT_TRUE( Near( far.origin[ 0 ], 100005.0 ) && Near( far.transforms[ 0 ], -4.75 ) && Near( far.transforms[ TBatchFile::FloatsPerInstance ], 5.5 ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Instance batch file: SaveFile and LoadFile write and read a .gupinst file of the VFS" )
        try
        {
            const CORE::CString dir = MakeCleanTestDir( "instances_vfs" );
            VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
            ASSERT_TRUE( vfs.AddRoot( dir, "ogre_test_instances", true, false, "/instances" ) );

            TBatchFile file;
            file.batches.push_back( MakeBatch( "Pine", 5 ) );
            CORE::CString problem;
            ASSERT_TRUE( file.SaveFile( "/instances/level.gupinst", problem ) );
            TBatchFile back;
            ASSERT_TRUE( back.LoadFile( "/instances/level.gupinst", problem ) );
            ASSERT_TRUE( 1 == back.batches.size() && SameBatch( file.batches[ 0 ], back.batches[ 0 ] ) );
            ASSERT_FALSE( back.LoadFile( "/instances/missing.gupinst", problem ) );
            ASSERT_FALSE( problem.IsNULLOrEmpty() );
            vfs.UnmountArchiveByName( "ogre_test_instances" );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Grass scatter: density 1 per square metre on a grid without jitter gives the 16 centres of a 4 m cell; the same seed gives the same instances" )
        try
        {
            Float32 ground = 2.0f;
            PLUGINGLUE::OGRE::CInstanceBatchFile::SBatch batch;
            ASSERT_TRUE( 16 == TScatter::ScatterCell( MakeGrass( true ), 7, 8.0f, -4.0f, 4.0f, GUCEF_NULL, GUCEF_NULL, &FlatGround, &ground, batch ) );
            ASSERT_TRUE( 16 * PLUGINGLUE::OGRE::CInstanceBatchFile::FloatsPerInstance == batch.transforms.size() );
            for ( UInt32 i=0; i<16; ++i )
            {
                const Float32* t = &batch.transforms[ i * 10 ];
                ASSERT_TRUE( fabsf( t[ 0 ] - ( 8.5f + (Float32) ( i % 4 ) ) ) < 1.0e-4f && fabsf( t[ 2 ] - ( -3.5f + (Float32) ( i / 4 ) ) ) < 1.0e-4f );
                ASSERT_TRUE( 2.0f == t[ 1 ] && 1.0f == t[ 6 ] && 1.0f == t[ 7 ] && 1.0f == t[ 9 ] );
            }

            // a weight of 0.5 thins the 256 candidates of a 16 m cell to about half, the same way for the same seed
            PLUGINGLUE::OGRE::CInstanceBatchFile::SBatch a, b, c;
            const UInt32 countA = TScatter::ScatterCell( MakeGrass( true ), 11, 0.0f, 0.0f, 16.0f, &HalfWeight, GUCEF_NULL, &FlatGround, &ground, a );
            const UInt32 countB = TScatter::ScatterCell( MakeGrass( true ), 11, 0.0f, 0.0f, 16.0f, &HalfWeight, GUCEF_NULL, &FlatGround, &ground, b );
            TScatter::ScatterCell( MakeGrass( true ), 12, 0.0f, 0.0f, 16.0f, &HalfWeight, GUCEF_NULL, &FlatGround, &ground, c );
            ASSERT_TRUE( countA > 96 && countA < 160 );
            ASSERT_TRUE( countA == countB && a.transforms == b.transforms );
            ASSERT_TRUE( a.transforms != c.transforms );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Grass scatter: full jitter stays inside the cell, uniform scale is one factor in the range, random mode gives density times area instances" )
        try
        {
            Float32 ground = 0.0f;
            PLUGINGLUE::OGRE::CFoliageDefinition::SType type = MakeGrass( true );
            type.placementJitter = 1.0f;
            type.scaleMin[ 0 ] = 1.0f;
            type.scaleMax[ 0 ] = 2.0f;
            type.randomYaw = true;
            PLUGINGLUE::OGRE::CInstanceBatchFile::SBatch batch;
            ASSERT_TRUE( 100 == TScatter::ScatterCell( type, 3, -20.0f, 30.0f, 10.0f, GUCEF_NULL, GUCEF_NULL, &FlatGround, &ground, batch ) );
            for ( UInt32 i=0; i<100; ++i )
            {
                const Float32* t = &batch.transforms[ i * 10 ];
                ASSERT_TRUE( t[ 0 ] >= -20.0f && t[ 0 ] <= -10.0f && t[ 2 ] >= 30.0f && t[ 2 ] <= 40.0f );
                ASSERT_TRUE( t[ 7 ] >= 1.0f && t[ 7 ] <= 2.0f && t[ 7 ] == t[ 8 ] && t[ 8 ] == t[ 9 ] );
                ASSERT_TRUE( fabsf( t[ 3 ] * t[ 3 ] + t[ 4 ] * t[ 4 ] + t[ 5 ] * t[ 5 ] + t[ 6 ] * t[ 6 ] - 1.0f ) < 1.0e-5f && 0.0f == t[ 3 ] && 0.0f == t[ 5 ] );
            }

            // the Halton candidates: 20 x 20 m at 1 per square metre is 400 instances, all inside the cell
            PLUGINGLUE::OGRE::CInstanceBatchFile::SBatch random;
            ASSERT_TRUE( 400 == TScatter::ScatterCell( MakeGrass( false ), 5, 0.0f, 0.0f, 20.0f, GUCEF_NULL, GUCEF_NULL, &FlatGround, &ground, random ) );
            for ( UInt32 i=0; i<400; ++i )
                ASSERT_TRUE( random.transforms[ i * 10 ] >= 0.0f && random.transforms[ i * 10 ] < 20.0f && random.transforms[ i * 10 + 2 ] >= 0.0f && random.transforms[ i * 10 + 2 ] < 20.0f );

            // a density of 0.5 per square metre in a 1 m cell: 0 or 1 instance by the draw, over many seeds close to one half
            PLUGINGLUE::OGRE::CFoliageDefinition::SType sparse = MakeGrass( false );
            sparse.densityPerSquareMetre = 0.5f;
            UInt32 total = 0;
            for ( UInt32 seed=0; seed<400; ++seed )
            {
                PLUGINGLUE::OGRE::CInstanceBatchFile::SBatch one;
                total += TScatter::ScatterCell( sparse, seed, 0.0f, 0.0f, 1.0f, GUCEF_NULL, GUCEF_NULL, &FlatGround, &ground, one );
            }
            ASSERT_TRUE( total > 160 && total < 240 );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Grass scatter: align to the surface turns the up axis onto the normal, slope and ground limits leave instances out, the cell seed is stable" )
        try
        {
            PLUGINGLUE::OGRE::CFoliageDefinition::SType type = MakeGrass( true );
            type.alignToNormal = true;
            PLUGINGLUE::OGRE::CInstanceBatchFile::SBatch batch;
            ASSERT_TRUE( 4 == TScatter::ScatterCell( type, 1, 0.0f, 0.0f, 2.0f, GUCEF_NULL, GUCEF_NULL, &SlopedGround, GUCEF_NULL, batch ) );
            for ( UInt32 i=0; i<4; ++i )
            {
                const Float32* t = &batch.transforms[ i * 10 ];
                // the image of ( 0, 1, 0 ) under the quaternion ( x, y, z, w )
                const Float32 up[ 3 ] = { 2.0f * ( t[ 3 ] * t[ 4 ] - t[ 5 ] * t[ 6 ] ), 1.0f - 2.0f * ( t[ 3 ] * t[ 3 ] + t[ 5 ] * t[ 5 ] ), 2.0f * ( t[ 4 ] * t[ 5 ] + t[ 3 ] * t[ 6 ] ) };
                ASSERT_TRUE( fabsf( up[ 0 ] + 0.70710678f ) < 1.0e-5f && fabsf( up[ 1 ] - 0.70710678f ) < 1.0e-5f && fabsf( up[ 2 ] ) < 1.0e-5f );
            }

            // limited to 20 degrees of slope: the 45 degree plane has no instance; without ground there is none either
            PLUGINGLUE::OGRE::CFoliageDefinition::SType flatOnly = MakeGrass( true );
            flatOnly.groundSlopeMax = 20.0f;
            PLUGINGLUE::OGRE::CInstanceBatchFile::SBatch none;
            ASSERT_TRUE( 0 == TScatter::ScatterCell( flatOnly, 1, 0.0f, 0.0f, 2.0f, GUCEF_NULL, GUCEF_NULL, &SlopedGround, GUCEF_NULL, none ) );
            ASSERT_TRUE( 0 == TScatter::ScatterCell( MakeGrass( true ), 1, 0.0f, 0.0f, 2.0f, GUCEF_NULL, GUCEF_NULL, &NoGround, GUCEF_NULL, none ) );
            ASSERT_TRUE( none.transforms.empty() );

            // a height window: the plane rises 1 per metre along x, instances above 1 m are left out: the two at x = 0.5 stay
            PLUGINGLUE::OGRE::CFoliageDefinition::SType window = MakeGrass( true );
            window.heightMin = 0.0f;
            window.heightMax = 1.0f;
            PLUGINGLUE::OGRE::CInstanceBatchFile::SBatch low;
            ASSERT_TRUE( 2 == TScatter::ScatterCell( window, 1, 0.0f, 0.0f, 2.0f, GUCEF_NULL, GUCEF_NULL, &SlopedGround, GUCEF_NULL, low ) );

            ASSERT_TRUE( 1772651675U == TScatter::CellSeed( "Landscape", "Grass", 1, 3, -2 ) );
            ASSERT_TRUE( 2167611604U == TScatter::CellSeed( "Landscape", "Grass", 1, 4, -2 ) );
            ASSERT_TRUE( TScatter::CellSeed( "Landscape", "Grass", 1, 3, -2 ) != TScatter::CellSeed( "Landscape", "Grass", 2, 3, -2 ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END
}


/*-------------------------------------------------------------------------*/
