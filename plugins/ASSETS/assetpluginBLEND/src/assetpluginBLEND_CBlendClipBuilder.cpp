/*
 *  assetpluginBLEND: Builds the animation clip of an action from its curves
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
//      INCLUDES                                                    //
//                                                                         //
//-------------------------------------------------------------------------*/

#include <math.h>

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#ifndef GUCEF_ASSETPLUGIN_BLEND_CBLENDOBJECTREADER_H
#include "assetpluginBLEND_CBlendObjectReader.h"
#define GUCEF_ASSETPLUGIN_BLEND_CBLENDOBJECTREADER_H
#endif /* GUCEF_ASSETPLUGIN_BLEND_CBLENDOBJECTREADER_H ? */

#include "assetpluginBLEND_CBlendClipBuilder.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                   //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETPLUGIN {
namespace BLEND {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

static const char* const SourceName = "blend";

/** The most samples that one channel gets: a curve of more frames is not sampled */
static const Float32 MaxSamples = 200000.0f;

/** How far apart the key frames of two curves can be and still be the same key frame */
static const Float32 FrameTolerance = 1.0e-3f;

}

/*-------------------------------------------------------------------------*/

CBlendClipBuilder::CPrefix::CPrefix( void )
    : m_transform()
    , m_deltaLocation()
    , m_deltaRotation()
    , m_deltaScale()
{GUCEF_TRACE;

    for ( UInt32 c=0; c<3; ++c )
    {
        m_deltaLocation[ c ] = 0.0f;
        m_deltaScale[ c ] = 1.0f;
    }
}

CBlendClipBuilder::CPrefix::CPrefix( const MATH::TFloat32Transform3D& transform )
    : m_transform( transform )
    , m_deltaLocation()
    , m_deltaRotation()
    , m_deltaScale()
{GUCEF_TRACE;

    for ( UInt32 c=0; c<3; ++c )
    {
        m_deltaLocation[ c ] = 0.0f;
        m_deltaScale[ c ] = 1.0f;
    }
}

void
CBlendClipBuilder::CPrefix::SetDelta( const Float32* location, const MATH::TFloat32Quaternion& rotation, const Float32* scale )
{GUCEF_TRACE;

    for ( UInt32 c=0; c<3; ++c )
    {
        m_deltaLocation[ c ] = location[ c ];
        m_deltaScale[ c ] = scale[ c ];
    }
    m_deltaRotation = rotation;
}

void
CBlendClipBuilder::CPrefix::MapTranslation( const Float32* in, Float32* out, bool isTangent ) const
{GUCEF_TRACE;

    const Float32 location[ 3 ] = { in[ 0 ] + ( isTangent ? 0.0f : m_deltaLocation[ 0 ] ), in[ 1 ] + ( isTangent ? 0.0f : m_deltaLocation[ 1 ] ), in[ 2 ] + ( isTangent ? 0.0f : m_deltaLocation[ 2 ] ) };
    const MATH::TFloat32Vector3D scaled( location[ 0 ] * m_transform.scale.x, location[ 1 ] * m_transform.scale.y, location[ 2 ] * m_transform.scale.z );
    const MATH::TFloat32Vector3D rotated = m_transform.rotation.Rotate( scaled );
    out[ 0 ] = rotated.x + ( isTangent ? 0.0f : m_transform.position.x );
    out[ 1 ] = rotated.y + ( isTangent ? 0.0f : m_transform.position.y );
    out[ 2 ] = rotated.z + ( isTangent ? 0.0f : m_transform.position.z );
}

void
CBlendClipBuilder::CPrefix::MapRotation( const Float32* in, Float32* out ) const
{GUCEF_TRACE;

    const MATH::TFloat32Quaternion rotation = ( m_transform.rotation * m_deltaRotation ) * MATH::TFloat32Quaternion::FromXYZW( in[ 0 ], in[ 1 ], in[ 2 ], in[ 3 ] );
    out[ 0 ] = rotation.x;
    out[ 1 ] = rotation.y;
    out[ 2 ] = rotation.z;
    out[ 3 ] = rotation.w;
}

void
CBlendClipBuilder::CPrefix::MapScale( const Float32* in, Float32* out ) const
{GUCEF_TRACE;

    out[ 0 ] = in[ 0 ] * m_deltaScale[ 0 ] * m_transform.scale.x;
    out[ 1 ] = in[ 1 ] * m_deltaScale[ 1 ] * m_transform.scale.y;
    out[ 2 ] = in[ 2 ] * m_deltaScale[ 2 ] * m_transform.scale.z;
}

/*-------------------------------------------------------------------------*/

CBlendClipBuilder::CTimeMap::CTimeMap( void )
    : m_start( 0.0f )
    , m_actionStart( 0.0f )
    , m_actionEnd( 0.0f )
    , m_scale( 1.0f )
    , m_repeat( 1.0f )
{GUCEF_TRACE;

}

CBlendClipBuilder::CTimeMap::CTimeMap( Float32 start, Float32 actionStart, Float32 actionEnd, Float32 scale, Float32 repeat )
    : m_start( start )
    , m_actionStart( actionStart )
    , m_actionEnd( actionEnd )
    , m_scale( scale > 0.0f ? scale : 1.0f )
    , m_repeat( repeat > 1.0f ? repeat : 1.0f )
{GUCEF_TRACE;

}

Float32 CBlendClipBuilder::CTimeMap::GetScale( void ) const { return m_scale; }
Float32 CBlendClipBuilder::CTimeMap::GetStart( void ) const { return m_start; }
bool CBlendClipBuilder::CTimeMap::IsRepeated( void ) const { return m_repeat > 1.0f; }

Float32
CBlendClipBuilder::CTimeMap::ToTimeline( Float32 actionFrame ) const
{GUCEF_TRACE;

    return m_start + ( actionFrame - m_actionStart ) * m_scale;
}

Float32
CBlendClipBuilder::CTimeMap::ToAction( Float32 timelineFrame ) const
{GUCEF_TRACE;

    Float32 offset = ( timelineFrame - m_start ) / m_scale;
    const Float32 length = m_actionEnd - m_actionStart;
    if ( m_repeat > 1.0f && length > 0.0f && offset > 0.0f )
    {
        const Float32 wrapped = fmodf( offset, length );
        // the end of the last repetition is the last frame of the action, not its first
        offset = ( 0.0f == wrapped && offset > 0.0f ) ? length : wrapped;
    }
    return m_actionStart + offset;
}

Float32
CBlendClipBuilder::CTimeMap::GetRepeatEnd( void ) const
{GUCEF_TRACE;

    return m_start + ( m_actionEnd - m_actionStart ) * m_scale * m_repeat;
}

/*-------------------------------------------------------------------------*/

CBlendClipBuilder::CTransformTarget::CTransformTarget( UInt32 node, const CORE::CString& subject, Int64 rotationMode, const CPrefix& prefix )
    : m_node( node )
    , m_subject( subject )
    , m_rotationMode( rotationMode )
    , m_prefix( prefix )
{GUCEF_TRACE;

    for ( UInt32 p=0; p<PROPERTY_COUNT; ++p )
        for ( UInt32 c=0; c<MaxComponents; ++c )
        {
            m_base[ p ][ c ] = 0.0f;
            m_curves[ p ][ c ] = -1;
        }
    for ( UInt32 c=0; c<3; ++c )
        m_base[ PROPERTY_SCALE ][ c ] = 1.0f;
    m_base[ PROPERTY_QUATERNION ][ 0 ] = 1.0f;
    m_base[ PROPERTY_AXISANGLE ][ 2 ] = 1.0f;
}

UInt32 CBlendClipBuilder::CTransformTarget::GetNode( void ) const { return m_node; }
const CORE::CString& CBlendClipBuilder::CTransformTarget::GetSubject( void ) const { return m_subject; }
Int64 CBlendClipBuilder::CTransformTarget::GetRotationMode( void ) const { return m_rotationMode; }
const CBlendClipBuilder::CPrefix& CBlendClipBuilder::CTransformTarget::GetPrefix( void ) const { return m_prefix; }
Float32 CBlendClipBuilder::CTransformTarget::GetBase( EProperty property, UInt32 component ) const { return m_base[ property ][ component ]; }
void CBlendClipBuilder::CTransformTarget::SetBase( EProperty property, UInt32 component, Float32 value ) { m_base[ property ][ component ] = value; }
Int32 CBlendClipBuilder::CTransformTarget::GetCurve( EProperty property, UInt32 component ) const { return m_curves[ property ][ component ]; }
void CBlendClipBuilder::CTransformTarget::SetCurve( EProperty property, UInt32 component, Int32 curve ) { m_curves[ property ][ component ] = curve; }

bool
CBlendClipBuilder::CTransformTarget::HasCurves( EProperty property ) const
{GUCEF_TRACE;

    for ( UInt32 c=0; c<MaxComponents; ++c )
        if ( m_curves[ property ][ c ] >= 0 )
            return true;
    return false;
}

/*-------------------------------------------------------------------------*/

CBlendClipBuilder::CWeightsTarget::CWeightsTarget( UInt32 node )
    : m_node( node )
    , m_names()
    , m_curves()
{GUCEF_TRACE;

}

UInt32 CBlendClipBuilder::CWeightsTarget::GetNode( void ) const { return m_node; }
UInt32 CBlendClipBuilder::CWeightsTarget::GetCount( void ) const { return (UInt32) m_curves.size(); }
const CORE::CString& CBlendClipBuilder::CWeightsTarget::GetName( UInt32 index ) const { return m_names[ index ]; }
Int32 CBlendClipBuilder::CWeightsTarget::GetCurve( UInt32 index ) const { return m_curves[ index ]; }

void
CBlendClipBuilder::CWeightsTarget::AddCurve( const CORE::CString& targetName, Int32 curve )
{GUCEF_TRACE;

    for ( size_t n=0; n<m_names.size(); ++n )
        if ( m_names[ n ] == targetName )
        {
            m_curves[ n ] = curve;
            return;
        }
    m_names.push_back( targetName );
    m_curves.push_back( curve );
}

/*-------------------------------------------------------------------------*/

CBlendClipBuilder::CBlendClipBuilder( ASSETCONVERTER::CConversionReport& report, const CORE::CString& name, Float32 frameRate )
    : m_report( report )
    , m_name( name )
    , m_frameRate( frameRate > 0.0f ? frameRate : 24.0f )
    , m_timeMap()
    , m_curves()
    , m_used()
    , m_transformTargets()
    , m_weightsTargets()
    , m_first( 0.0f )
    , m_last( 0.0f )
    , m_isSampled( false )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void CBlendClipBuilder::SetTimeMap( const CTimeMap& map ) { m_timeMap = map; }

UInt32
CBlendClipBuilder::AddCurve( const CBlendFCurve& curve )
{GUCEF_TRACE;

    m_curves.push_back( curve );
    m_used.push_back( 0 );
    return (UInt32) m_curves.size() - 1;
}

UInt32
CBlendClipBuilder::AddTransformTarget( UInt32 node, const CORE::CString& subject, Int64 rotationMode, const CPrefix& prefix )
{GUCEF_TRACE;

    m_transformTargets.push_back( CTransformTarget( node, subject, rotationMode, prefix ) );
    return (UInt32) m_transformTargets.size() - 1;
}

void
CBlendClipBuilder::SetBase( UInt32 target, EProperty property, UInt32 component, Float32 value )
{GUCEF_TRACE;

    if ( target < m_transformTargets.size() && component < MaxComponents )
        m_transformTargets[ target ].SetBase( property, component, value );
}

void
CBlendClipBuilder::SetCurve( UInt32 target, EProperty property, UInt32 component, UInt32 curve )
{GUCEF_TRACE;

    if ( target < m_transformTargets.size() && component < GetComponentCount( property ) && curve < m_curves.size() )
        m_transformTargets[ target ].SetCurve( property, component, (Int32) curve );
}

UInt32
CBlendClipBuilder::AddWeightsTarget( UInt32 node )
{GUCEF_TRACE;

    m_weightsTargets.push_back( CWeightsTarget( node ) );
    return (UInt32) m_weightsTargets.size() - 1;
}

void
CBlendClipBuilder::AddWeightCurve( UInt32 target, const CORE::CString& targetName, UInt32 curve )
{GUCEF_TRACE;

    if ( target < m_weightsTargets.size() && curve < m_curves.size() )
        m_weightsTargets[ target ].AddCurve( targetName, (Int32) curve );
}

/*-------------------------------------------------------------------------*/

UInt32
CBlendClipBuilder::GetComponentCount( EProperty property )
{GUCEF_TRACE;

    return PROPERTY_QUATERNION == property || PROPERTY_AXISANGLE == property ? 4 : 3;
}

bool
CBlendClipBuilder::IsRotation( EKind kind )
{GUCEF_TRACE;

    return KIND_QUATERNION == kind || KIND_EULER == kind || KIND_AXISANGLE == kind;
}

void
CBlendClipBuilder::MarkUsed( Int32 curve )
{GUCEF_TRACE;

    if ( curve >= 0 && (size_t) curve < m_used.size() )
        m_used[ (size_t) curve ] = 1;
}

/*-------------------------------------------------------------------------*/

bool
CBlendClipBuilder::CanKeep( const GUCEF::vector< UInt32 >& present, ASSETCONVERTER::TAnimationInterpolation& interpolation ) const
{GUCEF_TRACE;

    if ( present.empty() || m_timeMap.IsRepeated() )
        return false;
    const CBlendFCurve& lead = m_curves[ present[ 0 ] ];
    CBlendFCurve::EInterpolation common = lead.GetCommonInterpolation();
    for ( size_t p=0; p<present.size(); ++p )
    {
        const CBlendFCurve& curve = m_curves[ present[ p ] ];
        if ( curve.GetKeyCount() != lead.GetKeyCount() || curve.GetCommonInterpolation() != common || CBlendFCurve::INTERPOLATION_EASING == common )
            return false;
        for ( UInt32 k=0; k<curve.GetKeyCount(); ++k )
            if ( fabsf( curve.GetKey( k ).GetFrame() - lead.GetKey( k ).GetFrame() ) > FrameTolerance )
                return false;
        if ( CBlendFCurve::INTERPOLATION_BEZIER == common && !curve.HasThirdTimeHandles() )
            return false;
    }
    if ( lead.GetKeyCount() < 2 )
        interpolation = ASSETCONVERTER::ANIMATIONINTERPOLATION_LINEAR;
    else
    switch ( common )
    {
        case CBlendFCurve::INTERPOLATION_CONSTANT: interpolation = ASSETCONVERTER::ANIMATIONINTERPOLATION_STEP; break;
        case CBlendFCurve::INTERPOLATION_BEZIER: interpolation = ASSETCONVERTER::ANIMATIONINTERPOLATION_CUBICSPLINE; break;
        default: interpolation = ASSETCONVERTER::ANIMATIONINTERPOLATION_LINEAR; break;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

void
CBlendClipBuilder::Convert( EKind kind, const CTransformTarget* target, const Float32* raw, UInt32 width, bool isTangent, Float32* out ) const
{GUCEF_TRACE;

    switch ( kind )
    {
        case KIND_TRANSLATION:
        {
            target->GetPrefix().MapTranslation( raw, out, isTangent );
            return;
        }
        case KIND_SCALE:
        {
            target->GetPrefix().MapScale( raw, out );
            return;
        }
        case KIND_QUATERNION:
        case KIND_EULER:
        case KIND_AXISANGLE:
        {
            Float32 rotation[ 4 ];
            if ( KIND_QUATERNION == kind )
            {
                rotation[ 0 ] = raw[ 1 ]; rotation[ 1 ] = raw[ 2 ]; rotation[ 2 ] = raw[ 3 ]; rotation[ 3 ] = raw[ 0 ];
            }
            else
            {
                const MATH::TFloat32Quaternion q = KIND_EULER == kind ? CBlendObjectReader::EulerToQuaternion( raw, target->GetRotationMode() ) : CBlendObjectReader::AxisAngleToQuaternion( raw + 1, raw[ 0 ] );
                rotation[ 0 ] = q.x; rotation[ 1 ] = q.y; rotation[ 2 ] = q.z; rotation[ 3 ] = q.w;
            }
            target->GetPrefix().MapRotation( rotation, out );
            if ( !isTangent )
            {
                const Float32 length = sqrtf( out[ 0 ] * out[ 0 ] + out[ 1 ] * out[ 1 ] + out[ 2 ] * out[ 2 ] + out[ 3 ] * out[ 3 ] );
                if ( length > 0.0f )
                    for ( UInt32 c=0; c<4; ++c )
                        out[ c ] /= length;
                else
                    out[ 3 ] = 1.0f;
            }
            return;
        }
        default:
        {
            // the weights of morph targets are the values of their curves
            for ( UInt32 c=0; c<width; ++c )
                out[ c ] = raw[ c ];
            return;
        }
    }
}

/*-------------------------------------------------------------------------*/

void
CBlendClipBuilder::EmitChannel( ASSETCONVERTER::CAssetAnimation& out, EKind kind, UInt32 node, const CTransformTarget* target, const GUCEF::vector< Int32 >& curveOfComponent, const GUCEF::vector< Float32 >& base, const CORE::CString::StringVector* names )
{GUCEF_TRACE;

    const UInt32 width = (UInt32) curveOfComponent.size();
    GUCEF::vector< UInt32 > present;
    for ( UInt32 c=0; c<width; ++c )
        if ( curveOfComponent[ c ] >= 0 )
            present.push_back( (UInt32) curveOfComponent[ c ] );
    if ( present.empty() )
        return;

    ASSETCONVERTER::CAssetAnimationChannel channel;
    channel.targetNode = node;
    switch ( kind )
    {
        case KIND_TRANSLATION: channel.path = ASSETCONVERTER::ANIMATIONPATH_TRANSLATION; break;
        case KIND_SCALE: channel.path = ASSETCONVERTER::ANIMATIONPATH_SCALE; break;
        case KIND_WEIGHTS: channel.path = ASSETCONVERTER::ANIMATIONPATH_WEIGHTS; break;
        default: channel.path = ASSETCONVERTER::ANIMATIONPATH_ROTATION; break;
    }
    if ( GUCEF_NULL != names )
        channel.targetNames = *names;
    const UInt32 outWidth = IsRotation( kind ) ? 4 : width;
    GUCEF::vector< Float32 > raw( width ), tangentIn( width ), tangentOut( width ), value( outWidth ), outIn( outWidth ), outOut( outWidth );

    ASSETCONVERTER::TAnimationInterpolation interpolation = ASSETCONVERTER::ANIMATIONINTERPOLATION_LINEAR;
    const bool isKeyable = KIND_EULER != kind && KIND_AXISANGLE != kind;
    GUCEF::vector< Float32 > previous;
    if ( isKeyable && CanKeep( present, interpolation ) )
    {
        const CBlendFCurve& lead = m_curves[ present[ 0 ] ];
        const bool isCubic = ASSETCONVERTER::ANIMATIONINTERPOLATION_CUBICSPLINE == interpolation;
        const Float32 slopeFactor = m_frameRate / m_timeMap.GetScale();
        channel.interpolation = interpolation;
        for ( UInt32 k=0; k<lead.GetKeyCount(); ++k )
        {
            channel.times.push_back( ( m_timeMap.ToTimeline( lead.GetKey( k ).GetFrame() ) - m_first ) / m_frameRate );
            for ( UInt32 c=0; c<width; ++c )
            {
                tangentIn[ c ] = tangentOut[ c ] = 0.0f;
                if ( curveOfComponent[ c ] >= 0 )
                {
                    const CBlendFCurve& curve = m_curves[ (size_t) curveOfComponent[ c ] ];
                    raw[ c ] = curve.GetKey( k ).GetValue();
                    if ( isCubic )
                    {
                        tangentIn[ c ] = curve.GetInSlope( k ) * slopeFactor;
                        tangentOut[ c ] = curve.GetOutSlope( k ) * slopeFactor;
                    }
                }
                else
                    raw[ c ] = base[ c ];
            }
            Convert( kind, target, &raw[ 0 ], width, false, &value[ 0 ] );
            if ( isCubic )
            {
                Convert( kind, target, &tangentIn[ 0 ], width, true, &outIn[ 0 ] );
                Convert( kind, target, &tangentOut[ 0 ], width, true, &outOut[ 0 ] );
            }
            if ( IsRotation( kind ) && !previous.empty() )
            {
                Float32 dot = 0.0f;
                for ( UInt32 c=0; c<4; ++c )
                    dot += previous[ c ] * value[ c ];
                if ( dot < 0.0f )
                    for ( UInt32 c=0; c<4; ++c )
                    {
                        value[ c ] = -value[ c ];
                        outIn[ c ] = -outIn[ c ];
                        outOut[ c ] = -outOut[ c ];
                    }
            }
            previous = value;
            if ( isCubic )
                channel.values.insert( channel.values.end(), outIn.begin(), outIn.end() );
            channel.values.insert( channel.values.end(), value.begin(), value.end() );
            if ( isCubic )
                channel.values.insert( channel.values.end(), outOut.begin(), outOut.end() );
        }
        out.channels.push_back( channel );
        return;
    }

    // sampled: the first and the last key frame, and every whole frame between them
    Float32 first = 0.0f, last = 0.0f;
    for ( size_t p=0; p<present.size(); ++p )
    {
        const Float32 f = m_timeMap.ToTimeline( m_curves[ present[ p ] ].GetFirstFrame() );
        const Float32 l = m_timeMap.ToTimeline( m_curves[ present[ p ] ].GetLastFrame() );
        first = 0 == p || f < first ? f : first;
        last = 0 == p || l > last ? l : last;
    }
    if ( m_timeMap.IsRepeated() )
    {
        first = m_timeMap.GetStart() < first ? m_timeMap.GetStart() : first;
        last = m_timeMap.GetRepeatEnd() > last ? m_timeMap.GetRepeatEnd() : last;
    }
    if ( last - first > MaxSamples )
    {
        m_report.AddWarning( SourceName, m_name, "the animation of " + ( GUCEF_NULL != target ? target->GetSubject() : CORE::CString( "a mesh" ) ) + " spans too many frames to be sampled: it is left out" );
        return;
    }
    GUCEF::vector< Float32 > frames;
    frames.push_back( first );
    for ( Float32 f = floorf( first ) + 1.0f; f < last; f += 1.0f )
        frames.push_back( f );
    if ( last > first )
        frames.push_back( last );

    channel.interpolation = ASSETCONVERTER::ANIMATIONINTERPOLATION_LINEAR;
    for ( size_t f=0; f<frames.size(); ++f )
    {
        const Float32 actionFrame = m_timeMap.ToAction( frames[ f ] );
        for ( UInt32 c=0; c<width; ++c )
            raw[ c ] = curveOfComponent[ c ] >= 0 ? m_curves[ (size_t) curveOfComponent[ c ] ].Evaluate( actionFrame ) : base[ c ];
        Convert( kind, target, &raw[ 0 ], width, false, &value[ 0 ] );
        if ( IsRotation( kind ) && !previous.empty() )
        {
            Float32 dot = 0.0f;
            for ( UInt32 c=0; c<4; ++c )
                dot += previous[ c ] * value[ c ];
            if ( dot < 0.0f )
                for ( UInt32 c=0; c<4; ++c )
                    value[ c ] = -value[ c ];
        }
        previous = value;
        channel.times.push_back( ( frames[ f ] - m_first ) / m_frameRate );
        channel.values.insert( channel.values.end(), value.begin(), value.end() );
    }
    m_isSampled = true;
    out.channels.push_back( channel );
}

/*-------------------------------------------------------------------------*/

void
CBlendClipBuilder::EmitProperty( ASSETCONVERTER::CAssetAnimation& out, const CTransformTarget& target, EProperty property, EKind kind )
{GUCEF_TRACE;

    const UInt32 width = GetComponentCount( property );
    GUCEF::vector< Int32 > curves;
    GUCEF::vector< Float32 > base;
    for ( UInt32 c=0; c<width; ++c )
    {
        curves.push_back( target.GetCurve( property, c ) );
        base.push_back( target.GetBase( property, c ) );
        MarkUsed( curves.back() );
    }
    EmitChannel( out, kind, target.GetNode(), &target, curves, base, GUCEF_NULL );
}

/*-------------------------------------------------------------------------*/

bool
CBlendClipBuilder::Finish( ASSETCONVERTER::CAssetAnimation& out )
{GUCEF_TRACE;

    // the rotation property that the mode of the target uses; the curves of the other rotation properties do nothing in Blender
    GUCEF::vector< Int32 > ignored( m_transformTargets.size(), 0 );
    for ( size_t t=0; t<m_transformTargets.size(); ++t )
    {
        const CTransformTarget& target = m_transformTargets[ t ];
        const EProperty used = target.GetRotationMode() > 0 ? PROPERTY_EULER : ( target.GetRotationMode() < 0 ? PROPERTY_AXISANGLE : PROPERTY_QUATERNION );
        for ( UInt32 p=0; p<PROPERTY_COUNT; ++p )
        {
            const bool isRotationProperty = PROPERTY_EULER == p || PROPERTY_QUATERNION == p || PROPERTY_AXISANGLE == p;
            if ( isRotationProperty && (UInt32) used != p && target.HasCurves( (EProperty) p ) )
                ++ignored[ t ];
        }
    }

    // the frames that the curves that are exported span
    bool hasFrames = false;
    GUCEF::vector< Int32 > exported;
    for ( size_t t=0; t<m_transformTargets.size(); ++t )
    {
        const CTransformTarget& target = m_transformTargets[ t ];
        const EProperty rotation = target.GetRotationMode() > 0 ? PROPERTY_EULER : ( target.GetRotationMode() < 0 ? PROPERTY_AXISANGLE : PROPERTY_QUATERNION );
        const EProperty properties[ 3 ] = { PROPERTY_LOCATION, rotation, PROPERTY_SCALE };
        for ( UInt32 p=0; p<3; ++p )
            for ( UInt32 c=0; c<GetComponentCount( properties[ p ] ); ++c )
                if ( target.GetCurve( properties[ p ], c ) >= 0 )
                    exported.push_back( target.GetCurve( properties[ p ], c ) );
    }
    for ( size_t w=0; w<m_weightsTargets.size(); ++w )
        for ( UInt32 c=0; c<m_weightsTargets[ w ].GetCount(); ++c )
            exported.push_back( m_weightsTargets[ w ].GetCurve( c ) );
    for ( size_t e=0; e<exported.size(); ++e )
    {
        const CBlendFCurve& curve = m_curves[ (size_t) exported[ e ] ];
        const Float32 f = m_timeMap.ToTimeline( curve.GetFirstFrame() );
        const Float32 l = m_timeMap.ToTimeline( curve.GetLastFrame() );
        m_first = !hasFrames || f < m_first ? f : m_first;
        m_last = !hasFrames || l > m_last ? l : m_last;
        hasFrames = true;
    }
    if ( !hasFrames )
        return false;
    if ( m_timeMap.IsRepeated() )
    {
        m_first = m_timeMap.GetStart() < m_first ? m_timeMap.GetStart() : m_first;
        m_last = m_timeMap.GetRepeatEnd() > m_last ? m_timeMap.GetRepeatEnd() : m_last;
    }

    out.name = m_name;
    out.frameRate = m_frameRate;
    out.firstFrame = m_first;
    out.lastFrame = m_last;
    m_isSampled = false;

    for ( size_t t=0; t<m_transformTargets.size(); ++t )
    {
        const CTransformTarget& target = m_transformTargets[ t ];
        EmitProperty( out, target, PROPERTY_LOCATION, KIND_TRANSLATION );
        if ( target.GetRotationMode() > 0 )
            EmitProperty( out, target, PROPERTY_EULER, KIND_EULER );
        else
        if ( target.GetRotationMode() < 0 )
            EmitProperty( out, target, PROPERTY_AXISANGLE, KIND_AXISANGLE );
        else
            EmitProperty( out, target, PROPERTY_QUATERNION, KIND_QUATERNION );
        EmitProperty( out, target, PROPERTY_SCALE, KIND_SCALE );
        if ( ignored[ t ] > 0 )
            m_report.AddSkipped( SourceName, m_name, "the rotation curves of " + target.GetSubject() + " that are not of its rotation mode are not used, as in Blender" );
    }
    for ( size_t w=0; w<m_weightsTargets.size(); ++w )
    {
        const CWeightsTarget& target = m_weightsTargets[ w ];
        GUCEF::vector< Int32 > curves;
        GUCEF::vector< Float32 > base;
        CORE::CString::StringVector names;
        for ( UInt32 c=0; c<target.GetCount(); ++c )
        {
            curves.push_back( target.GetCurve( c ) );
            base.push_back( 0.0f );
            names.push_back( target.GetName( c ) );
            MarkUsed( target.GetCurve( c ) );
        }
        EmitChannel( out, KIND_WEIGHTS, target.GetNode(), GUCEF_NULL, curves, base, &names );
    }
    out.sampled = m_isSampled;

    // what the curves have that glTF cannot say
    UInt32 offsetOrMirror = 0, oneSided = 0, linearExtrapolation = 0, easing = 0;
    bool isRepeating = false;
    for ( size_t c=0; c<m_curves.size(); ++c )
    {
        if ( 0 == m_used[ c ] )
            continue;
        const CBlendFCurve& curve = m_curves[ c ];
        if ( curve.IsRepeating() )
            isRepeating = true;
        else
        if ( CBlendFCurve::CYCLE_NONE != curve.GetCycleBefore() || CBlendFCurve::CYCLE_NONE != curve.GetCycleAfter() )
            ++oneSided;
        if ( CBlendFCurve::CYCLE_REPEAT_OFFSET == curve.GetCycleBefore() || CBlendFCurve::CYCLE_REPEAT_OFFSET == curve.GetCycleAfter() ||
             CBlendFCurve::CYCLE_MIRROR == curve.GetCycleBefore() || CBlendFCurve::CYCLE_MIRROR == curve.GetCycleAfter() )
            ++offsetOrMirror;
        if ( curve.IsLinearExtrapolated() && !curve.IsRepeating() )
            ++linearExtrapolation;
        for ( UInt32 k=0; k<curve.GetKeyCount(); ++k )
            if ( CBlendFCurve::INTERPOLATION_EASING == curve.GetKey( k ).GetInterpolation() )
            {
                ++easing;
                break;
            }
    }
    out.loop = isRepeating;
    if ( offsetOrMirror > 0 )
        m_report.AddApproximation( SourceName, m_name, CORE::UInt32ToString( offsetOrMirror ) + " curve(s) have a Cycles modifier that offsets or mirrors the repetition: it is exported as a plain repetition" );
    if ( oneSided > 0 )
        m_report.AddApproximation( SourceName, m_name, CORE::UInt32ToString( oneSided ) + " curve(s) repeat in one direction only: the clip is not looped" );
    if ( linearExtrapolation > 0 )
        m_report.AddApproximation( SourceName, m_name, CORE::UInt32ToString( linearExtrapolation ) + " curve(s) continue as a straight line after their last key: the last value is held" );
    if ( easing > 0 )
        m_report.AddApproximation( SourceName, m_name, CORE::UInt32ToString( easing ) + " curve(s) use an easing mode (sine, quad, back, bounce ...): it is exported as linear" );
    return !out.channels.empty();
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                   //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace BLEND */
}; /* namespace ASSETPLUGIN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
