/*
 *  assetcookerOGRECOMMON: Makes the cube texture of a baked reflection probe: the faces of a picture with floating point channels,
 *  in the frame of the scene, prefiltered for specular image based lighting, as a DDS cube of half floats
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

#ifndef GUCEF_IMAGE_CDDSFILE_H
#include "gucefIMAGE_CDdsFile.h"
#define GUCEF_IMAGE_CDDSFILE_H
#endif /* GUCEF_IMAGE_CDDSFILE_H ? */

#ifndef GUCEF_CORE_CDYNAMICBUFFERACCESS_H
#include "CDynamicBufferAccess.h"
#define GUCEF_CORE_CDYNAMICBUFFERACCESS_H
#endif /* GUCEF_CORE_CDYNAMICBUFFERACCESS_H ? */

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#ifndef ASSETCONVERTERLIB_CTEXTURECOOKER_H
#include "AssetConverterLib_CTextureCooker.h"
#define ASSETCONVERTERLIB_CTEXTURECOOKER_H
#endif /* ASSETCONVERTERLIB_CTEXTURECOOKER_H ? */

#ifndef GUCEF_ASSETCOOKER_OGRECOMMON_CREFLECTIONCUBECOOK_H
#include "assetcookerOGRECOMMON_CReflectionCubeCook.h"
#define GUCEF_ASSETCOOKER_OGRECOMMON_CREFLECTIONCUBECOOK_H
#endif /* GUCEF_ASSETCOOKER_OGRECOMMON_CREFLECTIONCUBECOOK_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETCOOKER {
namespace OGRECOMMON {

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  The face of a cube that a direction points at and the texel it hits: the inverse of IMAGE::CCubemapPrefilter::GetTexelDirection(),
 *  +X ( 1, -v, -u ), -X ( -1, -v, u ), +Y ( u, 1, v ), -Y ( u, -1, -v ), +Z ( u, -v, 1 ), -Z ( -u, -v, -1 ) for u and v in -1 ... 1
 */
static void
GetFaceTexel( const Float64 d[ 3 ], UInt32 size, UInt32& face, UInt32& x, UInt32& y )
{
    const Float64 ax = fabs( d[ 0 ] ), ay = fabs( d[ 1 ] ), az = fabs( d[ 2 ] );
    Float64 u, v;
    if ( ax >= ay && ax >= az )
    {
        if ( d[ 0 ] > 0.0 ) { face = 0; u = -d[ 2 ] / ax; v = -d[ 1 ] / ax; }
        else                { face = 1; u = d[ 2 ] / ax;  v = -d[ 1 ] / ax; }
    }
    else
    if ( ay >= az )
    {
        if ( d[ 1 ] > 0.0 ) { face = 2; u = d[ 0 ] / ay;  v = d[ 2 ] / ay; }
        else                { face = 3; u = d[ 0 ] / ay;  v = -d[ 2 ] / ay; }
    }
    else
    {
        if ( d[ 2 ] > 0.0 ) { face = 4; u = d[ 0 ] / az;  v = -d[ 1 ] / az; }
        else                { face = 5; u = -d[ 0 ] / az; v = -d[ 1 ] / az; }
    }
    Float64 fx = floor( ( u + 1.0 ) * 0.5 * (Float64) size );
    Float64 fy = floor( ( v + 1.0 ) * 0.5 * (Float64) size );
    if ( fx < 0.0 ) fx = 0.0;
    if ( fy < 0.0 ) fy = 0.0;
    if ( fx > (Float64) size - 1.0 ) fx = (Float64) size - 1.0;
    if ( fy > (Float64) size - 1.0 ) fy = (Float64) size - 1.0;
    x = (UInt32) fx;
    y = (UInt32) fy;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CReflectionCubeCook::ELayout
CReflectionCubeCook::GetLayout( UInt32 width, UInt32 height, UInt32& faceSize )
{GUCEF_TRACE;

    faceSize = 0;
    if ( 0 == width || 0 == height )
        return LAYOUT_UNKNOWN;
    if ( width == 6 * height )
    {
        faceSize = height;
        return LAYOUT_STRIP_HORIZONTAL;
    }
    if ( height == 6 * width )
    {
        faceSize = width;
        return LAYOUT_STRIP_VERTICAL;
    }
    return LAYOUT_UNKNOWN;
}

/*-------------------------------------------------------------------------*/

bool
CReflectionCubeCook::ExtractFaces( const TFloatVector& rgba, UInt32 width, UInt32 height, ELayout layout, TFloatVector faces[ 6 ] )
{GUCEF_TRACE;

    UInt32 size = 0;
    if ( LAYOUT_UNKNOWN == layout || layout != GetLayout( width, height, size ) || rgba.size() != (size_t) width * height * 4 )
        return false;
    for ( UInt32 f=0; f<6; ++f )
    {
        faces[ f ].resize( (size_t) size * size * 4 );
        for ( UInt32 y=0; y<size; ++y )
        {
            const UInt32 sourceX = LAYOUT_STRIP_HORIZONTAL == layout ? f * size : 0;
            const UInt32 sourceY = LAYOUT_STRIP_HORIZONTAL == layout ? y : f * size + y;
            const Float32* in = &rgba[ ( (size_t) sourceY * width + sourceX ) * 4 ];
            Float32* out = &faces[ f ][ (size_t) y * size * 4 ];
            for ( size_t i=0; i<(size_t) size * 4; ++i )
                out[ i ] = in[ i ];
        }
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CReflectionCubeCook::IsSignedPermutation( const Float32 basis[ 9 ] )
{GUCEF_TRACE;

    for ( UInt32 r=0; r<3; ++r )
    {
        UInt32 inRow = 0, inColumn = 0;
        for ( UInt32 c=0; c<3; ++c )
        {
            const Float32 a = basis[ r * 3 + c ];
            const Float32 b = basis[ c * 3 + r ];
            if ( a != 0.0f && 1.0f != fabsf( a ) )
                return false;
            if ( a != a )
                return false;
            if ( 0.0f != a ) ++inRow;
            if ( 0.0f != b ) ++inColumn;
        }
        if ( 1 != inRow || 1 != inColumn )
            return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CReflectionCubeCook::Reorient( const TFloatVector sourceFaces[ 6 ], UInt32 size, const Float32 basis[ 9 ], TFloatVector sceneFaces[ 6 ] )
{GUCEF_TRACE;

    if ( 0 == size || !IsSignedPermutation( basis ) )
        return false;
    for ( UInt32 f=0; f<6; ++f )
        if ( sourceFaces[ f ].size() != (size_t) size * size * 4 )
            return false;

    for ( UInt32 f=0; f<6; ++f )
    {
        sceneFaces[ f ].resize( (size_t) size * size * 4 );
        for ( UInt32 y=0; y<size; ++y )
        {
            for ( UInt32 x=0; x<size; ++x )
            {
                Float32 scene[ 3 ];
                IMAGE::CCubemapPrefilter::GetTexelDirection( f, x, y, size, scene );

                // d_source = transpose( basis ) d_scene
                Float64 source[ 3 ];
                for ( UInt32 c=0; c<3; ++c )
                    source[ c ] = (Float64) basis[ c ] * scene[ 0 ] + (Float64) basis[ 3 + c ] * scene[ 1 ] + (Float64) basis[ 6 + c ] * scene[ 2 ];

                UInt32 sourceFace, sourceX, sourceY;
                GetFaceTexel( source, size, sourceFace, sourceX, sourceY );
                const Float32* in = &sourceFaces[ sourceFace ][ ( (size_t) sourceY * size + sourceX ) * 4 ];
                Float32* out = &sceneFaces[ f ][ ( (size_t) y * size + x ) * 4 ];
                for ( UInt32 c=0; c<4; ++c )
                    out[ c ] = in[ c ];
            }
        }
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CReflectionCubeCook::GetConvention( const CORE::CString& name, IMAGE::CCubemapPrefilter::TConvention& convention )
{GUCEF_TRACE;

    if ( name.Equals( "unreal", false ) )
        convention = IMAGE::CCubemapPrefilter::CONVENTION_UNREAL;
    else
    if ( name.Equals( "unity", false ) )
        convention = IMAGE::CCubemapPrefilter::CONVENTION_UNITY;
    else
    if ( name.Equals( "filament", false ) )
        convention = IMAGE::CCubemapPrefilter::CONVENTION_FILAMENT;
    else
        return false;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CReflectionCubeCook::WriteDds( const IMAGE::CCubemapPrefilter::TLevelVector& levels, const ASSETCONVERTER::CCookProfile& profile, CORE::CDynamicBuffer& bytes, UInt32& limited, CORE::CString& problem )
{GUCEF_TRACE;

    limited = 0;
    if ( levels.empty() || 0 == levels[ 0 ].size )
    {
        problem = "the cube has no levels";
        return false;
    }
    CORE::CString format;
    for ( size_t level=0; level<levels.size(); ++level )
        for ( UInt32 face=0; face<6 && "RGBA16F" != format; ++face )
            format = ASSETCONVERTER::CTextureCooker::CombineLightFormats( format, ASSETCONVERTER::CTextureCooker::GetLightFormat( profile, levels[ level ].faces[ face ], levels[ 0 ].size, levels[ 0 ].size ) );
    IMAGE::CDdsFile dds;
    if ( !dds.Create( ASSETCONVERTER::CTextureCooker::GetLightDdsFormat( format ), levels[ 0 ].size, levels[ 0 ].size, 1, (UInt32) levels.size(), 1, true ) )
    {
        problem = "a cube of " + CORE::UInt32ToString( levels[ 0 ].size ) + " texels with " + CORE::UInt32ToString( (UInt32) levels.size() ) + " levels cannot be made";
        return false;
    }
    for ( UInt32 level=0; level<(UInt32) levels.size(); ++level )
    {
        for ( UInt32 face=0; face<6; ++face )
        {
            const IMAGE::CCubemapPrefilter::TFloatVector& source = levels[ level ].faces[ face ];
            const UInt32 size = levels[ level ].size;
            if ( !ASSETCONVERTER::CTextureCooker::StoreLight( source, size, size, format, profile.m_textureQuality, dds.GetLevelData( face, level ), dds.GetLevelSize( level ), limited ) )
            {
                problem = "the level " + CORE::UInt32ToString( level ) + " of the cube cannot be written as " + format;
                return false;
            }
        }
    }
    dds.SetAlphaMode( "RGBA16F" != format ? IMAGE::CDdsFile::ALPHAMODE_OPAQUE : IMAGE::CDdsFile::ALPHAMODE_STRAIGHT );
    CORE::CDynamicBufferAccess access( &bytes, false );
    if ( !dds.Save( access ) )
    {
        problem = "the cube cannot be written as DDS";
        return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CReflectionCubeCook::Cook( const CORE::CString& vfsPath, const Float32 basis[ 9 ], IMAGE::CCubemapPrefilter::TConvention convention,
                           const ASSETCONVERTER::CCookProfile& profile, CORE::CDynamicBuffer& bytes, UInt32& size, UInt32& mipCount, UInt32& limited, CORE::CString& problem )
{GUCEF_TRACE;

    size = 0;
    mipCount = 0;
    limited = 0;
    if ( !IsSignedPermutation( basis ) )
    {
        problem = "the axes of the source are no signed permutation of the axes of the scene: resampling the cube would not be exact";
        return false;
    }

    UInt32 width = 0, height = 0;
    TFloatVector rgba;
    if ( !ASSETCONVERTER::CTextureCooker::LoadFloatPicture( vfsPath, width, height, rgba, problem ) )
        return false;
    const ELayout layout = GetLayout( width, height, size );
    if ( LAYOUT_UNKNOWN == layout )
    {
        problem = "the picture of " + CORE::UInt32ToString( width ) + "x" + CORE::UInt32ToString( height ) + " texels is no strip of six faces (width or height six times the other): "
                  "only that layout is verified against real files, a lat-long or cross layout would be resampled";
        size = 0;
        return false;
    }

    TFloatVector sourceFaces[ 6 ];
    TFloatVector sceneFaces[ 6 ];
    if ( !ExtractFaces( rgba, width, height, layout, sourceFaces ) || !Reorient( sourceFaces, size, basis, sceneFaces ) )
    {
        problem = "the faces of the picture cannot be brought to the frame of the scene";
        return false;
    }
    rgba.clear();

    const Float32* const faces[ 6 ] = { &sceneFaces[ 0 ][ 0 ], &sceneFaces[ 1 ][ 0 ], &sceneFaces[ 2 ][ 0 ], &sceneFaces[ 3 ][ 0 ], &sceneFaces[ 4 ][ 0 ], &sceneFaces[ 5 ][ 0 ] };
    IMAGE::CCubemapPrefilter prefilter( convention );
    IMAGE::CCubemapPrefilter::TLevelVector levels;
    if ( !prefilter.Prefilter( faces, size, levels ) )
    {
        problem = "the cube cannot be prefiltered";
        return false;
    }
    mipCount = (UInt32) levels.size();
    return WriteDds( levels, profile, bytes, limited, problem );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace OGRECOMMON */
}; /* namespace ASSETCOOKER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
