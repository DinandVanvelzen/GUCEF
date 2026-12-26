/*
 *  AssetConverterLib: how much a mesh looks different from the mesh it was made from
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

#include <algorithm>
#include <math.h>
#include <string.h>

#ifndef GUCEF_MATH_CTDEGREE_H
#include "gucefMATH_CTDegree.h"
#define GUCEF_MATH_CTDEGREE_H
#endif /* GUCEF_MATH_CTDEGREE_H ? */

#ifndef GUCEF_IMAGE_CPIXELMAPRESAMPLER_H
#include "gucefIMAGE_CPixelMapResampler.h"
#define GUCEF_IMAGE_CPIXELMAPRESAMPLER_H
#endif /* GUCEF_IMAGE_CPIXELMAPRESAMPLER_H ? */

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#ifndef ASSETCONVERTERLIB_CASSETMESH_H
#include "AssetConverterLib_CAssetMesh.h"
#define ASSETCONVERTERLIB_CASSETMESH_H
#endif /* ASSETCONVERTERLIB_CASSETMESH_H ? */

#ifndef ASSETCONVERTERLIB_CASSETSCENE_H
#include "AssetConverterLib_CAssetScene.h"
#define ASSETCONVERTERLIB_CASSETSCENE_H
#endif /* ASSETCONVERTERLIB_CASSETSCENE_H ? */

#ifndef ASSETCONVERTERLIB_CCONVERSIONREPORT_H
#include "AssetConverterLib_CConversionReport.h"
#define ASSETCONVERTERLIB_CCONVERSIONREPORT_H
#endif /* ASSETCONVERTERLIB_CCONVERSIONREPORT_H ? */

#ifndef ASSETCONVERTERLIB_CIPIECEPROCESSOR_H
#include "AssetConverterLib_CIPieceProcessor.h"
#define ASSETCONVERTERLIB_CIPIECEPROCESSOR_H
#endif /* ASSETCONVERTERLIB_CIPIECEPROCESSOR_H ? */

#ifndef ASSETCONVERTERLIB_CMATERIALSURFACESAMPLER_H
#include "AssetConverterLib_CMaterialSurfaceSampler.h"
#define ASSETCONVERTERLIB_CMATERIALSURFACESAMPLER_H
#endif /* ASSETCONVERTERLIB_CMATERIALSURFACESAMPLER_H ? */

#ifndef ASSETCONVERTERLIB_CPIECEWORK_H
#include "AssetConverterLib_CPieceWork.h"
#define ASSETCONVERTERLIB_CPIECEWORK_H
#endif /* ASSETCONVERTERLIB_CPIECEWORK_H ? */

#ifndef ASSETCONVERTERLIB_CSURFACEPICTUREPAINTER_H
#include "AssetConverterLib_CSurfacePicturePainter.h"
#define ASSETCONVERTERLIB_CSURFACEPICTUREPAINTER_H
#endif /* ASSETCONVERTERLIB_CSURFACEPICTUREPAINTER_H ? */

#include "AssetConverterLib_CSurfaceComparison.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETCONVERTER {

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

typedef CSurfacePicturePainter::TVector3 TVector3;
typedef CSurfacePicturePainter::TTexelVector TTexelVector;

const char* const ReportSource = "SurfaceComparison";

/** The part of the width of a picture that the square of the local difference has, and its least size in pixels */
const UInt32 LocalPart = 8;
const UInt32 MinLocalSide = 4;

/** The averages are over this many covered pixels at least: what covers less of the screen cannot differ as much for the eye */
const UInt32 MinCoveredPixels = MinLocalSide * MinLocalSide;

/** Pixels around the meshes, for the shifted pictures */
const Float32 Margin = 1.0f;

const UInt8 Backdrop = 96;

Float32
Larger( Float32 a, Float32 b )
{GUCEF_TRACE;

    return a > b ? a : b;
}

/** A colour channel multiplied with the opacity, 0 to 255 */
Int32
Weighted( const UInt8* texel, UInt32 channel )
{GUCEF_TRACE;

    return ( (Int32) texel[ channel ] * texel[ 3 ] + 127 ) / 255;
}

Int32
Distance( Int32 a, Int32 b )
{GUCEF_TRACE;

    return a > b ? a - b : b - a;
}

/** The difference of two pixels, 0 to 255 */
Int32
PixelDifference( const UInt8* a, const UInt8* b )
{GUCEF_TRACE;

    Int32 largest = Distance( a[ 3 ], b[ 3 ] );
    for ( UInt32 c=0; c<3; ++c )
    {
        const Int32 distance = Distance( Weighted( a, c ), Weighted( b, c ) );
        if ( distance > largest )
            largest = distance;
    }
    return largest;
}

/** The sums over the pixels of two pictures: of their differences, of the differences of the opacity, and of the larger opacity */
void
SumDifferences( const TTexelVector& a, const TTexelVector& b, UInt64& difference, UInt64& outline, UInt64& covered )
{GUCEF_TRACE;

    difference = outline = covered = 0;
    for ( size_t i=0; i+3<a.size(); i+=4 )
    {
        difference += (UInt64) PixelDifference( &a[ i ], &b[ i ] );
        outline += (UInt64) Distance( a[ i+3 ], b[ i+3 ] );
        covered += a[ i+3 ] > b[ i+3 ] ? a[ i+3 ] : b[ i+3 ];
    }
}

Float32
AverageDifference( const TTexelVector& a, const TTexelVector& b, Float32& outlineDifference )
{GUCEF_TRACE;

    UInt64 difference = 0, outline = 0, covered = 0;
    SumDifferences( a, b, difference, outline, covered );
    covered = std::max( covered, (UInt64) MinCoveredPixels * 255 );
    outlineDifference = (Float32) ( (Float64) outline / (Float64) covered );
    return (Float32) ( (Float64) difference / (Float64) covered );
}

/** The largest average difference of a square; the squares overlap by half */
Float32
LargestLocalDifference( const TTexelVector& a, const TTexelVector& b, UInt32 side )
{GUCEF_TRACE;

    UInt32 width = side / LocalPart > MinLocalSide ? side / LocalPart : MinLocalSide;
    if ( width > side )
        width = side;
    if ( 0 == width )
        return 0.0f;
    const UInt32 step = width > 1 ? width / 2 : 1;
    UInt64 largest = 0;
    for ( UInt32 top=0; top+width<=side; top+=step )
    {
        for ( UInt32 left=0; left+width<=side; left+=step )
        {
            UInt64 sum = 0;
            for ( UInt32 y=top; y<top+width; ++y )
                for ( UInt32 x=left; x<left+width; ++x )
                {
                    const size_t texel = ( (size_t) y * side + x ) * 4;
                    sum += (UInt64) PixelDifference( &a[ texel ], &b[ texel ] );
                }
            if ( sum > largest )
                largest = sum;
        }
    }
    return (Float32) ( (Float64) largest / ( 255.0 * width * width ) );
}

IMAGE::TPixelMapPtr
MakeRgba( const void* texels, UInt32 width, UInt32 height )
{GUCEF_TRACE;

    return IMAGE::TPixelMapPtr( GUCEF_NEW IMAGE::CPixelMap( texels, width, height, IMAGE::PSF_RGBA, GUCEF::DATATYPE_UINT8 ) );
}

bool
IsRgba( const IMAGE::CPixelMap& picture )
{GUCEF_TRACE;

    return IMAGE::PSF_RGBA == picture.GetPixelStorageFormat() && GUCEF::DATATYPE_UINT8 == picture.GetPixelComponentDataType() && GUCEF_NULL != picture.GetDataPtr();
}

/** Draws and measures a view per piece */
class CViewWork : public CIPieceProcessor
{
    public:

    CViewWork( const CSurfacePicturePainter& source, const CSurfacePicturePainter& result, const CSurfaceComparison::CSettings& settings, const TVector3& centre, Float32 reach,
               CSurfaceComparison::TViewVector& views )
        : CIPieceProcessor()
        , m_source( source )
        , m_result( result )
        , m_settings( settings )
        , m_centre( centre )
        , m_reach( reach )
        , m_views( views )
    {GUCEF_TRACE;
    }

    virtual ~CViewWork() GUCEF_VIRTUAL_OVERRIDE
    {GUCEF_TRACE;
    }

    virtual bool ProcessPiece( UInt32 index ) GUCEF_VIRTUAL_OVERRIDE
    {GUCEF_TRACE;

        CSurfaceComparison::CView& view = m_views[ index ];
        const Float32 elevation = MATH::CTDegree< Float32 >( view.elevation ).GetRadians();
        const Float32 turn = MATH::CTDegree< Float32 >( 360.0f * (Float32) view.direction / (Float32) m_settings.directions ).GetRadians();
        CSurfacePicturePainter::CCamera camera;
        camera.centre = m_centre;
        camera.right = TVector3( cosf( turn ), 0.0f, -sinf( turn ) );
        camera.towards = TVector3( cosf( elevation ) * sinf( turn ), sinf( elevation ), cosf( elevation ) * cosf( turn ) );
        camera.up = camera.towards.Cross( camera.right );
        camera.reach = m_reach;
        camera.pixelSize = view.pixelSize;
        camera.side = view.side;

        TTexelVector source, result;
        const UInt32 samplesPerSide = m_settings.GetSamplesPerSide( view.side );
        m_source.Draw( camera, samplesPerSide, 0.0f, source );
        m_result.Draw( camera, samplesPerSide, 0.0f, result );
        view.difference = AverageDifference( source, result, view.outlineDifference );
        view.localDifference = LargestLocalDifference( source, result, view.side );
        if ( m_settings.keepsPictures )
        {
            view.source = MakeRgba( &source[ 0 ], view.side, view.side );
            view.result = MakeRgba( &result[ 0 ], view.side, view.side );
        }
        view.sourceFlicker = MeasureFlicker( m_source, camera, samplesPerSide, source, result );
        view.resultFlicker = MeasureFlicker( m_result, camera, samplesPerSide, source, result );
        view.isAboveLimit = view.difference > m_settings.maxDifference || view.localDifference > m_settings.maxLocalDifference || view.GetAddedFlicker() > m_settings.maxAddedFlicker;
        return true;
    }

    private:

    /** The mean over 'placeCount' places of the picture within half a pixel: one place is chance when few pixels show the mesh. The two vectors are the memory for the pictures */
    static Float32 MeasureFlicker( const CSurfacePicturePainter& painter, const CSurfacePicturePainter::CCamera& camera, UInt32 placeCount, TTexelVector& still, TTexelVector& moved )
    {GUCEF_TRACE;

        Float32 sum = 0.0f;
        for ( UInt32 p=0; p<placeCount; ++p )
        {
            const Float32 shift = 0.5f * (Float32) p / (Float32) placeCount;
            painter.Draw( camera, 1, shift, still );
            painter.Draw( camera, 1, shift + 0.5f, moved );
            Float32 outline = 0.0f;
            sum += AverageDifference( still, moved, outline );
        }
        return sum / (Float32) placeCount;
    }

    CViewWork( const CViewWork& src );              /**< not implemented */
    CViewWork& operator=( const CViewWork& src );   /**< not implemented */

    const CSurfacePicturePainter& m_source;
    const CSurfacePicturePainter& m_result;
    const CSurfaceComparison::CSettings& m_settings;
    const TVector3 m_centre;
    const Float32 m_reach;
    CSurfaceComparison::TViewVector& m_views;       /**< a view belongs to the thread that has its piece */
};

/** The picture opaque on grey */
IMAGE::TPixelMapPtr
OnBackdrop( const IMAGE::CPixelMap& picture )
{GUCEF_TRACE;

    IMAGE::TPixelMapPtr opaque = MakeRgba( picture.GetDataPtr(), picture.GetWidthInPixels(), picture.GetHeightInPixels() );
    UInt8* texel = static_cast< UInt8* >( opaque->GetDataPtr() );
    for ( UInt32 i=0; i<opaque->GetPixelCount(); ++i, texel+=4 )
    {
        for ( UInt32 c=0; c<3; ++c )
            texel[ c ] = (UInt8) ( ( (Int32) texel[ c ] * texel[ 3 ] + (Int32) Backdrop * ( 255 - texel[ 3 ] ) + 127 ) / 255 );
        texel[ 3 ] = 255;
    }
    return opaque;
}

/** Puts an opaque picture in the middle of a cell, enlarged by whole pixels or made smaller to fit */
bool
PutInCell( const IMAGE::TPixelMapPtr& picture, UInt32 left, UInt32 top, UInt32 cellSide, IMAGE::CPixelMap& sheet )
{GUCEF_TRACE;

    IMAGE::TPixelMapPtr fitting = picture;
    if ( picture->GetWidthInPixels() > cellSide &&
         !IMAGE::CPixelMapResampler::Resample( *picture, cellSide, cellSide, IMAGE::RESAMPLEFILTER_BOX, IMAGE::COLOURSPACE_SRGB, IMAGE::WRAPMODE_CLAMP, fitting ) )
        return false;
    const UInt32 side = fitting->GetWidthInPixels();
    const UInt32 factor = cellSide / side;
    const UInt32 border = ( cellSide - side * factor ) / 2;
    const UInt8* from = static_cast< const UInt8* >( fitting->GetDataPtr() );
    UInt8* to = static_cast< UInt8* >( sheet.GetDataPtr() );
    for ( UInt32 y=0; y<side * factor; ++y )
        for ( UInt32 x=0; x<side * factor; ++x )
            memcpy( to + ( (size_t) ( top + border + y ) * sheet.GetWidthInPixels() + left + border + x ) * 4, from + ( (size_t) ( y / factor ) * side + x / factor ) * 4, 4 );
    return true;
}

void
FillRectangle( IMAGE::CPixelMap& sheet, UInt32 left, UInt32 top, UInt32 width, UInt32 height, UInt8 red, UInt8 green, UInt8 blue )
{GUCEF_TRACE;

    for ( UInt32 y=top; y<top+height; ++y )
    {
        UInt8* texel = static_cast< UInt8* >( sheet.GetDataPtr() ) + ( (size_t) y * sheet.GetWidthInPixels() + left ) * 4;
        for ( UInt32 x=0; x<width; ++x, texel+=4 )
        {
            texel[ 0 ] = red;
            texel[ 1 ] = green;
            texel[ 2 ] = blue;
            texel[ 3 ] = 255;
        }
    }
}

/** A part as a percentage with one decimal */
CORE::CString
PercentText( Float32 part )
{GUCEF_TRACE;

    const UInt32 tenths = part > 0.0f ? (UInt32) ( part * 1000.0f + 0.5f ) : 0;
    return CORE::UInt32ToString( tenths / 10 ) + "." + CORE::UInt32ToString( tenths % 10 ) + " %";
}

/** How far a view is above its limits: the largest value as a part of its limit */
Float32
GetExcess( const CSurfaceComparison::CView& view, const CSurfaceComparison::CSettings& settings )
{GUCEF_TRACE;

    const Float32 least = 1.0e-6f;
    return Larger( view.difference / Larger( settings.maxDifference, least ),
                   Larger( view.localDifference / Larger( settings.maxLocalDifference, least ), view.GetAddedFlicker() / Larger( settings.maxAddedFlicker, least ) ) );
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

const UInt32 CSurfaceComparison::SheetGap;
const UInt32 CSurfaceComparison::MaxSheetSide;
const UInt32 CSurfaceComparison::MaxSamplesPerSide;
/*-------------------------------------------------------------------------*/
CSurfaceComparison::CSettings::CSettings( void )
    : elevations()
    , directions( 8 )
    , distances()
    , verticalFieldOfView( 40.0f )
    , screenHeight( 1080 )
    , maxPictureSide( 1024 )
    , samplesPerSide( 2 )
    , samplesPerPictureSide( 512 )
    , towardsLight( 0.4f, 0.8f, 0.45f )
    , lightStrength( 0.8f )
    , ambientStrength( 0.2f )
    , maxDifference( 0.08f )
    , maxLocalDifference( 0.3f )
    , maxAddedFlicker( 0.03f )
    , keepsPictures( true )
    , threadCount( 0 )
{GUCEF_TRACE;

    elevations.push_back( 50.0f );
    elevations.push_back( 65.0f );
    distances.push_back( 25.0f );
    distances.push_back( 60.0f );
    distances.push_back( 200.0f );
}
/*-------------------------------------------------------------------------*/
bool
CSurfaceComparison::CSettings::IsValid( CORE::CString& problem ) const
{GUCEF_TRACE;

    // the comparisons are written so that a value that is no number is refused
    TVector3 unit;
    if ( elevations.empty() || distances.empty() || 0 == directions )
        problem = "there is no elevation, no distance or no direction to compare from";
    else if ( !( verticalFieldOfView > 0.0f && verticalFieldOfView < 180.0f ) || 0 == screenHeight )
        problem = "the field of view has to be between 0 and 180 degrees and the screen needs a height";
    else if ( maxPictureSide < 16 || maxPictureSide > MaxSheetSide )
        problem = "the largest side of a picture has to be 16 to " + CORE::UInt32ToString( MaxSheetSide ) + " pixels";
    else if ( samplesPerSide < 1 || samplesPerSide > MaxSamplesPerSide )
        problem = "a pixel has 1 to " + CORE::UInt32ToString( MaxSamplesPerSide ) + " rays along each side";
    else if ( !towardsLight.IsFinite() || !towardsLight.TryNormalize( unit, 1.0e-6f ) || !( lightStrength >= 0.0f ) || !( ambientStrength >= 0.0f ) )
        problem = "the light needs a direction and strengths of 0 or more";
    else
    {
        for ( size_t e=0; e<elevations.size(); ++e )
        {
            if ( !( elevations[ e ] >= -90.0f && elevations[ e ] <= 90.0f ) )
            {
                problem = "an elevation has to be -90 to 90 degrees";
                return false;
            }
        }
        for ( size_t d=0; d<distances.size(); ++d )
        {
            if ( !( GetPixelSize( distances[ d ] ) > 0.0f && distances[ d ] < 1.0e9f ) )
            {
                problem = "a distance has to be above 0";
                return false;
            }
        }
        return true;
    }
    return false;
}
/*-------------------------------------------------------------------------*/
Float32
CSurfaceComparison::CSettings::GetPixelSize( Float32 distance ) const
{GUCEF_TRACE;

    return 2.0f * distance * tanf( 0.5f * MATH::CTDegree< Float32 >( verticalFieldOfView ).GetRadians() ) / (Float32) screenHeight;
}
/*-------------------------------------------------------------------------*/
UInt32
CSurfaceComparison::CSettings::GetSamplesPerSide( UInt32 pictureSide ) const
{GUCEF_TRACE;

    const UInt32 wanted = pictureSide > 0 ? samplesPerPictureSide / pictureSide : 0;
    return std::max( samplesPerSide, std::min( MaxSamplesPerSide + 0u, wanted ) );
}
/*-------------------------------------------------------------------------*/
CSurfaceComparison::CView::CView( void )
    : elevation( 0.0f )
    , direction( 0 )
    , distance( 0.0f )
    , pixelSize( 0.0f )
    , side( 0 )
    , difference( 0.0f )
    , outlineDifference( 0.0f )
    , localDifference( 0.0f )
    , sourceFlicker( 0.0f )
    , resultFlicker( 0.0f )
    , isAboveLimit( false )
    , source()
    , result()
{GUCEF_TRACE;

}
/*-------------------------------------------------------------------------*/
Float32
CSurfaceComparison::CView::GetAddedFlicker( void ) const
{GUCEF_TRACE;

    return resultFlicker > sourceFlicker ? resultFlicker - sourceFlicker : 0.0f;
}
/*-------------------------------------------------------------------------*/
CSurfaceComparison::CResult::CResult( void )
    : views()
    , directions( 0 )
    , difference( 0.0f )
    , outlineDifference( 0.0f )
    , localDifference( 0.0f )
    , addedFlicker( 0.0f )
    , viewsAboveLimit( 0 )
{GUCEF_TRACE;

}
/*-------------------------------------------------------------------------*/
bool
CSurfaceComparison::CResult::IsAboveLimit( void ) const
{GUCEF_TRACE;

    return 0 != viewsAboveLimit;
}
/*-------------------------------------------------------------------------*/
bool
CSurfaceComparison::Compare( const CMaterialSurfaceSampler& source, const CMaterialSurfaceSampler& result, const CSettings& settings, CResult& comparison, CORE::CString& problem )
{GUCEF_TRACE;

    comparison = CResult();
    if ( !settings.IsValid( problem ) )
        return false;
    CSurfacePicturePainter sourcePainter, resultPainter;
    CORE::CString reason;
    if ( !sourcePainter.SetSurfaces( source, reason ) )
    {
        problem = "the source cannot be drawn: " + reason;
        return false;
    }
    if ( !resultPainter.SetSurfaces( result, reason ) )
    {
        problem = "the result cannot be drawn: " + reason;
        return false;
    }
    TVector3 towardsLight( 0.0f, 1.0f, 0.0f );
    settings.towardsLight.TryNormalize( towardsLight, 1.0e-6f );
    sourcePainter.SetLight( towardsLight, settings.lightStrength, settings.ambientStrength );
    resultPainter.SetLight( towardsLight, settings.lightStrength, settings.ambientStrength );

    // the pictures show the sphere around both meshes, so they have one size for all directions
    const TVector3& lowA = sourcePainter.GetLow();
    const TVector3& lowB = resultPainter.GetLow();
    const TVector3& highA = sourcePainter.GetHigh();
    const TVector3& highB = resultPainter.GetHigh();
    const TVector3 low( lowA.x < lowB.x ? lowA.x : lowB.x, lowA.y < lowB.y ? lowA.y : lowB.y, lowA.z < lowB.z ? lowA.z : lowB.z );
    const TVector3 high( Larger( highA.x, highB.x ), Larger( highA.y, highB.y ), Larger( highA.z, highB.z ) );
    const TVector3 halfSize = ( high - low ) * 0.5f;
    const Float32 radius = sqrtf( halfSize.Dot( halfSize ) );
    if ( !( radius > 0.0f && radius < 1.0e9f ) )
    {
        problem = "the meshes have no size or one that is too large to draw";
        return false;
    }

    comparison.directions = settings.directions;
    comparison.views.reserve( settings.distances.size() * settings.elevations.size() * settings.directions );
    for ( size_t d=0; d<settings.distances.size(); ++d )
    {
        CView view;
        view.distance = settings.distances[ d ];
        view.pixelSize = settings.GetPixelSize( view.distance );
        const Float32 half = radius / view.pixelSize + Margin;
        if ( 2.0f * half > (Float32) ( settings.maxPictureSide - 1 ) )
        {
            view.side = settings.maxPictureSide;
            view.pixelSize = radius / ( 0.5f * (Float32) view.side - Margin );
        }
        else
            view.side = 2 * (UInt32) ceilf( half );
        for ( size_t e=0; e<settings.elevations.size(); ++e )
        {
            view.elevation = settings.elevations[ e ];
            for ( view.direction=0; view.direction<settings.directions; ++view.direction )
                comparison.views.push_back( view );
        }
    }

    CViewWork drawing( sourcePainter, resultPainter, settings, ( low + high ) * 0.5f, 1.01f * radius, comparison.views );
    CPieceWork work( drawing, (UInt32) comparison.views.size() );
    if ( !work.Run( settings.threadCount ) )
    {
        comparison = CResult();
        problem = "a picture of the comparison cannot be drawn";
        return false;
    }
    for ( size_t v=0; v<comparison.views.size(); ++v )
    {
        const CView& view = comparison.views[ v ];
        comparison.difference = Larger( comparison.difference, view.difference );
        comparison.outlineDifference = Larger( comparison.outlineDifference, view.outlineDifference );
        comparison.localDifference = Larger( comparison.localDifference, view.localDifference );
        comparison.addedFlicker = Larger( comparison.addedFlicker, view.GetAddedFlicker() );
        if ( view.isAboveLimit )
            ++comparison.viewsAboveLimit;
    }
    return true;
}
/*-------------------------------------------------------------------------*/
bool
CSurfaceComparison::Compare( const CAssetScene& sourceScene, const CAssetMesh& source, const CAssetScene& resultScene, const CAssetMesh& result,
                             const CSettings& settings, CResult& comparison, CConversionReport& report, CORE::CString& problem )
{GUCEF_TRACE;

    comparison = CResult();
    if ( !settings.IsValid( problem ) )
        return false;
    CMaterialSurfaceSampler sourceSurfaces, resultSurfaces;
    CORE::CString reason;
    if ( !sourceSurfaces.SetMesh( sourceScene, source, report, reason ) )
    {
        problem = "the source cannot be drawn: " + reason;
        return false;
    }
    if ( !resultSurfaces.SetMesh( resultScene, result, report, reason ) )
    {
        problem = "the result cannot be drawn: " + reason;
        return false;
    }
    return Compare( sourceSurfaces, resultSurfaces, settings, comparison, problem );
}
/*-------------------------------------------------------------------------*/
bool
CSurfaceComparison::MakeDifference( const IMAGE::CPixelMap& source, const IMAGE::CPixelMap& result, IMAGE::TPixelMapPtr& difference )
{GUCEF_TRACE;

    const UInt32 width = source.GetWidthInPixels();
    const UInt32 height = source.GetHeightInPixels();
    if ( !IsRgba( source ) || !IsRgba( result ) || width != result.GetWidthInPixels() || height != result.GetHeightInPixels() )
        return false;
    IMAGE::TPixelMapPtr picture = MakeRgba( GUCEF_NULL, width, height );
    const UInt8* a = static_cast< const UInt8* >( source.GetDataPtr() );
    const UInt8* b = static_cast< const UInt8* >( result.GetDataPtr() );
    UInt8* texel = static_cast< UInt8* >( picture->GetDataPtr() );
    for ( UInt32 i=0; i<picture->GetPixelCount(); ++i, a+=4, b+=4, texel+=4 )
    {
        // an area that only one of them covers is bright, also where the mesh is dark
        const Int32 outline = Distance( a[ 3 ], b[ 3 ] );
        for ( UInt32 c=0; c<3; ++c )
        {
            const Int32 distance = Distance( Weighted( a, c ), Weighted( b, c ) );
            texel[ c ] = (UInt8) ( distance > outline ? distance : outline );
        }
        texel[ 3 ] = 255;
    }
    difference = picture;
    return true;
}
/*-------------------------------------------------------------------------*/
bool
CSurfaceComparison::MakeContactSheet( const CResult& comparison, UInt32 cellSide, IMAGE::TPixelMapPtr& sheet, CORE::CString& problem )
{GUCEF_TRACE;

    static const UInt32 rowsPerView = 3;

    const UInt32 viewCount = (UInt32) comparison.views.size();
    if ( 0 == viewCount || 0 == comparison.directions || 0 != viewCount % comparison.directions || 0 == cellSide )
    {
        problem = "there is nothing to put on a contact sheet";
        return false;
    }
    UInt32 largest = 0;
    for ( UInt32 v=0; v<viewCount; ++v )
    {
        const CView& view = comparison.views[ v ];
        if ( view.source.IsNULL() || view.result.IsNULL() )
        {
            problem = "the comparison has not kept its pictures";
            return false;
        }
        largest = view.side > largest ? view.side : largest;
    }
    cellSide = largest < cellSide ? largest : cellSide;
    const UInt64 pitch = (UInt64) cellSide + SheetGap;
    const UInt64 width = comparison.directions * pitch + SheetGap;
    const UInt64 height = (UInt64) ( viewCount / comparison.directions ) * rowsPerView * pitch + SheetGap;
    if ( width > MaxSheetSide || height > MaxSheetSide )
    {
        problem = "the contact sheet would be " + CORE::UInt64ToString( width ) + " x " + CORE::UInt64ToString( height ) + " pixels, more than " + CORE::UInt32ToString( MaxSheetSide ) + ": ask for smaller pictures";
        return false;
    }

    IMAGE::TPixelMapPtr made = MakeRgba( GUCEF_NULL, (UInt32) width, (UInt32) height );
    FillRectangle( *made, 0, 0, (UInt32) width, (UInt32) height, 0, 0, 0 );
    // the frames first: a frame uses the gaps around its pictures, which it shares with its neighbours
    for ( UInt32 v=0; v<viewCount; ++v )
    {
        if ( comparison.views[ v ].isAboveLimit )
            FillRectangle( *made, (UInt32) ( ( v % comparison.directions ) * pitch ), (UInt32) ( ( v / comparison.directions ) * rowsPerView * pitch ),
                           (UInt32) pitch + SheetGap, (UInt32) ( rowsPerView * pitch ) + SheetGap, 220, 30, 30 );
    }
    for ( UInt32 v=0; v<viewCount; ++v )
    {
        const CView& view = comparison.views[ v ];
        IMAGE::TPixelMapPtr difference;
        if ( !IsRgba( *view.source ) || !IsRgba( *view.result ) || view.source->GetWidthInPixels() != view.source->GetHeightInPixels() ||
             !MakeDifference( *view.source, *view.result, difference ) )
        {
            problem = "the pictures of a view do not belong together";
            return false;
        }
        const IMAGE::TPixelMapPtr cells[ rowsPerView ] = { OnBackdrop( *view.source ), OnBackdrop( *view.result ), difference };
        for ( UInt32 r=0; r<rowsPerView; ++r )
        {
            const UInt32 left = (UInt32) ( SheetGap + ( v % comparison.directions ) * pitch );
            const UInt32 top = (UInt32) ( SheetGap + ( ( v / comparison.directions ) * rowsPerView + r ) * pitch );
            const UInt8 grey = 2 == r ? 0 : Backdrop;
            FillRectangle( *made, left, top, cellSide, cellSide, grey, grey, grey );
            if ( !PutInCell( cells[ r ], left, top, cellSide, *made ) )
            {
                problem = "a picture cannot be made smaller for the contact sheet";
                return false;
            }
        }
    }
    sheet = made;
    return true;
}
/*-------------------------------------------------------------------------*/
void
CSurfaceComparison::Report( const CResult& comparison, const CSettings& settings, const CORE::CString& subject, CConversionReport& report )
{GUCEF_TRACE;

    if ( comparison.views.empty() )
        return;
    CORE::CString message = "looks different from its source by " + PercentText( comparison.difference ) + " (limit " + PercentText( settings.maxDifference ) + "), in one place by " +
                            PercentText( comparison.localDifference ) + " (limit " + PercentText( settings.maxLocalDifference ) + "), in its outline by " + PercentText( comparison.outlineDifference ) +
                            ", and flickers more by " + PercentText( comparison.addedFlicker ) + " (limit " + PercentText( settings.maxAddedFlicker ) + "): the largest values of " +
                            CORE::UInt32ToString( (UInt32) comparison.views.size() ) + " views";
    if ( !comparison.IsAboveLimit() )
    {
        report.AddInfo( ReportSource, subject, message );
        return;
    }
    size_t worst = 0;
    for ( size_t v=1; v<comparison.views.size(); ++v )
        if ( GetExcess( comparison.views[ v ], settings ) > GetExcess( comparison.views[ worst ], settings ) )
            worst = v;
    const CView& view = comparison.views[ worst ];
    report.AddWarning( ReportSource, subject, message + "; " + CORE::UInt32ToString( comparison.viewsAboveLimit ) + " are above a limit, most at " + CORE::ToString( view.distance ) + " m, " +
                       CORE::ToString( view.elevation ) + " degrees up, direction " + CORE::UInt32ToString( view.direction + 1 ) + " of " + CORE::UInt32ToString( comparison.directions ) );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETCONVERTER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
