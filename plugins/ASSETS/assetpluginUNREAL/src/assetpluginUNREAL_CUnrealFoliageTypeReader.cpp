/*
 *  assetpluginUNREAL: Reads foliage types, grass types and procedural foliage spawners of Unreal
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

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALFOLIAGETYPEREADER_H
#include "assetpluginUNREAL_CUnrealFoliageTypeReader.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALFOLIAGETYPEREADER_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALFOLIAGETYPEREADER_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALEXPORTPROPERTYCACHE_H
#include "assetpluginUNREAL_CUnrealExportPropertyCache.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALEXPORTPROPERTYCACHE_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALEXPORTPROPERTYCACHE_H ? */

#ifndef ASSETCONVERTERLIB_CASSETREFERENCE_H
#include "AssetConverterLib_CAssetReference.h"
#define ASSETCONVERTERLIB_CASSETREFERENCE_H
#endif /* ASSETCONVERTERLIB_CASSETREFERENCE_H ? */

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
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

const char* const CUnrealFoliageTypeReader::WarningPrefix = "warning: ";
const char* const CUnrealFoliageTypeReader::ApproximationPrefix = "approximation: ";

/** The engine states a density per 1000 x 1000 units, the intermediate per square unit */
static const Float64 DensityUnitArea = 1000000.0;

/*-------------------------------------------------------------------------*/

static CORE::CString
JoinPath( const CORE::CString& base, const char* name )
{GUCEF_TRACE;

    return base.IsNULLOrEmpty() ? CORE::CString( name ) : base + "/" + name;
}

/*-------------------------------------------------------------------------*/

/** The enumerator without its type: "EFoliageScaling::LockXY" gives "LockXY" */
static CORE::CString
EnumeratorOf( const CORE::CString& text )
{GUCEF_TRACE;

    const Int32 at = text.HasSubstr( "::" );
    return at < 0 ? text : text.SubstrFromRange( (UInt32) at + 2, text.Length() );
}

/*-------------------------------------------------------------------------*/

static ASSETCONVERTER::CAssetFoliageType::TScaling
ScalingOf( const CORE::CString& text )
{GUCEF_TRACE;

    const CORE::CString name = EnumeratorOf( text );
    if ( "Free" == name )
        return ASSETCONVERTER::CAssetFoliageType::SCALING_FREE;
    if ( "LockXY" == name )
        return ASSETCONVERTER::CAssetFoliageType::SCALING_LOCKXY;
    if ( "LockXZ" == name )
        return ASSETCONVERTER::CAssetFoliageType::SCALING_LOCKXZ;
    if ( "LockYZ" == name )
        return ASSETCONVERTER::CAssetFoliageType::SCALING_LOCKYZ;
    return ASSETCONVERTER::CAssetFoliageType::SCALING_UNIFORM;
}

/*-------------------------------------------------------------------------*/

/** Min and Max members of the interval struct at 'path' */
static void
ReadInterval( const CUnrealObjectProperties& values, const CORE::CString& path, Float64 defaultMin, Float64 defaultMax, Float32& minimum, Float32& maximum )
{GUCEF_TRACE;

    minimum = (Float32) values.GetDouble( path + "/Min", defaultMin );
    maximum = (Float32) values.GetDouble( path + "/Max", defaultMax );
}

/*-------------------------------------------------------------------------*/

/** The scale intervals of the three axes; the axes the scaling locks follow the axis they are locked to */
static void
ReadScale( const CUnrealObjectProperties& values, const CORE::CString& base, ASSETCONVERTER::CAssetFoliageType& out )
{GUCEF_TRACE;

    static const char* const axes[ 3 ] = { "ScaleX", "ScaleY", "ScaleZ" };
    for ( UInt32 a=0; a<3; ++a )
        ReadInterval( values, JoinPath( base, axes[ a ] ), 1.0, 1.0, out.scaleMin[ a ], out.scaleMax[ a ] );
    switch ( out.scaling )
    {
        case ASSETCONVERTER::CAssetFoliageType::SCALING_FREE:
            break;
        case ASSETCONVERTER::CAssetFoliageType::SCALING_LOCKXY:
            out.scaleMin[ 1 ] = out.scaleMin[ 0 ];
            out.scaleMax[ 1 ] = out.scaleMax[ 0 ];
            break;
        case ASSETCONVERTER::CAssetFoliageType::SCALING_LOCKXZ:
            out.scaleMin[ 2 ] = out.scaleMin[ 0 ];
            out.scaleMax[ 2 ] = out.scaleMax[ 0 ];
            break;
        case ASSETCONVERTER::CAssetFoliageType::SCALING_LOCKYZ:
            out.scaleMin[ 2 ] = out.scaleMin[ 1 ];
            out.scaleMax[ 2 ] = out.scaleMax[ 1 ];
            break;
        default:
            for ( UInt32 a=1; a<3; ++a )
            {
                out.scaleMin[ a ] = out.scaleMin[ 0 ];
                out.scaleMax[ a ] = out.scaleMax[ 0 ];
            }
            break;
    }
}

/*-------------------------------------------------------------------------*/

/** The VFS path of an object of the pack, else its object path (the unresolved reference is recorded by the resolver) */
static CORE::CString
ResolveObject( const CORE::CString& objectPath, const CORE::CString& kind, const CUnrealObjectPathResolver* resolver, bool& resolved )
{GUCEF_TRACE;

    resolved = false;
    if ( objectPath.IsNULLOrEmpty() )
        return objectPath;
    CORE::CString vfsPath;
    if ( GUCEF_NULL != resolver && resolver->ResolveReference( objectPath, kind, vfsPath, true ) )
    {
        resolved = true;
        return vfsPath;
    }
    return objectPath;
}

/*-------------------------------------------------------------------------*/

static void
ReadMesh( const CUnrealObjectProperties& values, const CORE::CString& meshPath, const CORE::CString& materialsPath, const CORE::CString& subject,
          const CUnrealObjectPathResolver* resolver, ASSETCONVERTER::CAssetFoliageType& out, CORE::CString::StringVector& notes )
{GUCEF_TRACE;

    const CORE::CString objectPath = values.GetString( meshPath );
    if ( !objectPath.IsNULLOrEmpty() )
    {
        bool resolved = false;
        out.mesh = ResolveObject( objectPath, ASSETCONVERTER::CAssetReference::KindUsesMesh, resolver, resolved );
        out.extras.SetAttribute( "meshObjectPath", objectPath );
        if ( !resolved && GUCEF_NULL != resolver )
            notes.push_back( CORE::CString( CUnrealFoliageTypeReader::WarningPrefix ) + "the mesh " + objectPath + " of " + subject + " is not in the pack: the object path is kept" );
    }
    const UInt32 materialCount = values.GetCount( materialsPath );
    bool any = false;
    for ( UInt32 m=0; m<materialCount; ++m )
    {
        const CORE::CString objectOfSlot = values.GetString( materialsPath + "/" + CORE::UInt32ToString( m ) );
        bool resolved = false;
        out.overrideMaterials.push_back( ResolveObject( objectOfSlot, ASSETCONVERTER::CAssetReference::KindUsesMaterial, resolver, resolved ) );
        any = any || !objectOfSlot.IsNULLOrEmpty();
    }
    if ( !any )
        out.overrideMaterials.clear();
}

/*-------------------------------------------------------------------------*/

/** Copies the properties of 'values' (the root) that the reader has no member for into the extras of 'out' */
static void
CopyOtherProperties( const CUnrealObjectProperties& values, const char* const* handled, ASSETCONVERTER::CAssetFoliageType& out )
{GUCEF_TRACE;

    const CORE::CDataNode* root = values.Find( CORE::CString::Empty );
    if ( GUCEF_NULL == root )
        return;
    for ( const CORE::CDataNode* child = root->GetFirstChild(); GUCEF_NULL != child; child = child->GetNext() )
    {
        const CORE::CString& name = child->GetName();
        bool skip = false;
        for ( const char* const* h = handled; GUCEF_NULL != *h && !skip; ++h )
            skip = name == *h;
        if ( !skip && 0 == name.HasSubstr( "Reapply", true ) )
            skip = true;
        if ( !skip )
            out.extras.AddChild( *child );
    }
}

/*-------------------------------------------------------------------------*/

static const char* const g_foliageHandled[] =
{
    "Mesh", "OverrideMaterials", "NaniteOverrideMaterials", "ComponentClass", "Density", "Radius", "Scaling", "ScaleX", "ScaleY", "ScaleZ",
    "AlignToNormal", "AlignMaxAngle", "RandomYaw", "RandomPitchAngle", "GroundSlopeAngle", "Height", "ZOffset", "CullDistance",
    "WorldPositionOffsetDisableDistance", "CastShadow", "bCastDynamicShadow", "BodyInstance", "LandscapeLayers", "LandscapeLayer",
    "ExclusionLandscapeLayers", "MinimumLayerWeight", "MinimumExclusionLayerWeight", "UpdateGuid", "ScaleCurve", "DensityFalloff", GUCEF_NULL
};

/*-------------------------------------------------------------------------*/

static void
ReadLayerNames( const CUnrealObjectProperties& values, const CORE::CString& path, CORE::CString::StringVector& out )
{GUCEF_TRACE;

    const UInt32 count = values.GetCount( path );
    for ( UInt32 i=0; i<count; ++i )
    {
        const CORE::CString layer = values.GetString( path + "/" + CORE::UInt32ToString( i ) );
        if ( !layer.IsNULLOrEmpty() )
            out.push_back( layer );
    }
}

/*-------------------------------------------------------------------------*/

bool
CUnrealFoliageTypeReader::FromProperties( const CUnrealObjectProperties& values, const CORE::CString& className, const CORE::CString& name,
                                          const CUnrealObjectPathResolver* resolver, ASSETCONVERTER::CAssetFoliageType& out, CORE::CString::StringVector& notes )
{GUCEF_TRACE;

    out = ASSETCONVERTER::CAssetFoliageType();
    out.name = name;

    ReadMesh( values, "Mesh", "OverrideMaterials", name, resolver, out, notes );
    if ( values.GetCount( "NaniteOverrideMaterials" ) > 0 )
        notes.push_back( "the Nanite override materials of " + name + " are not carried: the override materials are" );
    if ( values.Has( "ComponentClass" ) && values.GetString( "ComponentClass" ).HasSubstr( "FoliageInstancedStaticMeshComponent" ) < 0 )
        notes.push_back( "the foliage type " + name + " names the component class " + values.GetString( "ComponentClass" ) + ": the instances are placed as for the default class" );

    out.density = (Float32) ( values.GetDouble( "Density", 100.0 ) / DensityUnitArea );
    out.radius = (Float32) values.GetDouble( "Radius", 0.0 );
    out.scaling = ScalingOf( values.GetString( "Scaling", "Uniform" ) );
    ReadScale( values, CORE::CString::Empty, out );
    out.alignToNormal = values.GetBool( "AlignToNormal", true );
    out.alignMaxAngle = (Float32) values.GetDouble( "AlignMaxAngle", 0.0 );
    out.randomYaw = values.GetBool( "RandomYaw", true );
    out.randomPitchAngle = (Float32) values.GetDouble( "RandomPitchAngle", 0.0 );
    ReadInterval( values, "GroundSlopeAngle", 0.0, 45.0, out.groundSlopeMin, out.groundSlopeMax );
    ReadInterval( values, "Height", -262144.0, 262144.0, out.heightMin, out.heightMax );
    ReadInterval( values, "ZOffset", 0.0, 0.0, out.zOffsetMin, out.zOffsetMax );
    ReadInterval( values, "CullDistance", 0.0, 0.0, out.cullStart, out.cullEnd );
    out.windDisableDistance = (Float32) values.GetDouble( "WorldPositionOffsetDisableDistance", 0.0 );
    out.castShadows = values.GetBool( "CastShadow", true ) && values.GetBool( "bCastDynamicShadow", true );
    out.collisionProfile = values.GetString( "BodyInstance/CollisionProfileName", "NoCollision" );
    if ( values.Has( "LandscapeLayers" ) )
        ReadLayerNames( values, "LandscapeLayers", out.includeLayers );
    else
    if ( values.Has( "LandscapeLayer" ) && !values.GetString( "LandscapeLayer" ).IsNULLOrEmpty() && "None" != values.GetString( "LandscapeLayer" ) )
        out.includeLayers.push_back( values.GetString( "LandscapeLayer" ) );
    ReadLayerNames( values, "ExclusionLandscapeLayers", out.excludeLayers );
    out.minimumLayerWeight = (Float32) values.GetDouble( "MinimumLayerWeight", 0.5 );
    out.minimumExclusionLayerWeight = (Float32) values.GetDouble( "MinimumExclusionLayerWeight", 0.5 );
    out.useGrid = false;
    out.placementJitter = 0.0f;

    CopyOtherProperties( values, g_foliageHandled, out );
    if ( "FoliageType_Actor" == className )
        out.extras.SetAttribute( "foliageTypeClass", className );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CUnrealFoliageTypeReader::ReadFoliageType( CUnrealPackage& package, UInt32 exportIndex, const CUnrealObjectPathResolver* resolver,
                                           ASSETCONVERTER::CAssetFoliageType& out, CORE::CString::StringVector& notes, CORE::CString& error )
{GUCEF_TRACE;

    const CUnrealPackage::TExportVector& exports = package.GetExports();
    if ( exportIndex >= exports.size() )
    {
        error = "The export " + CORE::UInt32ToString( exportIndex ) + " does not exist";
        return false;
    }
    CUnrealExportPropertyCache cache;
    const CORE::CDataNode* root = cache.Get( package, (Int32) exportIndex );
    if ( GUCEF_NULL == root )
    {
        error = "The properties of the foliage type " + exports[ exportIndex ].objectName + " cannot be read: " + cache.GetError();
        return false;
    }
    const CUnrealObjectProperties values( *root );
    return FromProperties( values, package.GetClassName( exports[ exportIndex ] ), exports[ exportIndex ].objectName, resolver, out, notes );
}

/*-------------------------------------------------------------------------*/

/** The value of a per platform or per quality level property: its attribute "default" */
static Float64
ReadPerValue( const CUnrealObjectProperties& values, const CORE::CString& path, Float64 defaultValue )
{GUCEF_TRACE;

    return values.GetComponent( path, "default", defaultValue );
}

/*-------------------------------------------------------------------------*/

static const char* const g_varietyHandled[] =
{
    "GrassMesh", "OverrideMaterials", "GrassDensity", "GrassDensityQuality", "bUseGrid", "PlacementJitter", "StartCullDistance", "StartCullDistanceQuality",
    "EndCullDistance", "EndCullDistanceQuality", "Scaling", "ScaleX", "ScaleY", "ScaleZ", "RandomRotation", "AlignToSurface", "bCastDynamicShadow",
    "InstanceWorldPositionOffsetDisableDistance", GUCEF_NULL
};

/*-------------------------------------------------------------------------*/

/** One grass variety: a struct of GrassVarieties at 'base', or the properties of a legacy asset at the root (base empty) */
static void
ReadVariety( const CUnrealObjectProperties& values, const CORE::CString& base, const CORE::CString& name, const CUnrealObjectPathResolver* resolver,
             ASSETCONVERTER::CAssetFoliageType& out, CORE::CString::StringVector& notes )
{GUCEF_TRACE;

    out = ASSETCONVERTER::CAssetFoliageType();
    out.name = name;
    ReadMesh( values, JoinPath( base, "GrassMesh" ), JoinPath( base, "OverrideMaterials" ), name, resolver, out, notes );

    const CORE::CString densityQuality = JoinPath( base, "GrassDensityQuality" );
    const Float64 density = values.Has( densityQuality ) ? ReadPerValue( values, densityQuality, 400.0 ) : ReadPerValue( values, JoinPath( base, "GrassDensity" ), 400.0 );
    out.density = (Float32) ( density / DensityUnitArea );
    out.useGrid = values.GetBool( JoinPath( base, "bUseGrid" ), true );
    out.placementJitter = (Float32) values.GetDouble( JoinPath( base, "PlacementJitter" ), 1.0 );

    const CORE::CString startQuality = JoinPath( base, "StartCullDistanceQuality" );
    const CORE::CString endQuality = JoinPath( base, "EndCullDistanceQuality" );
    out.cullStart = (Float32) ( values.Has( startQuality ) ? ReadPerValue( values, startQuality, 10000.0 ) : ReadPerValue( values, JoinPath( base, "StartCullDistance" ), 10000.0 ) );
    out.cullEnd = (Float32) ( values.Has( endQuality ) ? ReadPerValue( values, endQuality, 10000.0 ) : ReadPerValue( values, JoinPath( base, "EndCullDistance" ), 10000.0 ) );

    out.scaling = ScalingOf( values.GetString( JoinPath( base, "Scaling" ), "Uniform" ) );
    ReadScale( values, base, out );
    out.randomYaw = values.GetBool( JoinPath( base, "RandomRotation" ), true );
    out.alignToNormal = values.GetBool( JoinPath( base, "AlignToSurface" ), true );
    out.castShadows = values.GetBool( JoinPath( base, "bCastDynamicShadow" ), true );
    out.windDisableDistance = (Float32) values.GetDouble( JoinPath( base, "InstanceWorldPositionOffsetDisableDistance" ), 0.0 );
    out.groundSlopeMin = 0.0f;
    out.groundSlopeMax = 90.0f;
    out.heightMin = out.heightMax = 0.0f;

    // the settings of the variety that have no member
    const CORE::CDataNode* varietyNode = values.Find( base );
    if ( GUCEF_NULL != varietyNode )
        for ( const CORE::CDataNode* child = varietyNode->GetFirstChild(); GUCEF_NULL != child; child = child->GetNext() )
        {
            bool skip = false;
            for ( const char* const* h = g_varietyHandled; GUCEF_NULL != *h && !skip; ++h )
                skip = child->GetName() == *h;
            if ( !skip && !base.IsNULLOrEmpty() )
                out.extras.AddChild( *child );
        }
}

/*-------------------------------------------------------------------------*/

bool
CUnrealFoliageTypeReader::ReadGrassType( CUnrealPackage& package, UInt32 exportIndex, const CUnrealObjectPathResolver* resolver,
                                         ASSETCONVERTER::CAssetGrassType& out, CORE::CString::StringVector& notes, CORE::CString& error )
{GUCEF_TRACE;

    out = ASSETCONVERTER::CAssetGrassType();
    const CUnrealPackage::TExportVector& exports = package.GetExports();
    if ( exportIndex >= exports.size() )
    {
        error = "The export " + CORE::UInt32ToString( exportIndex ) + " does not exist";
        return false;
    }
    out.name = exports[ exportIndex ].objectName;
    CUnrealExportPropertyCache cache;
    const CORE::CDataNode* root = cache.Get( package, (Int32) exportIndex );
    if ( GUCEF_NULL == root )
    {
        error = "The properties of the grass type " + out.name + " cannot be read: " + cache.GetError();
        return false;
    }
    const CUnrealObjectProperties values( *root );

    static const char* const legacy[] = { "GrassMesh", "GrassDensity", "PlacementJitter", "StartCullDistance", "EndCullDistance", "RandomRotation", "AlignToSurface", "GrassVarieties", GUCEF_NULL };
    const UInt32 varietyCount = values.GetCount( "GrassVarieties" );
    for ( UInt32 v=0; v<varietyCount; ++v )
    {
        ASSETCONVERTER::CAssetFoliageType variety;
        ReadVariety( values, "GrassVarieties/" + CORE::UInt32ToString( v ), out.name + "_" + CORE::UInt32ToString( v ), resolver, variety, notes );
        if ( variety.mesh.IsNULLOrEmpty() )
            notes.push_back( CORE::CString( WarningPrefix ) + "grass variety " + CORE::UInt32ToString( v ) + " of " + out.name + " without a mesh" );
        out.varieties.push_back( variety );
    }
    if ( 0 == varietyCount && values.Has( "GrassMesh" ) )
    {
        ASSETCONVERTER::CAssetFoliageType variety;
        ReadVariety( values, CORE::CString::Empty, out.name + "_0", resolver, variety, notes );
        notes.push_back( "the grass type " + out.name + " holds the single mesh of the earlier asset layout: converted as one variety" );
        out.varieties.push_back( variety );
    }

    for ( const CORE::CDataNode* child = root->GetFirstChild(); GUCEF_NULL != child; child = child->GetNext() )
    {
        bool skip = false;
        for ( const char* const* h = legacy; GUCEF_NULL != *h && !skip; ++h )
            skip = child->GetName() == *h;
        if ( !skip )
            out.extras.AddChild( *child );
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CUnrealFoliageTypeReader::ReadProceduralSpawner( CUnrealPackage& package, UInt32 exportIndex, const CUnrealObjectPathResolver* resolver,
                                                 CORE::CDataNode& out, CORE::CString::StringVector& notes, CORE::CString& error )
{GUCEF_TRACE;

    (void) resolver;

    const CUnrealPackage::TExportVector& exports = package.GetExports();
    if ( exportIndex >= exports.size() )
    {
        error = "The export " + CORE::UInt32ToString( exportIndex ) + " does not exist";
        return false;
    }
    CUnrealExportPropertyCache cache;
    const CORE::CDataNode* root = cache.Get( package, (Int32) exportIndex );
    if ( GUCEF_NULL == root )
    {
        error = "The properties of the foliage spawner " + exports[ exportIndex ].objectName + " cannot be read: " + cache.GetError();
        return false;
    }
    const CUnrealObjectProperties values( *root );

    out.SetAttribute( "tileSize", (Float32) values.GetDouble( "TileSize", 10000.0 ) );
    out.SetAttribute( "numUniqueTiles", values.GetInt32( "NumUniqueTiles", 10 ) );
    out.SetAttribute( "minimumQuadTreeSize", (Float32) values.GetDouble( "MinimumQuadTreeSize", 100.0 ) );
    out.SetAttribute( "randomSeed", values.GetInt32( "RandomSeed", 42 ) );
    CORE::CDataNode* types = out.AddChild( "types", GUCEF_DATATYPE_ARRAY );
    const UInt32 count = values.GetCount( "FoliageTypes" );
    for ( UInt32 t=0; t<count; ++t )
    {
        const CORE::CString element = "FoliageTypes/" + CORE::UInt32ToString( t );
        const CORE::CString path = values.GetString( element + "/FoliageTypeObject" );
        if ( path.IsNULLOrEmpty() )
        {
            notes.push_back( CORE::CString( WarningPrefix ) + "entry " + CORE::UInt32ToString( t ) + " of the spawner " + exports[ exportIndex ].objectName + " names no foliage type object (a class entry or an object that is not in the package)" );
            continue;
        }
        CORE::CDataNode* entry = types->AddChild( CORE::CString::Empty, GUCEF_DATATYPE_OBJECT );
        entry->SetAttribute( "path", path );
        entry->SetAttribute( "isAsset", values.GetBool( element + "/bIsAsset", true ) );
    }
    return true;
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
