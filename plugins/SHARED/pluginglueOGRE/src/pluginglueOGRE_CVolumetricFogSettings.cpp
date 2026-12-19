/*
 *  pluginglueOGRE: the parameters of the froxel volumetric fog of a scene look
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

#ifndef GUCEF_PLUGINGLUE_OGRE_CVOLUMETRICFOGSETTINGS_H
#include "pluginglueOGRE_CVolumetricFogSettings.h"
#define GUCEF_PLUGINGLUE_OGRE_CVOLUMETRICFOGSETTINGS_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CVOLUMETRICFOGSETTINGS_H ? */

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
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

bool
IsFinite( Float32 value )
{
    return value == value && value - value == 0.0f;
}

bool
WriteFloats( CORE::CDataNode& node, const char* name, const Float32* values, UInt32 count )
{GUCEF_TRACE;

    CORE::CDataNode* array = node.AddChild( name, GUCEF_DATATYPE_ARRAY );
    if ( GUCEF_NULL == array )
        return false;
    for ( UInt32 i=0; i<count; ++i )
        if ( GUCEF_NULL == array->AddValueAsChild( CORE::CVariant( values[ i ] ) ) )
            return false;
    return true;
}

void
ReadFloats( const CORE::CDataNode& node, const char* name, Float32* values, UInt32 count )
{GUCEF_TRACE;

    const CORE::CDataNode* array = node.FindChild( name );
    if ( GUCEF_NULL == array )
        return;
    UInt32 index = 0;
    for ( const CORE::CDataNode* child = array->GetFirstChild(); GUCEF_NULL != child && index < count; child = child->GetNext(), ++index )
        values[ index ] = child->GetValue().AsFloat32( values[ index ] );
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CVolumetricFogSettings::CVolumetricFogSettings( void )
    : anisotropy( 0.0f )
    , height( 0.0f )
    , heightFalloff( 0.0f )
    , start( 0.0f )
    , range( 0.0f )
    , gridWidth( 160 )
    , gridHeight( 90 )
    , gridDepth( 64 )
    , maxLights( 8 )
{GUCEF_TRACE;

    for ( UInt32 c=0; c<3; ++c )
        scattering[ c ] = absorption[ c ] = ambient[ c ] = 0.0f;
}

/*-------------------------------------------------------------------------*/

bool
CVolumetricFogSettings::IsOn( void ) const
{GUCEF_TRACE;

    for ( UInt32 c=0; c<3; ++c )
        if ( scattering[ c ] > 0.0f || absorption[ c ] > 0.0f )
            return true;
    return false;
}

/*-------------------------------------------------------------------------*/

bool
CVolumetricFogSettings::HasSameValues( const CVolumetricFogSettings& other ) const
{GUCEF_TRACE;

    for ( UInt32 c=0; c<3; ++c )
        if ( scattering[ c ] != other.scattering[ c ] || absorption[ c ] != other.absorption[ c ] || ambient[ c ] != other.ambient[ c ] )
            return false;
    return anisotropy == other.anisotropy && height == other.height && heightFalloff == other.heightFalloff && start == other.start &&
           range == other.range && gridWidth == other.gridWidth && gridHeight == other.gridHeight && gridDepth == other.gridDepth && maxLights == other.maxLights;
}

/*-------------------------------------------------------------------------*/

bool
CVolumetricFogSettings::IsEmpty( void ) const
{GUCEF_TRACE;

    return HasSameValues( CVolumetricFogSettings() );
}

/*-------------------------------------------------------------------------*/

bool
CVolumetricFogSettings::Validate( CORE::CString& problem ) const
{GUCEF_TRACE;

    const Float32 scalars[] = { anisotropy, height, heightFalloff, start, range };
    for ( UInt32 i=0; i<(UInt32) ( sizeof( scalars ) / sizeof( scalars[ 0 ] ) ); ++i )
    {
        if ( !IsFinite( scalars[ i ] ) )
        {
            problem = "a volumetric fog value is not a finite number";
            return false;
        }
    }
    for ( UInt32 c=0; c<3; ++c )
    {
        if ( !IsFinite( scattering[ c ] ) || !IsFinite( absorption[ c ] ) || !IsFinite( ambient[ c ] ) ||
             scattering[ c ] < 0.0f || absorption[ c ] < 0.0f || ambient[ c ] < 0.0f )
        {
            problem = "a volumetric fog coefficient or the ambient radiance is negative or not a finite number";
            return false;
        }
    }
    if ( heightFalloff < 0.0f || start < 0.0f || range < 0.0f )
    {
        problem = "the volumetric fog height falloff, start or range is negative";
        return false;
    }
    if ( !IsOn() )
        return true;
    if ( !( anisotropy > -1.0f && anisotropy < 1.0f ) )
    {
        problem = "the anisotropy of the volumetric fog is not between -1 and 1";
        return false;
    }
    if ( !( start > 0.0f ) || !( range > start ) )
    {
        problem = "the volumetric fog needs a start above 0 and a range beyond it";
        return false;
    }
    if ( 0 == gridWidth || 0 == gridHeight || 0 == gridDepth || gridWidth > 512 || gridHeight > 512 || gridDepth > 256 || 0 == maxLights || maxLights > 32 )
    {
        problem = "the volumetric fog grid is 1 to 512 by 1 to 512 by 1 to 256 froxels with 1 to 32 lights";
        return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CVolumetricFogSettings::Serialize( CORE::CDataNode& node ) const
{GUCEF_TRACE;

    CORE::CString problem;
    if ( !Validate( problem ) )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "CVolumetricFogSettings::Serialize: " << problem );
        return false;
    }
    const CVolumetricFogSettings defaults;
    bool ok = WriteFloats( node, "scattering", scattering, 3 ) && WriteFloats( node, "absorption", absorption, 3 );
    if ( ambient[ 0 ] != 0.0f || ambient[ 1 ] != 0.0f || ambient[ 2 ] != 0.0f )
        ok = ok && WriteFloats( node, "ambient", ambient, 3 );
    #define GUCEF_VFS_WRITE( member ) if ( member != defaults.member ) ok = ok && node.SetAttribute( #member, member );
    GUCEF_VFS_WRITE( anisotropy ) GUCEF_VFS_WRITE( height ) GUCEF_VFS_WRITE( heightFalloff ) GUCEF_VFS_WRITE( start ) GUCEF_VFS_WRITE( range )
    GUCEF_VFS_WRITE( gridWidth ) GUCEF_VFS_WRITE( gridHeight ) GUCEF_VFS_WRITE( gridDepth ) GUCEF_VFS_WRITE( maxLights )
    #undef GUCEF_VFS_WRITE
    return ok;
}

/*-------------------------------------------------------------------------*/

bool
CVolumetricFogSettings::Deserialize( const CORE::CDataNode& node, CORE::CString& problem )
{GUCEF_TRACE;

    CVolumetricFogSettings parsed;
    ReadFloats( node, "scattering", parsed.scattering, 3 );
    ReadFloats( node, "absorption", parsed.absorption, 3 );
    ReadFloats( node, "ambient", parsed.ambient, 3 );
    #define GUCEF_VFS_READ_F( member ) parsed.member = node.GetAttributeValueOrChildValueByName( #member ).AsFloat32( parsed.member );
    #define GUCEF_VFS_READ_U( member ) parsed.member = node.GetAttributeValueOrChildValueByName( #member ).AsUInt32( parsed.member );
    GUCEF_VFS_READ_F( anisotropy ) GUCEF_VFS_READ_F( height ) GUCEF_VFS_READ_F( heightFalloff ) GUCEF_VFS_READ_F( start ) GUCEF_VFS_READ_F( range )
    GUCEF_VFS_READ_U( gridWidth ) GUCEF_VFS_READ_U( gridHeight ) GUCEF_VFS_READ_U( gridDepth ) GUCEF_VFS_READ_U( maxLights )
    #undef GUCEF_VFS_READ_F
    #undef GUCEF_VFS_READ_U
    if ( !parsed.Validate( problem ) )
        return false;
    *this = parsed;
    return true;
}

/*-------------------------------------------------------------------------*/

Float64
CVolumetricFogSettings::SliceStart( UInt32 slice ) const
{GUCEF_TRACE;

    if ( 0 == slice )
        return 0.0;
    if ( slice >= gridDepth )
        return range;
    return (Float64) start * pow( (Float64) range / (Float64) start, (Float64) slice / (Float64) gridDepth );
}

/*-------------------------------------------------------------------------*/

UInt32
CVolumetricFogSettings::SliceOf( Float64 depth ) const
{GUCEF_TRACE;

    if ( !( depth >= (Float64) start ) )
        return 0;
    const Float64 k = floor( (Float64) gridDepth * log( depth / (Float64) start ) / log( (Float64) range / (Float64) start ) );
    if ( !( k >= 1.0 ) )
        return 0;
    return k >= (Float64) ( gridDepth - 1 ) ? gridDepth - 1 : (UInt32) k;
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
