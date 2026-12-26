/*
 *  assetpluginUNITY: the reader of Unity animation clips (.anim)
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

#ifndef GUCEF_MATH_QUATERNIONS_H
#include "gucefMATH_quaternions.h"
#define GUCEF_MATH_QUATERNIONS_H
#endif /* GUCEF_MATH_QUATERNIONS_H ? */

#ifndef ASSETCONVERTERLIB_CVFSPATHS_H
#include "AssetConverterLib_CVfsPaths.h"
#define ASSETCONVERTERLIB_CVFSPATHS_H
#endif /* ASSETCONVERTERLIB_CVFSPATHS_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNITY_CUNITYCLIPANIMATION_H
#include "assetpluginUNITY_CUnityClipAnimation.h"
#define GUCEF_ASSETPLUGIN_UNITY_CUNITYCLIPANIMATION_H
#endif /* GUCEF_ASSETPLUGIN_UNITY_CUNITYCLIPANIMATION_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNITY_CUNITYYAMLREADER_H
#include "assetpluginUNITY_CUnityYamlReader.h"
#define GUCEF_ASSETPLUGIN_UNITY_CUNITYYAMLREADER_H
#endif /* GUCEF_ASSETPLUGIN_UNITY_CUNITYYAMLREADER_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNITY_CUNITYHUMANOIDFACTS_H
#include "assetpluginUNITY_CUnityHumanoidFacts.h"
#define GUCEF_ASSETPLUGIN_UNITY_CUNITYHUMANOIDFACTS_H
#endif /* GUCEF_ASSETPLUGIN_UNITY_CUNITYHUMANOIDFACTS_H ? */

#include "assetpluginUNITY_CUnityAnimationClipReader.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETPLUGIN {
namespace UNITY {

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

inline bool IsFiniteValue( Float32 value )
{
    return value == value && value < 1e30f && value > -1e30f;
}

/** Unity's Euler angles in degrees, applied Z, then X, then Y */
MATH::TFloat32Quaternion
EulerToQuaternion( Float32 x, Float32 y, Float32 z )
{
    return MATH::TFloat32EulerAngles( MATH::TFloat32Radian( MATH::Degrees( y ) ), MATH::TFloat32Radian( MATH::Degrees( x ) ),
                                      MATH::TFloat32Radian( MATH::Degrees( z ) ), MATH::EULERORDER_YXZ, MATH::EULERFRAME_INTRINSIC ).ToQuaternion().Normalized();
}

/** The blend shape curves of the SkinnedMeshRenderer at one path of a clip, in the order they are first seen */
struct SBlendShapeGroup
{
    UInt32 node;
    CORE::CString::StringVector names;
};

/** A property of the Transform that float curves animate component by component */
struct SFloatGroup
{
    UInt32 node;
    CORE::CString property;     /**< "position", "rotation", "scale", "euler" */
    GUCEF::vector< Float32 > defaults;
    bool has[ 4 ];
};

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CUnityAnimationClipReader::CUnityAnimationClipReader( CUnityProject& project )
    : m_project( project )
    , m_nodes()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CUnityAnimationClipReader::ReadKeys( const CORE::CDataNode* curve, UInt32 components, TKeyVector& keys )
{GUCEF_TRACE;

    keys.clear();
    if ( GUCEF_NULL == curve )
        return;
    CUnityYamlReader::TNodeList items;
    CUnityYamlReader::GetItems( curve->FindChild( "m_Curve" ), items );
    static const char* const names = "xyzw";
    for ( size_t i=0; i<items.size(); ++i )
    {
        const CORE::CDataNode& item = *items[ i ];
        SKey key;
        key.time = CUnityYamlReader::GetFloat( item, "time", 0.0f );
        for ( UInt32 c=0; c<4; ++c )
            key.value[ c ] = key.inSlope[ c ] = key.outSlope[ c ] = 0.0f;
        if ( 1 == components )
        {
            key.value[ 0 ] = CUnityYamlReader::GetFloat( item, "value", 0.0f );
            key.inSlope[ 0 ] = CUnityYamlReader::GetFloat( item, "inSlope", 0.0f );
            key.outSlope[ 0 ] = CUnityYamlReader::GetFloat( item, "outSlope", 0.0f );
        }
        else
        {
            char component[ 5 ] = { 0, 0, 0, 0, 0 };
            for ( UInt32 c=0; c<components; ++c )
                component[ c ] = names[ c ];
            CUnityYamlReader::GetComponents( item, "value", component, key.value );
            CUnityYamlReader::GetComponents( item, "inSlope", component, key.inSlope );
            CUnityYamlReader::GetComponents( item, "outSlope", component, key.outSlope );
        }
        key.weighted = 0 != CUnityYamlReader::GetInt32( item, "weightedMode", 0 );
        keys.push_back( key );
    }
}

/*-------------------------------------------------------------------------*/

Float32
CUnityAnimationClipReader::Evaluate( const TKeyVector& keys, UInt32 component, Float32 time )
{GUCEF_TRACE;

    if ( keys.empty() )
        return 0.0f;
    if ( time <= keys[ 0 ].time )
        return keys[ 0 ].value[ component ];
    if ( time >= keys.back().time )
        return keys.back().value[ component ];
    size_t k = 0;
    while ( k + 1 < keys.size() && keys[ k + 1 ].time <= time )
        ++k;
    const SKey& a = keys[ k ];
    const SKey& b = keys[ k + 1 ];
    const Float32 span = b.time - a.time;
    if ( span <= 0.0f || !IsFiniteValue( a.outSlope[ component ] ) || !IsFiniteValue( b.inSlope[ component ] ) )
        return a.value[ component ];
    const Float32 s = ( time - a.time ) / span;
    const Float32 s2 = s * s;
    const Float32 s3 = s2 * s;
    return ( 2.0f * s3 - 3.0f * s2 + 1.0f ) * a.value[ component ] + ( s3 - 2.0f * s2 + s ) * span * a.outSlope[ component ] +
           ( -2.0f * s3 + 3.0f * s2 ) * b.value[ component ] + ( s3 - s2 ) * span * b.inSlope[ component ];
}

/*-------------------------------------------------------------------------*/

UInt32
CUnityAnimationClipReader::GetNode( UInt32 rootNode, const CORE::CString& path )
{GUCEF_TRACE;

    if ( path.IsNULLOrEmpty() )
        return rootNode;
    GUCEF::map< CORE::CString, UInt32 >::const_iterator known = m_nodes.find( path );
    if ( known != m_nodes.end() )
        return (*known).second;
    const Int32 slash = path.HasChar( '/', false );
    const UInt32 parent = slash > 0 ? GetNode( rootNode, path.SubstrFromRange( 0, (UInt32) slash ) ) : rootNode;
    const CORE::CString name = slash >= 0 ? path.SubstrFromRange( (UInt32) slash + 1, path.Length() ) : path;
    const UInt32 node = m_project.GetScene().AddNode( name, (Int32) parent );
    m_nodes[ path ] = node;
    return node;
}

/*-------------------------------------------------------------------------*/

void
CUnityAnimationClipReader::AddWeightsChannel( UInt32 node, const CORE::CString::StringVector& names, const GUCEF::vector< TKeyVector >& curves, Float32 sampleRate,
                                              const CORE::CString& subject, ASSETCONVERTER::CAssetAnimation& animation )
{GUCEF_TRACE;

    bool weighted = false;
    bool anyInfinite = false;
    bool allInfinite = true;
    GUCEF::set< Float32 > keyTimes;
    Float32 first = 1e30f, last = -1e30f;
    for ( size_t c=0; c<curves.size(); ++c )
    {
        const TKeyVector& keys = curves[ c ];
        for ( size_t k=0; k<keys.size(); ++k )
        {
            weighted = weighted || keys[ k ].weighted;
            anyInfinite = anyInfinite || !IsFiniteValue( keys[ k ].outSlope[ 0 ] );
            allInfinite = allInfinite && !IsFiniteValue( keys[ k ].outSlope[ 0 ] );
            keyTimes.insert( keys[ k ].time );
        }
        if ( !keys.empty() )
        {
            if ( keys[ 0 ].time < first ) first = keys[ 0 ].time;
            if ( keys.back().time > last ) last = keys.back().time;
        }
    }
    if ( keyTimes.empty() )
        return;

    ASSETCONVERTER::CAssetAnimationChannel channel;
    channel.targetNode = node;
    channel.path = ASSETCONVERTER::ANIMATIONPATH_WEIGHTS;
    channel.targetNames = names;
    GUCEF::vector< Float32 > times;
    if ( weighted || ( anyInfinite && !allInfinite ) )
    {
        // sampled at the rate of the clip
        channel.interpolation = ASSETCONVERTER::ANIMATIONINTERPOLATION_LINEAR;
        const Float32 step = 1.0f / ( sampleRate > 0.0f ? sampleRate : 60.0f );
        for ( Float32 t = first; ; t += step )
        {
            times.push_back( t > last ? last : t );
            if ( t >= last )
                break;
        }
        animation.sampled = true;
        m_project.Approximate( subject, "blend shape curves with weighted or mixed tangents are sampled at the rate of the clip" );
    }
    else
    {
        // the union of the key times; steps stay steps, other curves are linear between those times
        channel.interpolation = anyInfinite ? ASSETCONVERTER::ANIMATIONINTERPOLATION_STEP : ASSETCONVERTER::ANIMATIONINTERPOLATION_LINEAR;
        times.assign( keyTimes.begin(), keyTimes.end() );
    }
    for ( size_t t=0; t<times.size(); ++t )
    {
        channel.times.push_back( times[ t ] );
        for ( size_t c=0; c<curves.size(); ++c )
            channel.values.push_back( Evaluate( curves[ c ], 0, times[ t ] ) / 100.0f );
    }
    animation.channels.push_back( channel );
}

/*-------------------------------------------------------------------------*/

void
CUnityAnimationClipReader::AddVectorChannel( const TKeyVector& keys, UInt32 node, ASSETCONVERTER::TAnimationPath path, UInt32 components, Float32 sampleRate,
                                             const CORE::CString& subject, ASSETCONVERTER::CAssetAnimation& animation )
{GUCEF_TRACE;

    if ( keys.empty() )
        return;
    bool weighted = false;
    bool allFinite = true;
    bool allInfinite = true;
    for ( size_t k=0; k<keys.size(); ++k )
    {
        weighted = weighted || keys[ k ].weighted;
        for ( UInt32 c=0; c<components; ++c )
        {
            const bool finite = IsFiniteValue( keys[ k ].inSlope[ c ] ) && IsFiniteValue( keys[ k ].outSlope[ c ] );
            allFinite = allFinite && finite;
            allInfinite = allInfinite && !IsFiniteValue( keys[ k ].outSlope[ c ] );
        }
    }

    ASSETCONVERTER::CAssetAnimationChannel channel;
    channel.targetNode = node;
    channel.path = path;
    if ( !weighted && ( allFinite || allInfinite ) )
    {
        // exactly: a cubic spline with Unity's slopes as tangents, or steps
        channel.interpolation = allFinite ? ASSETCONVERTER::ANIMATIONINTERPOLATION_CUBICSPLINE : ASSETCONVERTER::ANIMATIONINTERPOLATION_STEP;
        for ( size_t k=0; k<keys.size(); ++k )
        {
            if ( !channel.times.empty() && keys[ k ].time <= channel.times.back() )
                continue;
            channel.times.push_back( keys[ k ].time );
            if ( allFinite )
                for ( UInt32 c=0; c<components; ++c )
                    channel.values.push_back( keys[ k ].inSlope[ c ] );
            for ( UInt32 c=0; c<components; ++c )
                channel.values.push_back( keys[ k ].value[ c ] );
            if ( allFinite )
                for ( UInt32 c=0; c<components; ++c )
                    channel.values.push_back( keys[ k ].outSlope[ c ] );
        }
    }
    else
    {
        // sampled at the rate of the clip
        channel.interpolation = ASSETCONVERTER::ANIMATIONINTERPOLATION_LINEAR;
        const Float32 step = 1.0f / ( sampleRate > 0.0f ? sampleRate : 60.0f );
        const Float32 first = keys[ 0 ].time;
        const Float32 last = keys.back().time;
        for ( Float32 t = first; ; t += step )
        {
            const Float32 time = t > last ? last : t;
            channel.times.push_back( time );
            GUCEF::vector< Float32 > value( components, 0.0f );
            for ( UInt32 c=0; c<components; ++c )
                value[ c ] = Evaluate( keys, c, time );
            if ( ASSETCONVERTER::ANIMATIONPATH_ROTATION == path && 4 == components )
            {
                // a sampled rotation stays a unit quaternion
                const MATH::TFloat32Quaternion rotation = MATH::TFloat32Quaternion::FromXYZW( value[ 0 ], value[ 1 ], value[ 2 ], value[ 3 ] ).Normalized();
                value[ 0 ] = rotation.x; value[ 1 ] = rotation.y; value[ 2 ] = rotation.z; value[ 3 ] = rotation.w;
            }
            channel.values.insert( channel.values.end(), value.begin(), value.end() );
            if ( time >= last )
                break;
        }
        animation.sampled = true;
        m_project.Approximate( subject, CORE::CString( "a " ) + ASSETCONVERTER::ToString( path ) + " curve with weighted or mixed tangents is sampled at the rate of the clip" );
    }
    animation.channels.push_back( channel );
}

/*-------------------------------------------------------------------------*/

bool
CUnityAnimationClipReader::ReadClip( const CORE::CDataNode& clipObject, const CORE::CString& subject, UInt32 rootNode, ASSETCONVERTER::CAssetAnimation& animation )
{GUCEF_TRACE;

    animation = ASSETCONVERTER::CAssetAnimation();
    animation.name = CUnityYamlReader::GetString( clipObject, "m_Name" );
    animation.sourceTake = animation.name;
    animation.sampled = false;
    const Float32 sampleRate = CUnityYamlReader::GetFloat( clipObject, "m_SampleRate", 60.0f );
    animation.frameRate = sampleRate;
    const CORE::CDataNode* settings = clipObject.FindChild( "m_AnimationClipSettings" );
    if ( GUCEF_NULL != settings )
    {
        animation.loop = CUnityYamlReader::GetBool( *settings, "m_LoopTime", false );
        animation.firstFrame = CUnityYamlReader::GetFloat( *settings, "m_StartTime", 0.0f ) * sampleRate;
        animation.lastFrame = CUnityYamlReader::GetFloat( *settings, "m_StopTime", 0.0f ) * sampleRate;
    }

    // the animation events: m_Events holds the time in seconds
    const UInt32 eventsLeftOut = CUnityClipAnimation::ReadEvents( clipObject.FindChild( "m_Events" ), animation.events );
    if ( eventsLeftOut > 0 )
        m_project.Warn( subject, CORE::UInt32ToString( eventsLeftOut ) + " animation event(s) have no function name and are left out" );

    CUnityYamlReader::TNodeList compressed;
    CUnityYamlReader::GetItems( clipObject.FindChild( "m_CompressedRotationCurves" ), compressed );
    if ( !compressed.empty() )
        m_project.Skip( subject, CORE::UInt32ToString( (UInt32) compressed.size() ) + " compressed rotation curve(s) are not decoded" );

    // the vector curves
    struct SVectorList { const char* key; ASSETCONVERTER::TAnimationPath path; UInt32 components; };
    static const SVectorList lists[] = { { "m_PositionCurves", ASSETCONVERTER::ANIMATIONPATH_TRANSLATION, 3 },
                                         { "m_RotationCurves", ASSETCONVERTER::ANIMATIONPATH_ROTATION, 4 },
                                         { "m_ScaleCurves", ASSETCONVERTER::ANIMATIONPATH_SCALE, 3 } };
    for ( UInt32 l=0; l<3; ++l )
    {
        CUnityYamlReader::TNodeList curves;
        CUnityYamlReader::GetItems( clipObject.FindChild( lists[ l ].key ), curves );
        for ( size_t c=0; c<curves.size(); ++c )
        {
            TKeyVector keys;
            ReadKeys( curves[ c ]->FindChild( "curve" ), lists[ l ].components, keys );
            const UInt32 node = GetNode( rootNode, CUnityYamlReader::GetString( *curves[ c ], "path" ) );
            AddVectorChannel( keys, node, lists[ l ].path, lists[ l ].components, sampleRate, subject, animation );
        }
    }

    // Euler curves and the float curves of the Transform, combined per property and sampled
    typedef GUCEF::map< CORE::CString, SFloatGroup > TGroupMap;
    typedef GUCEF::map< CORE::CString, GUCEF::vector< TKeyVector > > TGroupKeyMap;
    TGroupMap groups;
    TGroupKeyMap groupKeys;
    CUnityYamlReader::TNodeList curves;
    CUnityYamlReader::GetItems( clipObject.FindChild( "m_EulerCurves" ), curves );
    for ( size_t c=0; c<curves.size(); ++c )
    {
        TKeyVector keys;
        ReadKeys( curves[ c ]->FindChild( "curve" ), 3, keys );
        const CORE::CString path = CUnityYamlReader::GetString( *curves[ c ], "path" );
        SFloatGroup& group = groups[ path + "|euler" ];
        group.node = GetNode( rootNode, path );
        group.property = "euler";
        group.defaults.assign( 3, 0.0f );
        GUCEF::vector< TKeyVector >& perComponent = groupKeys[ path + "|euler" ];
        perComponent.assign( 3, TKeyVector() );
        for ( UInt32 a=0; a<3; ++a )
        {
            group.has[ a ] = true;
            for ( size_t k=0; k<keys.size(); ++k )
            {
                SKey single = keys[ k ];
                single.value[ 0 ] = keys[ k ].value[ a ];
                single.inSlope[ 0 ] = keys[ k ].inSlope[ a ];
                single.outSlope[ 0 ] = keys[ k ].outSlope[ a ];
                perComponent[ a ].push_back( single );
            }
        }
        group.has[ 3 ] = false;
    }
    CUnityYamlReader::GetItems( clipObject.FindChild( "m_FloatCurves" ), curves );
    CUnityYamlReader::TNodeList humanoid;
    CORE::CString::StringSet others;
    GUCEF::vector< SBlendShapeGroup > shapeGroups;
    GUCEF::vector< GUCEF::vector< TKeyVector > > shapeKeys;
    for ( size_t c=0; c<curves.size(); ++c )
    {
        const CORE::CDataNode& curve = *curves[ c ];
        const Int32 classId = CUnityYamlReader::GetInt32( curve, "classID", 0 );
        const CORE::CString attribute = CUnityYamlReader::GetString( curve, "attribute" );
        const CORE::CString path = CUnityYamlReader::GetString( curve, "path" );
        if ( 95 == classId )
        {
            // a muscle, the body position and rotation or an IK goal of the Animator: kept as a curve of the clip
            humanoid.push_back( curves[ c ] );
            continue;
        }
        if ( 137 == classId && attribute.Length() > 11 && attribute.SubstrFromRange( 0, 11 ) == "blendShape." )
        {
            // the weight of a blend shape of a SkinnedMeshRenderer, in percent: one weights channel per path
            size_t g = 0;
            const UInt32 shapeNode = GetNode( rootNode, path );
            while ( g < shapeGroups.size() && shapeGroups[ g ].node != shapeNode )
                ++g;
            if ( g == shapeGroups.size() )
            {
                SBlendShapeGroup fresh;
                fresh.node = shapeNode;
                shapeGroups.push_back( fresh );
                shapeKeys.push_back( GUCEF::vector< TKeyVector >() );
            }
            shapeGroups[ g ].names.push_back( attribute.SubstrFromRange( 11, attribute.Length() ) );
            shapeKeys[ g ].push_back( TKeyVector() );
            ReadKeys( curve.FindChild( "curve" ), 1, shapeKeys[ g ].back() );
            continue;
        }
        const Int32 dot = attribute.HasChar( '.', false );
        const CORE::CString property = dot > 0 ? attribute.SubstrFromRange( 0, (UInt32) dot ) : attribute;
        const CORE::CString component = dot > 0 ? attribute.SubstrFromRange( (UInt32) dot + 1, attribute.Length() ) : CORE::CString::Empty;
        CORE::CString kind;
        if ( "m_LocalPosition" == property ) kind = "position";
        else if ( "m_LocalScale" == property ) kind = "scale";
        else if ( "m_LocalRotation" == property ) kind = "rotation";
        else if ( "localEulerAnglesRaw" == property || "localEulerAngles" == property || "m_LocalEulerAngles" == property || "localEulerAnglesBaked" == property ) kind = "euler";
        Int32 index = -1;
        if ( "x" == component ) index = 0; else if ( "y" == component ) index = 1; else if ( "z" == component ) index = 2; else if ( "w" == component ) index = 3;
        if ( 4 != classId || kind.IsNULLOrEmpty() || index < 0 || ( 3 == index && "rotation" != kind ) )
        {
            others.insert( attribute + " (class " + CORE::Int32ToString( classId ) + ")" );
            continue;
        }
        const CORE::CString key = path + "|" + kind;
        SFloatGroup& group = groups[ key ];
        GUCEF::vector< TKeyVector >& perComponent = groupKeys[ key ];
        if ( perComponent.empty() )
        {
            group.node = GetNode( rootNode, path );
            group.property = kind;
            const UInt32 components = "rotation" == kind ? 4 : 3;
            group.defaults.assign( components, "scale" == kind ? 1.0f : 0.0f );
            if ( "rotation" == kind )
                group.defaults[ 3 ] = 1.0f;
            perComponent.assign( components, TKeyVector() );
            for ( UInt32 a=0; a<4; ++a )
                group.has[ a ] = false;
        }
        ReadKeys( curve.FindChild( "curve" ), 1, perComponent[ index ] );
        group.has[ index ] = true;
    }
    CORE::CDataNode* humanoidClip = GUCEF_NULL;
    if ( !humanoid.empty() )
    {
        // the muscle space curves go to the rig facts with their Hermite keys; the clip import decodes them
        humanoidClip = CUnityHumanoidFacts::AddClip( m_project.GetScene(), animation.name );
        humanoidClip->SetAttribute( "sampleRate", sampleRate );
        humanoidClip->SetAttribute( "loop", animation.loop );
        humanoidClip->SetAttribute( "start", sampleRate > 0.0f ? animation.firstFrame / sampleRate : 0.0f );
        humanoidClip->SetAttribute( "stop", sampleRate > 0.0f ? animation.lastFrame / sampleRate : 0.0f );
        UInt32 written = 0;
        bool weightedAny = false;
        for ( size_t h=0; h<humanoid.size(); ++h )
        {
            TKeyVector keys;
            ReadKeys( humanoid[ h ]->FindChild( "curve" ), 1, keys );
            CUnityHumanoidFacts::TFloatVector times, values, inSlopes, outSlopes;
            bool weighted = false;
            for ( size_t k=0; k<keys.size(); ++k )
            {
                if ( !times.empty() && keys[ k ].time <= times.back() )
                    continue;
                times.push_back( keys[ k ].time );
                values.push_back( keys[ k ].value[ 0 ] );
                inSlopes.push_back( keys[ k ].inSlope[ 0 ] );
                outSlopes.push_back( keys[ k ].outSlope[ 0 ] );
                weighted = weighted || keys[ k ].weighted;
            }
            if ( CUnityHumanoidFacts::AddCurve( *humanoidClip, CUnityYamlReader::GetString( *humanoid[ h ], "attribute" ), times, values, inSlopes, outSlopes, weighted ) )
                ++written;
            weightedAny = weightedAny || weighted;
        }
        m_project.Info( subject, CORE::UInt32ToString( written ) + " humanoid muscle curve(s) are kept in the rig facts for the clip import (muscle space)" );
        if ( weightedAny )
            m_project.Approximate( subject, "humanoid muscle curves with weighted tangents are kept with their slopes only" );
    }
    if ( !others.empty() )
    {
        CORE::CString list;
        for ( CORE::CString::StringSet::const_iterator o = others.begin(); o != others.end(); ++o )
            list += ( list.IsNULLOrEmpty() ? "" : ", " ) + (*o);
        m_project.Skip( subject, "curves of properties other than the transform are not converted: " + list );
    }
    for ( size_t g=0; g<shapeGroups.size(); ++g )
        AddWeightsChannel( shapeGroups[ g ].node, shapeGroups[ g ].names, shapeKeys[ g ], sampleRate, subject, animation );
    for ( TGroupMap::const_iterator g = groups.begin(); g != groups.end(); ++g )
    {
        const SFloatGroup& group = (*g).second;
        const GUCEF::vector< TKeyVector >& perComponent = groupKeys[ (*g).first ];
        Float32 first = 1e30f, last = -1e30f;
        for ( size_t a=0; a<perComponent.size(); ++a )
        {
            if ( perComponent[ a ].empty() )
                continue;
            if ( perComponent[ a ][ 0 ].time < first ) first = perComponent[ a ][ 0 ].time;
            if ( perComponent[ a ].back().time > last ) last = perComponent[ a ].back().time;
        }
        if ( first > last )
            continue;
        bool missing = false;
        for ( size_t a=0; a<perComponent.size(); ++a )
            missing = missing || !group.has[ a ];
        if ( missing )
            m_project.Approximate( subject, "the " + group.property + " of " + m_project.GetScene().m_nodes[ group.node ].name + " is animated in some components only: the others are taken as their defaults" );

        ASSETCONVERTER::CAssetAnimationChannel channel;
        channel.targetNode = group.node;
        channel.path = "position" == group.property ? ASSETCONVERTER::ANIMATIONPATH_TRANSLATION : ( "scale" == group.property ? ASSETCONVERTER::ANIMATIONPATH_SCALE : ASSETCONVERTER::ANIMATIONPATH_ROTATION );
        channel.interpolation = ASSETCONVERTER::ANIMATIONINTERPOLATION_LINEAR;
        const Float32 step = 1.0f / ( sampleRate > 0.0f ? sampleRate : 60.0f );
        for ( Float32 t = first; ; t += step )
        {
            const Float32 time = t > last ? last : t;
            GUCEF::vector< Float32 > value( perComponent.size(), 0.0f );
            for ( size_t a=0; a<perComponent.size(); ++a )
                value[ a ] = group.has[ a ] ? Evaluate( perComponent[ a ], 0, time ) : group.defaults[ a ];
            channel.times.push_back( time );
            if ( "euler" == group.property )
            {
                const MATH::TFloat32Quaternion q = EulerToQuaternion( value[ 0 ], value[ 1 ], value[ 2 ] );
                channel.values.push_back( q.x );
                channel.values.push_back( q.y );
                channel.values.push_back( q.z );
                channel.values.push_back( q.w );
            }
            else
            if ( "rotation" == group.property )
            {
                const MATH::TFloat32Quaternion q = MATH::TFloat32Quaternion::FromXYZW( value[ 0 ], value[ 1 ], value[ 2 ], value[ 3 ] ).Normalized();
                channel.values.push_back( q.x );
                channel.values.push_back( q.y );
                channel.values.push_back( q.z );
                channel.values.push_back( q.w );
            }
            else
            {
                channel.values.insert( channel.values.end(), value.begin(), value.end() );
            }
            if ( time >= last )
                break;
        }
        animation.channels.push_back( channel );
        animation.sampled = true;
        m_project.Approximate( subject, "the " + group.property + " curves of " + m_project.GetScene().m_nodes[ group.node ].name + " are sampled at the rate of the clip" );
    }

    if ( animation.lastFrame <= animation.firstFrame )
        animation.lastFrame = animation.firstFrame + animation.GetDuration() * sampleRate;
    if ( animation.channels.empty() )
    {
        // a clip of muscle curves only is read: its curves are in the rig facts
        if ( GUCEF_NULL != humanoidClip )
            return true;
        m_project.Warn( subject, "the clip animates no transform" );
        return false;
    }
    if ( GUCEF_NULL != humanoidClip )
        humanoidClip->SetAttribute( "animation", animation.name );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CUnityAnimationClipReader::ReadAsset( const CORE::CString& vfsPath )
{GUCEF_TRACE;

    const CUnityYamlFile* file = m_project.GetYaml( vfsPath );
    if ( GUCEF_NULL == file )
        return false;
    const CUnityYamlDocument* document = file->FindFirstOfClass( 74 );
    if ( GUCEF_NULL == document )
    {
        m_project.Warn( m_project.Describe( vfsPath ), "the file holds no AnimationClip" );
        return false;
    }
    ASSETCONVERTER::CAssetScene& scene = m_project.GetScene();
    const UInt32 root = scene.AddNode( "Root", -1 );
    ASSETCONVERTER::CAssetAnimation animation;
    if ( !ReadClip( document->body, m_project.Describe( vfsPath ), root, animation ) )
        return false;
    if ( animation.name.IsNULLOrEmpty() )
        animation.name = ASSETCONVERTER::CVfsPaths::StemOf( vfsPath );
    // a clip of muscle curves only has no animation of transforms
    if ( !animation.channels.empty() )
        scene.m_animations.push_back( animation );
    return true;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace UNITY */
}; /* namespace ASSETPLUGIN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
