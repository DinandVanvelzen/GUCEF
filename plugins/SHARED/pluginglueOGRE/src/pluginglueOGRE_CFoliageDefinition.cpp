/*
 *  pluginglueOGRE: The foliage definition: placement rules of foliage and grass, spawners and wind of materials, the data of a ".gupfoliage" file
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

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#ifndef GUCEF_VFS_CVFSGLOBAL_H
#include "gucefVFS_CVfsGlobal.h"
#define GUCEF_VFS_CVFSGLOBAL_H
#endif /* GUCEF_VFS_CVFSGLOBAL_H ? */

#ifndef GUCEF_VFS_CVFS_H
#include "gucefVFS_CVFS.h"
#define GUCEF_VFS_CVFS_H
#endif /* GUCEF_VFS_CVFS_H ? */

#include "pluginglueOGRE_CFoliageDefinition.h"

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
//      GLOBAL VARS                                                        //
//                                                                         //
//-------------------------------------------------------------------------*/

const char* const CFoliageDefinition::FormatName = "gupfoliage";
const UInt32 CFoliageDefinition::FormatVersion;
const char* const CFoliageDefinition::FileExtension = "gupfoliage";
const char* const CFoliageDefinition::DefaultCodec = "json";

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

const char* const g_scalingNames[ FOLIAGESCALING_COUNT ] = { "uniform", "free", "lockXY", "lockXZ", "lockYZ" };

CORE::CString
ReadString( const CORE::CDataNode& node, const char* name )
{GUCEF_TRACE;

    return node.GetAttributeValueOrChildValueByName( name ).AsString();
}

bool
IsFiniteNumber( Float32 value )
{GUCEF_TRACE;

    return value == value && value - value == 0.0f;
}

bool
SetFloats( CORE::CDataNode& parent, const char* name, const Float32* values, UInt32 count )
{GUCEF_TRACE;

    CORE::CDataNode* array = parent.AddChild( name, GUCEF_DATATYPE_ARRAY );
    if ( GUCEF_NULL == array )
        return false;
    for ( UInt32 i=0; i<count; ++i )
        array->AddValueAsChild( CORE::CVariant( values[ i ] ) );
    return true;
}

void
GetFloats( const CORE::CDataNode& parent, const char* name, Float32* values, UInt32 count )
{GUCEF_TRACE;

    const CORE::CDataNode* array = parent.FindChild( name );
    if ( GUCEF_NULL == array )
        return;
    UInt32 i = 0;
    for ( const CORE::CDataNode* item = array->GetFirstChild(); GUCEF_NULL != item && i < count; item = item->GetNext(), ++i )
        values[ i ] = item->GetValue().AsFloat32( values[ i ] );
}

bool
SetStrings( CORE::CDataNode& parent, const char* name, const CORE::CString::StringVector& values )
{GUCEF_TRACE;

    CORE::CDataNode* array = parent.AddChild( name, GUCEF_DATATYPE_ARRAY );
    if ( GUCEF_NULL == array )
        return false;
    for ( size_t i=0; i<values.size(); ++i )
        array->AddValueAsChild( CORE::CVariant( values[ i ] ) );
    return true;
}

void
GetStrings( const CORE::CDataNode& parent, const char* name, CORE::CString::StringVector& values )
{GUCEF_TRACE;

    const CORE::CDataNode* array = parent.FindChild( name );
    if ( GUCEF_NULL == array )
        return;
    for ( const CORE::CDataNode* item = array->GetFirstChild(); GUCEF_NULL != item; item = item->GetNext() )
        values.push_back( item->GetValue().AsString() );
}

/** Copies a data tree under the name given */
bool
SetTree( CORE::CDataNode& parent, const char* name, const CORE::CDataNode& tree )
{GUCEF_TRACE;

    CORE::CDataNode* copy = parent.AddChild( tree );
    if ( GUCEF_NULL == copy )
        return false;
    copy->SetName( name );
    return true;
}

bool
SerializeType( CORE::CDataNode& node, const CFoliageDefinition::SType& type )
{GUCEF_TRACE;

    if ( !node.SetAttribute( "name", type.name )                                        ||
         !node.SetAttribute( "mesh", type.mesh )                                        ||
         !node.SetAttribute( "source", type.source )                                    ||
         !node.SetAttribute( "densityPerSquareMetre", type.densityPerSquareMetre )      ||
         !node.SetAttribute( "radius", type.radius )                                    ||
         !node.SetAttribute( "scaling", CORE::CString( CFoliageDefinition::ScalingToString( type.scaling ) ) ) ||
         !node.SetAttribute( "alignToNormal", type.alignToNormal )                      ||
         !node.SetAttribute( "alignMaxAngle", type.alignMaxAngle )                      ||
         !node.SetAttribute( "randomYaw", type.randomYaw )                              ||
         !node.SetAttribute( "randomPitchAngle", type.randomPitchAngle )                ||
         !node.SetAttribute( "groundSlopeMin", type.groundSlopeMin )                    ||
         !node.SetAttribute( "groundSlopeMax", type.groundSlopeMax )                    ||
         !node.SetAttribute( "heightMin", type.heightMin )                              ||
         !node.SetAttribute( "heightMax", type.heightMax )                              ||
         !node.SetAttribute( "zOffsetMin", type.zOffsetMin )                            ||
         !node.SetAttribute( "zOffsetMax", type.zOffsetMax )                            ||
         !node.SetAttribute( "visibleFrom", type.visibleFrom )                          ||
         !node.SetAttribute( "visibleTo", type.visibleTo )                              ||
         !node.SetAttribute( "windDisableDistance", type.windDisableDistance )          ||
         !node.SetAttribute( "castShadows", type.castShadows )                          ||
         !node.SetAttribute( "collisionProfile", type.collisionProfile )                ||
         !node.SetAttribute( "minimumLayerWeight", type.minimumLayerWeight )            ||
         !node.SetAttribute( "minimumExclusionLayerWeight", type.minimumExclusionLayerWeight ) ||
         !node.SetAttribute( "useGrid", type.useGrid )                                  ||
         !node.SetAttribute( "placementJitter", type.placementJitter )                  )
        return false;
    return SetFloats( node, "scaleMin", type.scaleMin, 3 )                              &&
           SetFloats( node, "scaleMax", type.scaleMax, 3 )                              &&
           SetStrings( node, "includeLayers", type.includeLayers )                      &&
           SetStrings( node, "excludeLayers", type.excludeLayers )                      &&
           SetTree( node, "extras", type.extras );
}

void
DeserializeType( const CORE::CDataNode& node, CFoliageDefinition::SType& type )
{GUCEF_TRACE;

    type = CFoliageDefinition::SType();
    type.name = ReadString( node, "name" );
    type.mesh = ReadString( node, "mesh" );
    type.source = ReadString( node, "source" );
    type.densityPerSquareMetre = node.GetAttributeValueOrChildValueByName( "densityPerSquareMetre" ).AsFloat32( type.densityPerSquareMetre );
    type.radius = node.GetAttributeValueOrChildValueByName( "radius" ).AsFloat32( type.radius );
    if ( !CFoliageDefinition::StringToScaling( ReadString( node, "scaling" ), type.scaling ) )
        type.scaling = FOLIAGESCALING_UNIFORM;
    GetFloats( node, "scaleMin", type.scaleMin, 3 );
    GetFloats( node, "scaleMax", type.scaleMax, 3 );
    type.alignToNormal = node.GetAttributeValueOrChildValueByName( "alignToNormal" ).AsBool( type.alignToNormal );
    type.alignMaxAngle = node.GetAttributeValueOrChildValueByName( "alignMaxAngle" ).AsFloat32( type.alignMaxAngle );
    type.randomYaw = node.GetAttributeValueOrChildValueByName( "randomYaw" ).AsBool( type.randomYaw );
    type.randomPitchAngle = node.GetAttributeValueOrChildValueByName( "randomPitchAngle" ).AsFloat32( type.randomPitchAngle );
    type.groundSlopeMin = node.GetAttributeValueOrChildValueByName( "groundSlopeMin" ).AsFloat32( type.groundSlopeMin );
    type.groundSlopeMax = node.GetAttributeValueOrChildValueByName( "groundSlopeMax" ).AsFloat32( type.groundSlopeMax );
    type.heightMin = node.GetAttributeValueOrChildValueByName( "heightMin" ).AsFloat32( type.heightMin );
    type.heightMax = node.GetAttributeValueOrChildValueByName( "heightMax" ).AsFloat32( type.heightMax );
    type.zOffsetMin = node.GetAttributeValueOrChildValueByName( "zOffsetMin" ).AsFloat32( type.zOffsetMin );
    type.zOffsetMax = node.GetAttributeValueOrChildValueByName( "zOffsetMax" ).AsFloat32( type.zOffsetMax );
    type.visibleFrom = node.GetAttributeValueOrChildValueByName( "visibleFrom" ).AsFloat32( type.visibleFrom );
    type.visibleTo = node.GetAttributeValueOrChildValueByName( "visibleTo" ).AsFloat32( type.visibleTo );
    type.windDisableDistance = node.GetAttributeValueOrChildValueByName( "windDisableDistance" ).AsFloat32( type.windDisableDistance );
    type.castShadows = node.GetAttributeValueOrChildValueByName( "castShadows" ).AsBool( type.castShadows );
    type.collisionProfile = ReadString( node, "collisionProfile" );
    GetStrings( node, "includeLayers", type.includeLayers );
    GetStrings( node, "excludeLayers", type.excludeLayers );
    type.minimumLayerWeight = node.GetAttributeValueOrChildValueByName( "minimumLayerWeight" ).AsFloat32( type.minimumLayerWeight );
    type.minimumExclusionLayerWeight = node.GetAttributeValueOrChildValueByName( "minimumExclusionLayerWeight" ).AsFloat32( type.minimumExclusionLayerWeight );
    type.useGrid = node.GetAttributeValueOrChildValueByName( "useGrid" ).AsBool( type.useGrid );
    type.placementJitter = node.GetAttributeValueOrChildValueByName( "placementJitter" ).AsFloat32( type.placementJitter );
    const CORE::CDataNode* extras = node.FindChild( "extras" );
    if ( GUCEF_NULL != extras )
    {
        type.extras = *extras;
        type.extras.SetName( "extras" );
    }
}

bool
ValidateType( const CFoliageDefinition::SType& type, const CORE::CString& owner, CORE::CString& problem )
{GUCEF_TRACE;

    const CORE::CString subject = owner + "type \"" + type.name + "\"";
    if ( type.name.IsNULLOrEmpty() )
    {
        problem = owner + "a type has no name";
        return false;
    }
    const Float32 numbers[] = { type.densityPerSquareMetre, type.radius, type.alignMaxAngle, type.randomPitchAngle, type.groundSlopeMin, type.groundSlopeMax,
                                type.heightMin, type.heightMax, type.zOffsetMin, type.zOffsetMax, type.visibleFrom, type.visibleTo, type.windDisableDistance,
                                type.minimumLayerWeight, type.minimumExclusionLayerWeight, type.placementJitter,
                                type.scaleMin[ 0 ], type.scaleMin[ 1 ], type.scaleMin[ 2 ], type.scaleMax[ 0 ], type.scaleMax[ 1 ], type.scaleMax[ 2 ] };
    for ( size_t n=0; n<sizeof( numbers ) / sizeof( numbers[ 0 ] ); ++n )
        if ( !IsFiniteNumber( numbers[ n ] ) )
        {
            problem = subject + " has a number that is not finite";
            return false;
        }
    if ( type.densityPerSquareMetre < 0.0f || type.radius < 0.0f || type.visibleFrom < 0.0f || type.visibleTo < 0.0f || type.windDisableDistance < 0.0f )
    {
        problem = subject + " has a negative density or length";
        return false;
    }
    for ( UInt32 a=0; a<3; ++a )
        if ( type.scaleMin[ a ] > type.scaleMax[ a ] )
        {
            problem = subject + " has a scale minimum above its maximum";
            return false;
        }
    if ( type.groundSlopeMin > type.groundSlopeMax || type.heightMin > type.heightMax || type.zOffsetMin > type.zOffsetMax )
    {
        problem = subject + " has an interval with its minimum above its maximum";
        return false;
    }
    if ( type.placementJitter < 0.0f || type.placementJitter > 1.0f )
    {
        problem = subject + " has a placement jitter outside 0..1";
        return false;
    }
    if ( type.visibleTo > 0.0f && type.visibleTo < type.visibleFrom )
    {
        problem = subject + " ends its visibility before it starts";
        return false;
    }
    return true;
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CFoliageDefinition::SType::SType( void )
    : name()
    , mesh()
    , source()
    , densityPerSquareMetre( 0.0f )
    , radius( 0.0f )
    , scaling( FOLIAGESCALING_UNIFORM )
    , alignToNormal( false )
    , alignMaxAngle( 0.0f )
    , randomYaw( false )
    , randomPitchAngle( 0.0f )
    , groundSlopeMin( 0.0f )
    , groundSlopeMax( 90.0f )
    , heightMin( 0.0f )
    , heightMax( 0.0f )
    , zOffsetMin( 0.0f )
    , zOffsetMax( 0.0f )
    , visibleFrom( 0.0f )
    , visibleTo( 0.0f )
    , windDisableDistance( 0.0f )
    , castShadows( true )
    , collisionProfile()
    , includeLayers()
    , excludeLayers()
    , minimumLayerWeight( 0.0f )
    , minimumExclusionLayerWeight( 0.0f )
    , useGrid( false )
    , placementJitter( 0.0f )
    , extras( "extras", GUCEF_DATATYPE_OBJECT )
{GUCEF_TRACE;

    for ( UInt32 a=0; a<3; ++a )
        scaleMin[ a ] = scaleMax[ a ] = 1.0f;
}

/*-------------------------------------------------------------------------*/

CFoliageDefinition::SGrassType::SGrassType( void )
    : name()
    , varieties()
    , extras( "extras", GUCEF_DATATYPE_OBJECT )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CFoliageDefinition::CFoliageDefinition( void )
    : CORE::CIDataNodeSerializable()
    , types()
    , grassTypes()
    , spawners( "spawners", GUCEF_DATATYPE_OBJECT )
    , wind( "wind", GUCEF_DATATYPE_OBJECT )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CFoliageDefinition::CFoliageDefinition( const CFoliageDefinition& src )
    : CORE::CIDataNodeSerializable( src )
    , types( src.types )
    , grassTypes( src.grassTypes )
    , spawners( src.spawners )
    , wind( src.wind )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CFoliageDefinition::~CFoliageDefinition()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CFoliageDefinition&
CFoliageDefinition::operator=( const CFoliageDefinition& src )
{GUCEF_TRACE;

    if ( this != &src )
    {
        CORE::CIDataNodeSerializable::operator=( src );
        types = src.types;
        grassTypes = src.grassTypes;
        spawners = src.spawners;
        wind = src.wind;
    }
    return *this;
}

/*-------------------------------------------------------------------------*/

const CFoliageDefinition::SType*
CFoliageDefinition::FindType( const CORE::CString& name ) const
{GUCEF_TRACE;

    for ( size_t t=0; t<types.size(); ++t )
        if ( types[ t ].name == name )
            return &types[ t ];
    return GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

bool
CFoliageDefinition::IsEmpty( void ) const
{GUCEF_TRACE;

    return types.empty() && grassTypes.empty() && 0 == spawners.GetNrOfDirectChildNodes() && 0 == wind.GetNrOfDirectChildNodes();
}

/*-------------------------------------------------------------------------*/

const char*
CFoliageDefinition::ScalingToString( TFoliageScaling scaling )
{GUCEF_TRACE;

    return scaling >= 0 && scaling < FOLIAGESCALING_COUNT ? g_scalingNames[ scaling ] : g_scalingNames[ FOLIAGESCALING_UNIFORM ];
}

/*-------------------------------------------------------------------------*/

bool
CFoliageDefinition::StringToScaling( const CORE::CString& text, TFoliageScaling& scaling )
{GUCEF_TRACE;

    for ( UInt32 s=0; s<FOLIAGESCALING_COUNT; ++s )
        if ( text == g_scalingNames[ s ] )
        {
            scaling = (TFoliageScaling) s;
            return true;
        }
    return false;
}

/*-------------------------------------------------------------------------*/

bool
CFoliageDefinition::Validate( CORE::CString& problem ) const
{GUCEF_TRACE;

    for ( size_t t=0; t<types.size(); ++t )
    {
        if ( !ValidateType( types[ t ], CORE::CString::Empty, problem ) )
            return false;
        for ( size_t o=0; o<t; ++o )
            if ( types[ o ].name == types[ t ].name )
            {
                problem = "the type name \"" + types[ t ].name + "\" is used twice";
                return false;
            }
    }
    for ( size_t g=0; g<grassTypes.size(); ++g )
    {
        if ( grassTypes[ g ].name.IsNULLOrEmpty() )
        {
            problem = "a grass type has no name";
            return false;
        }
        for ( size_t o=0; o<g; ++o )
            if ( grassTypes[ o ].name == grassTypes[ g ].name )
            {
                problem = "the grass type name \"" + grassTypes[ g ].name + "\" is used twice";
                return false;
            }
        for ( size_t v=0; v<grassTypes[ g ].varieties.size(); ++v )
            if ( !ValidateType( grassTypes[ g ].varieties[ v ], "grass type \"" + grassTypes[ g ].name + "\": ", problem ) )
                return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CFoliageDefinition::Serialize( CORE::CDataNode& domRootNode                          ,
                               const CORE::CDataNodeSerializableSettings& /*settings*/ ) const
{GUCEF_TRACE;

    CORE::CString problem;
    if ( !Validate( problem ) )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "FoliageDefinition: Cannot write an invalid definition: " << problem );
        return false;
    }
    if ( !domRootNode.SetAttribute( "format", CORE::CString( FormatName ) ) ||
         !domRootNode.SetAttribute( "version", FormatVersion )              )
        return false;

    CORE::CDataNode* typeList = domRootNode.AddChild( "types", GUCEF_DATATYPE_ARRAY );
    if ( GUCEF_NULL == typeList )
        return false;
    for ( size_t t=0; t<types.size(); ++t )
    {
        CORE::CDataNode* node = typeList->AddChild( "type", GUCEF_DATATYPE_OBJECT );
        if ( GUCEF_NULL == node || !SerializeType( *node, types[ t ] ) )
            return false;
    }

    CORE::CDataNode* grassList = domRootNode.AddChild( "grassTypes", GUCEF_DATATYPE_ARRAY );
    if ( GUCEF_NULL == grassList )
        return false;
    for ( size_t g=0; g<grassTypes.size(); ++g )
    {
        CORE::CDataNode* node = grassList->AddChild( "grassType", GUCEF_DATATYPE_OBJECT );
        if ( GUCEF_NULL == node || !node->SetAttribute( "name", grassTypes[ g ].name ) )
            return false;
        CORE::CDataNode* varieties = node->AddChild( "varieties", GUCEF_DATATYPE_ARRAY );
        if ( GUCEF_NULL == varieties )
            return false;
        for ( size_t v=0; v<grassTypes[ g ].varieties.size(); ++v )
        {
            CORE::CDataNode* variety = varieties->AddChild( "variety", GUCEF_DATATYPE_OBJECT );
            if ( GUCEF_NULL == variety || !SerializeType( *variety, grassTypes[ g ].varieties[ v ] ) )
                return false;
        }
        if ( !SetTree( *node, "extras", grassTypes[ g ].extras ) )
            return false;
    }

    return SetTree( domRootNode, "spawners", spawners ) && SetTree( domRootNode, "wind", wind );
}

/*-------------------------------------------------------------------------*/

bool
CFoliageDefinition::Deserialize( const CORE::CDataNode& domRootNode                    ,
                                 const CORE::CDataNodeSerializableSettings& /*settings*/ )
{GUCEF_TRACE;

    const CORE::CString format = ReadString( domRootNode, "format" );
    const UInt32 version = domRootNode.GetAttributeValueOrChildValueByName( "version" ).AsUInt32( 0 );
    if ( format != CORE::CString( FormatName ) || version < 1 || version > FormatVersion )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "FoliageDefinition: Not a document of format \"" << FormatName << "\" up to version "
                                                << FormatVersion << ": format \"" << format << "\" version " << version );
        return false;
    }

    CFoliageDefinition parsed;
    const CORE::CDataNode* typeList = domRootNode.FindChild( "types" );
    if ( GUCEF_NULL != typeList )
        for ( const CORE::CDataNode* node = typeList->GetFirstChild(); GUCEF_NULL != node; node = node->GetNext() )
        {
            SType type;
            DeserializeType( *node, type );
            parsed.types.push_back( type );
        }

    const CORE::CDataNode* grassList = domRootNode.FindChild( "grassTypes" );
    if ( GUCEF_NULL != grassList )
        for ( const CORE::CDataNode* node = grassList->GetFirstChild(); GUCEF_NULL != node; node = node->GetNext() )
        {
            SGrassType grass;
            grass.name = ReadString( *node, "name" );
            const CORE::CDataNode* varieties = node->FindChild( "varieties" );
            if ( GUCEF_NULL != varieties )
                for ( const CORE::CDataNode* item = varieties->GetFirstChild(); GUCEF_NULL != item; item = item->GetNext() )
                {
                    SType variety;
                    DeserializeType( *item, variety );
                    grass.varieties.push_back( variety );
                }
            const CORE::CDataNode* extras = node->FindChild( "extras" );
            if ( GUCEF_NULL != extras )
            {
                grass.extras = *extras;
                grass.extras.SetName( "extras" );
            }
            parsed.grassTypes.push_back( grass );
        }

    const CORE::CDataNode* spawnerNode = domRootNode.FindChild( "spawners" );
    if ( GUCEF_NULL != spawnerNode )
    {
        parsed.spawners = *spawnerNode;
        parsed.spawners.SetName( "spawners" );
    }
    const CORE::CDataNode* windNode = domRootNode.FindChild( "wind" );
    if ( GUCEF_NULL != windNode )
    {
        parsed.wind = *windNode;
        parsed.wind.SetName( "wind" );
    }

    CORE::CString problem;
    if ( !parsed.Validate( problem ) )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "FoliageDefinition: The document is no valid foliage definition: " << problem );
        return false;
    }
    *this = parsed;
    return true;
}

/*-------------------------------------------------------------------------*/

CORE::CICloneable*
CFoliageDefinition::Clone( void ) const
{GUCEF_TRACE;

    return GUCEF_NEW CFoliageDefinition( *this );
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CFoliageDefinition::GetClassTypeName( void ) const
{GUCEF_TRACE;

    static const CORE::CString classTypeName = "GUCEF::PLUGINGLUE::OGRE::CFoliageDefinition";
    return classTypeName;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CFoliageDefinition::GetCodecOfFileName( const CORE::CString& fileName )
{GUCEF_TRACE;

    const CORE::CString extension = CORE::ExtractFileExtention( fileName );
    if ( extension.IsNULLOrEmpty() || extension.Equals( FileExtension, false ) )
        return DefaultCodec;
    return extension;
}

/*-------------------------------------------------------------------------*/

bool
CFoliageDefinition::Load( const CORE::CString& vfsPath, CFoliageDefinition& out, CORE::CString& problem )
{GUCEF_TRACE;

    const CORE::CString codec = GetCodecOfFileName( vfsPath );
    CORE::CDataNode tree;
    if ( !VFS::CVfsGlobal::Instance()->GetVfs().LoadFile( tree, vfsPath, codec ) )
    {
        problem = "the file " + vfsPath + " cannot be read as " + codec;
        return false;
    }
    CFoliageDefinition parsed;
    const CORE::CDataNodeSerializableSettings settings;
    if ( !parsed.Deserialize( tree, settings ) )
    {
        problem = "the file " + vfsPath + " is no valid foliage definition";
        return false;
    }
    out = parsed;
    return true;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace OGRE */
}; /* namespace PLUGINGLUE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
