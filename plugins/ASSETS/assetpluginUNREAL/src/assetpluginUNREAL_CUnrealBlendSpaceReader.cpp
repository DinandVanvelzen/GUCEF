/*
 *  assetpluginUNREAL: Reads a BlendSpace export of an editor package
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

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALBLENDSPACEREADER_H
#include "assetpluginUNREAL_CUnrealBlendSpaceReader.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALBLENDSPACEREADER_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALBLENDSPACEREADER_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALEXPORTPROPERTYCACHE_H
#include "assetpluginUNREAL_CUnrealExportPropertyCache.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALEXPORTPROPERTYCACHE_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALEXPORTPROPERTYCACHE_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALOBJECTPROPERTIES_H
#include "assetpluginUNREAL_CUnrealObjectProperties.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALOBJECTPROPERTIES_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALOBJECTPROPERTIES_H ? */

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

/** The name of the smoothing type of an EFilterInterpolationType value ("BSIT_Cubic", "EFilterInterpolationType::BSIT_Cubic"), empty for an unknown one */
static CORE::CString
SmoothingTypeName( const CORE::CString& value )
{GUCEF_TRACE;

    if ( value.HasSubstr( "Average" ) >= 0 )
        return "average";
    if ( value.HasSubstr( "Linear" ) >= 0 )
        return "linear";
    if ( value.HasSubstr( "Cubic" ) >= 0 )
        return "cubic";
    if ( value.HasSubstr( "EaseInOut" ) >= 0 )
        return "easeInOut";
    if ( value.HasSubstr( "Exponential" ) >= 0 )
        return "exponential";
    if ( value.HasSubstr( "SpringDamper" ) >= 0 )
        return "springDamper";
    return CORE::CString::Empty;
}

/*-------------------------------------------------------------------------*/

/** Whether the element at 'pointElement' holds the sample with a weight of 1 */
static bool
ElementHoldsSample( const CUnrealBlendSpace& space, size_t pointElement, UInt32 sample )
{GUCEF_TRACE;

    if ( pointElement >= space.grid.size() )
        return false;
    const CUnrealBlendSpace::SGridElement& element = space.grid[ pointElement ];
    for ( UInt32 k=0; k<3; ++k )
        if ( element.samples[ k ] == (Int32) sample && element.weights[ k ] > 0.99f )
            return true;
    return false;
}

/*-------------------------------------------------------------------------*/

/**
 *  Puts the grid in the order x first: the file order of a 2D grid is one of 'x * ( divisions of y + 1 ) + y' and
 *  'y * ( divisions of x + 1 ) + x'. The order that places every sample that lies on a grid point at its point is taken.
 */
static bool
ArrangeGrid( CUnrealBlendSpace& space, CORE::CString::StringVector& notes, CORE::CString& error )
{GUCEF_TRACE;

    const UInt32 n0 = space.axes[ 0 ].gridDivisions > 0 ? (UInt32) space.axes[ 0 ].gridDivisions : 1;
    const UInt32 n1 = space.twoDimensions ? ( space.axes[ 1 ].gridDivisions > 0 ? (UInt32) space.axes[ 1 ].gridDivisions : 1 ) : 0;
    const size_t points = (size_t) ( n0 + 1 ) * ( n1 + 1 );
    if ( space.grid.size() != points )
    {
        error = "GridSamples holds " + CORE::UInt64ToString( space.grid.size() ) + " elements, the grid has " + CORE::UInt64ToString( points ) + " points";
        return false;
    }
    if ( !space.twoDimensions )
        return true;

    const Float64 span0 = space.axes[ 0 ].maximum - space.axes[ 0 ].minimum;
    const Float64 span1 = space.axes[ 1 ].maximum - space.axes[ 1 ].minimum;
    UInt32 checked = 0;
    UInt32 fitsFile = 0;        // 'x * ( n1 + 1 ) + y'
    UInt32 fitsPlain = 0;       // 'y * ( n0 + 1 ) + x'
    for ( size_t s=0; s<space.samples.size(); ++s )
    {
        const Float64 fx = span0 > 0.0 ? ( space.samples[ s ].position[ 0 ] - space.axes[ 0 ].minimum ) / span0 * n0 : -1.0;
        const Float64 fy = span1 > 0.0 ? ( space.samples[ s ].position[ 1 ] - space.axes[ 1 ].minimum ) / span1 * n1 : -1.0;
        const Float64 rx = floor( fx + 0.5 );
        const Float64 ry = floor( fy + 0.5 );
        if ( rx < 0.0 || ry < 0.0 || rx > n0 || ry > n1 || fabs( fx - rx ) > 1.0e-3 || fabs( fy - ry ) > 1.0e-3 )
            continue;
        ++checked;
        const UInt32 x = (UInt32) rx;
        const UInt32 y = (UInt32) ry;
        if ( ElementHoldsSample( space, (size_t) x * ( n1 + 1 ) + y, (UInt32) s ) )
            ++fitsFile;
        if ( ElementHoldsSample( space, (size_t) y * ( n0 + 1 ) + x, (UInt32) s ) )
            ++fitsPlain;
    }
    bool fileOrder = true;
    if ( checked > 0 )
    {
        if ( fitsFile == checked )
            fileOrder = true;
        else
        if ( fitsPlain == checked )
            fileOrder = false;
        else
        {
            error = "GridSamples fits neither the order x * ( divisions of y + 1 ) + y nor y * ( divisions of x + 1 ) + x for the sample positions";
            return false;
        }
    }
    else
        notes.push_back( "blend space grid order assumed: no sample lies on a grid point to check it" );

    if ( fileOrder )
    {
        CUnrealBlendSpace::TGridElementVector arranged( points );
        for ( UInt32 x=0; x<=n0; ++x )
            for ( UInt32 y=0; y<=n1; ++y )
                arranged[ (size_t) y * ( n0 + 1 ) + x ] = space.grid[ (size_t) x * ( n1 + 1 ) + y ];
        space.grid = arranged;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

static void
ReadAxes( const CORE::CDataNode& root, bool isUe5, CUnrealBlendSpace& out )
{GUCEF_TRACE;

    const UInt32 axes = out.twoDimensions ? 2 : 1;
    for ( UInt32 a=0; a<axes; ++a )
    {
        CUnrealBlendSpace::SAxis& axis = out.axes[ a ];
        const CORE::CDataNode* parameter = CUnrealObjectProperties::FindStaticArrayElement( root, "BlendParameters", a );
        if ( GUCEF_NULL != parameter )
        {
            const CUnrealObjectProperties values( *parameter );
            const CORE::CString displayName = values.GetString( "DisplayName", "None" );
            axis.name = displayName.Equals( "None", false ) ? CORE::CString::Empty : displayName;
            axis.minimum = values.GetDouble( "Min", 0.0 );
            axis.maximum = values.GetDouble( "Max", 100.0 );
            axis.gridDivisions = values.GetInt32( "GridNum", 4 );
            axis.snapToGrid = values.GetBool( "bSnapToGrid", false );
            axis.wrap = values.GetBool( "bWrapInput", false );
        }
        const CORE::CDataNode* interpolation = CUnrealObjectProperties::FindStaticArrayElement( root, "InterpolationParam", a );
        if ( GUCEF_NULL != interpolation )
        {
            const CUnrealObjectProperties values( *interpolation );
            axis.smoothingTime = values.GetDouble( "InterpolationTime", 0.0 );
            axis.dampingRatio = values.GetDouble( "DampingRatio", 1.0 );
            axis.maxSpeed = values.GetDouble( "MaxSpeed", 0.0 );
            if ( values.Has( "InterpolationType" ) )
                axis.smoothingType = SmoothingTypeName( values.GetString( "InterpolationType" ) );
            else
                axis.smoothingType = isUe5 ? "springDamper" : "average";
        }
        else
            axis.smoothingType = CORE::CString::Empty;
        if ( axis.smoothingTime <= 0.0 )
            axis.smoothingType = CORE::CString::Empty;
    }
}

/*-------------------------------------------------------------------------*/

static void
ReadSamples( const CUnrealObjectProperties& values, CUnrealBlendSpace& out )
{GUCEF_TRACE;

    const UInt32 count = values.GetCount( "SampleData" );
    for ( UInt32 i=0; i<count; ++i )
    {
        const CORE::CString base = "SampleData/" + CORE::UInt32ToString( i );
        CUnrealBlendSpace::SSample sample;
        sample.animationPath = values.GetString( base + "/Animation" );
        sample.position[ 0 ] = values.GetComponent( base + "/SampleValue", "x", 0.0 );
        sample.position[ 1 ] = values.GetComponent( base + "/SampleValue", "y", 0.0 );
        sample.position[ 2 ] = values.GetComponent( base + "/SampleValue", "z", 0.0 );
        sample.rateScale = values.GetDouble( base + "/RateScale", 1.0 );
        out.samples.push_back( sample );
    }
}

/*-------------------------------------------------------------------------*/

static void
ReadGrid( const CUnrealObjectProperties& values, CUnrealBlendSpace& out )
{GUCEF_TRACE;

    const UInt32 count = values.GetCount( "GridSamples" );
    for ( UInt32 i=0; i<count; ++i )
    {
        const CORE::CDataNode* node = values.Find( "GridSamples/" + CORE::UInt32ToString( i ) );
        CUnrealBlendSpace::SGridElement element;
        if ( GUCEF_NULL != node )
        {
            for ( UInt32 k=0; k<3; ++k )
            {
                const CORE::CDataNode* index = CUnrealObjectProperties::FindStaticArrayElement( *node, "Indices", k );
                const CORE::CDataNode* weight = CUnrealObjectProperties::FindStaticArrayElement( *node, "Weights", k );
                element.samples[ k ] = GUCEF_NULL != index ? index->GetValue().AsInt32( -1 ) : -1;
                element.weights[ k ] = GUCEF_NULL != weight ? weight->GetValue().AsFloat32( 0.0f ) : 0.0f;
            }
        }
        out.grid.push_back( element );
    }
}

/*-------------------------------------------------------------------------*/

/** The sample indices of the segments or triangles of BlendSpaceData: 'corners' per entry, a missing index holds the default 0 */
static void
ReadSampleIndexLists( const CUnrealObjectProperties& values, const CORE::CString& listPath, UInt32 corners, UInt32 sampleCount, CUnrealBlendSpace::TUInt32Vector& out, UInt32& dropped )
{GUCEF_TRACE;

    const UInt32 count = values.GetCount( listPath );
    for ( UInt32 i=0; i<count; ++i )
    {
        const CORE::CDataNode* node = values.Find( listPath + "/" + CORE::UInt32ToString( i ) );
        if ( GUCEF_NULL == node )
            continue;
        UInt32 indices[ 3 ] = { 0, 0, 0 };
        bool valid = true;
        for ( UInt32 k=0; k<corners; ++k )
        {
            const CORE::CDataNode* element = CUnrealObjectProperties::FindStaticArrayElement( *node, "SampleIndices", k );
            const Int32 index = GUCEF_NULL != element ? element->GetValue().AsInt32( 0 ) : 0;
            if ( index < 0 || (UInt32) index >= sampleCount )
                valid = false;
            indices[ k ] = (UInt32) index;
        }
        if ( !valid )
        {
            ++dropped;
            continue;
        }
        for ( UInt32 k=0; k<corners; ++k )
            out.push_back( indices[ k ] );
    }
}

/*-------------------------------------------------------------------------*/

CUnrealBlendSpaceReader::CUnrealBlendSpaceReader( void )
    : m_error()
    , m_notes()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

bool
CUnrealBlendSpaceReader::Read( CUnrealPackage& package, UInt32 blendSpaceExport, CUnrealBlendSpace& out )
{GUCEF_TRACE;

    m_notes.clear();
    m_error = CORE::CString();
    out = CUnrealBlendSpace();

    const CUnrealPackage::TExportVector& exports = package.GetExports();
    if ( blendSpaceExport >= exports.size() )
    {
        m_error = "The export " + CORE::UInt32ToString( blendSpaceExport ) + " does not exist";
        return false;
    }
    CUnrealExportPropertyCache cache;
    const CORE::CDataNode* root = cache.Get( package, (Int32) blendSpaceExport );
    if ( GUCEF_NULL == root )
    {
        m_error = cache.GetError();
        return false;
    }
    const CUnrealObjectProperties values( *root );
    const CORE::CString className = package.GetClassName( exports[ blendSpaceExport ] );
    const bool isUe5 = package.GetVersions().GetUe5Version() > 0;

    out.name = exports[ blendSpaceExport ].objectName;
    out.skeletonPath = values.GetString( "Skeleton" );
    out.twoDimensions = !className.EndsWith( "1D" );
    out.additive = className.HasSubstr( "AimOffset" ) >= 0;
    out.loop = values.GetBool( "bLoop", true );
    out.weightSpeed = values.GetDouble( "TargetWeightInterpolationSpeedPerSec", 0.0 );
    out.weightEaseInOut = values.GetBool( "bTargetWeightInterpolationEaseInOut", true );
    out.useGrid = values.GetBool( "bInterpolateUsingGrid", false );

    ReadAxes( *root, isUe5, out );
    ReadSamples( values, out );
    ReadGrid( values, out );

    UInt32 dropped = 0;
    if ( out.twoDimensions )
        ReadSampleIndexLists( values, "BlendSpaceData/Triangles", 3, (UInt32) out.samples.size(), out.triangles, dropped );
    else
        ReadSampleIndexLists( values, "BlendSpaceData/Segments", 2, (UInt32) out.samples.size(), out.segments, dropped );
    if ( dropped > 0 )
        out.notes.push_back( "blend space data: " + CORE::UInt32ToString( dropped ) + " entry(ies) name a sample that does not exist and are dropped" );

    // UE4 blend spaces carry only the grid
    if ( !out.grid.empty() && ( out.triangles.empty() && out.segments.empty() ) )
        out.useGrid = true;
    if ( out.useGrid )
    {
        if ( out.grid.empty() )
        {
            out.useGrid = false;
            out.notes.push_back( "blend space interpolates over the grid but stores no grid: the weights are computed from the sample positions" );
        }
        else
        if ( !ArrangeGrid( out, out.notes, m_error ) )
        {
            return false;
        }
    }
    else
        out.grid.clear();

    if ( values.Has( "AxisToScaleAnimation" ) && !values.GetString( "AxisToScaleAnimation" ).EndsWith( "None" ) )
        out.notes.push_back( "blend space axis to scale animation (" + values.GetString( "AxisToScaleAnimation" ) + ") is not converted" );
    if ( values.GetCount( "PerBoneBlend" ) > 0 || values.GetCount( "ManualPerBoneOverrides" ) > 0 )
        out.notes.push_back( "blend space per bone smoothing is not converted" );
    if ( values.GetBool( "bAllowMeshSpaceBlending", false ) )
        out.notes.push_back( "blend space mesh space blending is not converted" );
    for ( size_t s=0; s<out.samples.size(); ++s )
    {
        if ( values.GetBool( "SampleData/" + CORE::UInt64ToString( s ) + "/bUseSingleFrameForBlending", false ) )
        {
            out.notes.push_back( "blend space samples that blend from a single frame are blended as full animations" );
            break;
        }
    }
    if ( out.additive )
        out.notes.push_back( "aim offset blend space converted as a normal blend space; its samples are additive" );
    m_notes = out.notes;
    return true;
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CUnrealBlendSpaceReader::GetError( void ) const
{GUCEF_TRACE;

    return m_error;
}

/*-------------------------------------------------------------------------*/

const CORE::CString::StringVector&
CUnrealBlendSpaceReader::GetNotes( void ) const
{GUCEF_TRACE;

    return m_notes;
}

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
