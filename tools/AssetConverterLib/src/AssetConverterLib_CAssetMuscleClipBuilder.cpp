/*
 *  AssetConverterLib: the muscle space clips of a scene as role space clips of gucefANIMATION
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

#ifndef GUCEF_ANIMATION_CANIMATIONCLIP_H
#include "gucefANIMATION_CAnimationClip.h"
#define GUCEF_ANIMATION_CANIMATIONCLIP_H
#endif /* GUCEF_ANIMATION_CANIMATIONCLIP_H ? */

#ifndef GUCEF_ANIMATION_CRIGPROFILE_H
#include "gucefANIMATION_CRigProfile.h"
#define GUCEF_ANIMATION_CRIGPROFILE_H
#endif /* GUCEF_ANIMATION_CRIGPROFILE_H ? */

#include "AssetConverterLib_CAssetMuscleClipBuilder.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETCONVERTER {

/*-------------------------------------------------------------------------//
//                                                                         //
//      GLOBAL VARS                                                        //
//                                                                         //
//-------------------------------------------------------------------------*/

const CORE::CString CAssetMuscleClipBuilder::FactsName = "humanoid";

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

typedef ANIMATION::CMuscleSpaceDecoder::SCurve TCurve;
typedef ANIMATION::CMuscleSpaceDecoder::TFloat32Vector TNumberVector;

/** Times closer than this are the same time */
const Float32 TimeTolerance = 1.0e-5f;

bool
IsFiniteNumber( Float32 value )
{
    return value == value && value < 1e30f && value > -1e30f;
}

/** The numbers of an array node; empty when there is no node */
void
ReadNumberArray( const CORE::CDataNode* node, TNumberVector& numbers )
{
    numbers.clear();
    if ( GUCEF_NULL == node )
        return;
    for ( CORE::CDataNode::const_iterator i = node->ConstBegin(); i != node->ConstEnd(); ++i )
        numbers.push_back( (*i)->GetValue().AsFloat32( 0.0f, true ) );
}

/** A curve of the facts; false when it has no name or its keys do not fit together */
bool
ReadCurve( const CORE::CDataNode& node, TCurve& curve )
{
    curve = TCurve();
    curve.name = node.GetAttributeValueOrChildValueByName( "name" ).AsString();
    ReadNumberArray( node.FindChild( "times" ), curve.times );
    ReadNumberArray( node.FindChild( "values" ), curve.values );
    ReadNumberArray( node.FindChild( "inSlopes" ), curve.inSlopes );
    ReadNumberArray( node.FindChild( "outSlopes" ), curve.outSlopes );
    const size_t keys = curve.times.size();
    if ( curve.name.IsNULLOrEmpty() || 0 == keys || curve.values.size() != keys || curve.inSlopes.size() != keys || curve.outSlopes.size() != keys )
        return false;
    for ( size_t k=0; k<keys; ++k )
        if ( !IsFiniteNumber( curve.times[ k ] ) || !IsFiniteNumber( curve.values[ k ] ) || ( k > 0 && curve.times[ k ] <= curve.times[ k-1 ] ) )
            return false;
    TNumberVector stepped;
    ReadNumberArray( node.FindChild( "stepped" ), stepped );
    if ( !stepped.empty() )
    {
        curve.stepped.assign( keys, 0 );
        for ( size_t i=0; i<stepped.size(); ++i )
            if ( stepped[ i ] >= 0.0f && stepped[ i ] < (Float32) keys )
                curve.stepped[ (size_t) stepped[ i ] ] = 1;
    }
    return true;
}

/** The value and slope of a curve at a time, and whether the value holds from there to the next key */
void
SampleCurve( const TCurve& curve, Float32 time, Float32& value, Float32& slope, bool& held )
{
    const UInt32 count = curve.GetKeyCount();
    value = curve.Evaluate( time );
    slope = 0.0f;
    held = true;
    if ( time < curve.times[ 0 ] || time >= curve.times[ count-1 ] )
        return;
    UInt32 low = 0;
    while ( low + 2 < count && curve.times[ low+1 ] <= time )
        ++low;
    const Float32 span = curve.times[ low+1 ] - curve.times[ low ];
    const Float32 outSlope = curve.outSlopes[ low ];
    const Float32 inSlope = curve.inSlopes[ low+1 ];
    if ( span <= 0.0f || curve.IsStepped( low ) || !IsFiniteNumber( outSlope ) || !IsFiniteNumber( inSlope ) )
        return;
    const Float32 s = ( time - curve.times[ low ] ) / span;
    const Float32 s2 = s * s;
    slope = ( 6.0f * s2 - 6.0f * s ) / span * ( curve.values[ low ] - curve.values[ low+1 ] ) +
            ( 3.0f * s2 - 4.0f * s + 1.0f ) * outSlope + ( 3.0f * s2 - 2.0f * s ) * inSlope;
    held = false;
}

void
PushKey( TCurve& curve, Float32 time, Float32 value, Float32 inSlope, Float32 outSlope, bool held )
{
    curve.times.push_back( time );
    curve.values.push_back( value );
    curve.inSlopes.push_back( inSlope );
    curve.outSlopes.push_back( outSlope );
    curve.stepped.push_back( held ? 1 : 0 );
}

/** The key of the curve at a time, -1 when there is none */
Int32
FindKey( const TCurve& curve, Float32 time )
{
    for ( UInt32 k=0; k<curve.GetKeyCount(); ++k )
        if ( curve.times[ k ] > time - TimeTolerance && curve.times[ k ] < time + TimeTolerance )
            return (Int32) k;
    return -1;
}

void
CopyKey( const TCurve& source, UInt32 key, Float32 time, TCurve& result )
{
    PushKey( result, time, source.values[ key ], source.inSlopes[ key ], source.outSlopes[ key ], source.IsStepped( key ) );
}

/** Whether the curve of a name turns a muscle or places the body */
bool
IsPoseCurve( const ANIMATION::CMuscleTable& table, const CORE::CString& name )
{
    if ( table.FindMuscle( name ) >= 0 )
        return true;
    static const char* const components[] = { ".x", ".y", ".z", ".w" };
    for ( UInt32 i=0; i<4; ++i )
        if ( ( i < 3 && name == table.GetRootPositionCurve() + components[ i ] ) || name == table.GetRootRotationCurve() + components[ i ] )
            return true;
    return false;
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

const CORE::CDataNode*
CAssetMuscleClipBuilder::FindClips( const CAssetScene& scene )
{GUCEF_TRACE;

    const CORE::CDataNode* humanoid = scene.rig.FindChild( FactsName );
    return GUCEF_NULL != humanoid ? humanoid->FindChild( "clips" ) : GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

bool
CAssetMuscleClipBuilder::HasClips( const CAssetScene& scene )
{GUCEF_TRACE;

    const CORE::CDataNode* clips = FindClips( scene );
    return GUCEF_NULL != clips && clips->HasChildren();
}

/*-------------------------------------------------------------------------*/

bool
CAssetMuscleClipBuilder::CutCurve( const ANIMATION::CMuscleSpaceDecoder::SCurve& curve  ,
                                   Float32 begin                                        ,
                                   Float32 end                                          ,
                                   ANIMATION::CMuscleSpaceDecoder::SCurve& result       )
{GUCEF_TRACE;

    const UInt32 count = curve.GetKeyCount();
    if ( 0 == count || curve.inSlopes.size() < count || curve.outSlopes.size() < count || !( end - begin > TimeTolerance ) )
        return false;

    TCurve cut;
    cut.name = curve.name;
    Float32 value = 0.0f;
    Float32 slope = 0.0f;
    bool held = false;
    const Int32 first = FindKey( curve, begin );
    if ( first >= 0 )
    {
        CopyKey( curve, (UInt32) first, 0.0f, cut );
    }
    else
    {
        SampleCurve( curve, begin, value, slope, held );
        PushKey( cut, 0.0f, value, slope, slope, held );
    }
    for ( UInt32 k=0; k<count; ++k )
        if ( curve.times[ k ] >= begin + TimeTolerance && curve.times[ k ] <= end - TimeTolerance )
            CopyKey( curve, k, curve.times[ k ] - begin, cut );
    const Int32 last = FindKey( curve, end );
    if ( last >= 0 )
    {
        CopyKey( curve, (UInt32) last, end - begin, cut );
    }
    else
    {
        if ( end > curve.times[ count-1 ] )
        {
            // the value of the last key holds to the end
            cut.stepped.back() = 1;
        }
        SampleCurve( curve, end, value, slope, held );
        PushKey( cut, end - begin, value, slope, slope, false );
    }
    result = cut;
    return true;
}

/*-------------------------------------------------------------------------*/

CAssetMuscleClipBuilder::CAssetMuscleClipBuilder( void )
    : m_decoder()
    , m_profile()
    , m_avatarLimits( 0 )
    , m_hasAvatar( false )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

bool
CAssetMuscleClipBuilder::Bind( const CAssetScene& scene                         ,
                               const ANIMATION::CRigProfileRegistry& profiles   ,
                               CORE::CString& reason                            )
{GUCEF_TRACE;

    m_avatarLimits = 0;
    m_hasAvatar = false;
    m_profile = ANIMATION::TRigProfilePtr();

    ANIMATION::CMuscleTable table;
    if ( !ANIMATION::CMuscleTable::CreateBuiltIn( ANIMATION::CMuscleTable::HumanoidId, table ) )
    {
        reason = "the humanoid muscle table is not available";
        return false;
    }
    ANIMATION::TRigProfilePtr profile;
    if ( !profiles.TryGetProfile( table.GetProfileId(), profile ) )
    {
        reason = "the rig profile \"" + table.GetProfileId() + "\" of the muscle table is not registered";
        return false;
    }
    if ( !m_decoder.Bind( table, *profile ) )
    {
        reason = "the muscle table does not fit the rig profile \"" + table.GetProfileId() + "\"";
        return false;
    }
    m_profile = profile;

    const CORE::CDataNode* humanoid = scene.rig.FindChild( FactsName );
    const CORE::CDataNode* avatar = GUCEF_NULL != humanoid ? humanoid->FindChild( "avatar" ) : GUCEF_NULL;
    if ( GUCEF_NULL == avatar )
        return true;
    m_hasAvatar = true;
    const CORE::CDataNode* bones = avatar->FindChild( "bones" );
    if ( GUCEF_NULL == bones )
        return true;
    const CORE::CDataNode* roleHints = scene.rig.FindChild( "roles" );
    for ( CORE::CDataNode::const_iterator b = bones->ConstBegin(); b != bones->ConstEnd(); ++b )
    {
        const CORE::CDataNode& bone = *(*b);
        const CORE::CDataNode* limit = bone.FindChild( "limit" );
        if ( GUCEF_NULL == limit )
            continue;
        CORE::CString role = bone.GetAttributeValueOrChildValueByName( "role" ).AsString();
        if ( role.IsNULLOrEmpty() && GUCEF_NULL != roleHints )
            role = roleHints->GetAttributeValueOrChildValueByName( bone.GetAttributeValueOrChildValueByName( "bone" ).AsString() ).AsString();
        TNumberVector minimum, maximum, center;
        ReadNumberArray( limit->FindChild( "min" ), minimum );
        ReadNumberArray( limit->FindChild( "max" ), maximum );
        ReadNumberArray( limit->FindChild( "center" ), center );
        if ( role.IsNULLOrEmpty() || minimum.size() < 3 || maximum.size() < 3 )
            continue;
        for ( UInt32 m=0; m<m_decoder.GetTable().GetMuscleCount(); ++m )
        {
            const ANIMATION::CMuscleTable::SMuscle& muscle = m_decoder.GetTable().GetMuscle( m );
            if ( muscle.role != role || muscle.dof > 2 )
                continue;
            const Float32 low = minimum[ muscle.dof ];
            const Float32 high = maximum[ muscle.dof ];
            const Float32 middle = center.size() > muscle.dof ? center[ muscle.dof ] : 0.0f;
            if ( !IsFiniteNumber( low ) || !IsFiniteNumber( high ) || !IsFiniteNumber( middle ) || low > high )
                continue;
            if ( m_decoder.SetLimits( m, low, high, middle ) )
                ++m_avatarLimits;
        }
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CAssetMuscleClipBuilder::HasAvatar( void ) const
{GUCEF_TRACE;

    return m_hasAvatar;
}

/*-------------------------------------------------------------------------*/

UInt32
CAssetMuscleClipBuilder::GetAvatarLimitCount( void ) const
{GUCEF_TRACE;

    return m_avatarLimits;
}

/*-------------------------------------------------------------------------*/

const ANIMATION::CRigProfile*
CAssetMuscleClipBuilder::GetProfile( void ) const
{GUCEF_TRACE;

    return m_profile.IsNULL() ? GUCEF_NULL : m_profile.GetPointerAlways();
}

/*-------------------------------------------------------------------------*/

MATH::TFloat32Vector3D
CAssetMuscleClipBuilder::GetRootPlace( void ) const
{GUCEF_TRACE;

    MATH::TFloat32Vector3D place = m_decoder.GetTable().GetReferenceRootPosition();
    if ( m_decoder.GetTable().GetMirrorX() )
        place.x = -place.x;
    return place;
}

/*-------------------------------------------------------------------------*/

MATH::TFloat32Vector3D
CAssetMuscleClipBuilder::GetRolePosition( const MATH::TFloat32Vector3D& musclePosition ) const
{GUCEF_TRACE;

    MATH::TFloat32Vector3D position = musclePosition;
    if ( m_decoder.GetTable().GetMirrorX() )
        position.x = -position.x;
    return position;
}

/*-------------------------------------------------------------------------*/

bool
CAssetMuscleClipBuilder::Build( const CORE::CDataNode& entry                        ,
                                const CORE::CString& name                           ,
                                Float32 minimumSampleRate                           ,
                                ANIMATION::CAnimationClip& clip                     ,
                                CORE::CString::StringVector* scalarCurves           ,
                                CORE::CString& reason                               ) const
{GUCEF_TRACE;

    clip.Clear();
    if ( !m_decoder.IsBound() )
    {
        reason = "the muscle decoder is not prepared";
        return false;
    }
    ANIMATION::CMuscleSpaceDecoder::TCurveVector curves;
    const CORE::CDataNode* list = entry.FindChild( "curves" );
    bool pose = false;
    Float32 lastTime = 0.0f;
    if ( GUCEF_NULL != list )
    {
        for ( CORE::CDataNode::const_iterator c = list->ConstBegin(); c != list->ConstEnd(); ++c )
        {
            TCurve curve;
            if ( !ReadCurve( *(*c), curve ) )
                continue;
            pose = pose || IsPoseCurve( m_decoder.GetTable(), curve.name );
            if ( curve.times.back() > lastTime )
                lastTime = curve.times.back();
            curves.push_back( curve );
        }
    }
    if ( !pose )
    {
        reason = "it has no curve of a muscle or of the body";
        return false;
    }

    const Float32 start = entry.GetAttributeValueOrChildValueByName( "start" ).AsFloat32( 0.0f, true );
    const Float32 stop = entry.GetAttributeValueOrChildValueByName( "stop" ).AsFloat32( 0.0f, true );
    const bool ranged = stop - start > TimeTolerance;
    const Float32 begin = ranged ? start : 0.0f;
    const Float32 end = ranged ? stop : lastTime;
    if ( end - begin > TimeTolerance )
    {
        for ( size_t c=0; c<curves.size(); ++c )
        {
            TCurve cut;
            if ( !CutCurve( curves[ c ], begin, end, cut ) )
            {
                reason = "the curve \"" + curves[ c ].name + "\" cannot be restricted to the time of the clip";
                return false;
            }
            curves[ c ] = cut;
        }
    }

    Float32 rate = entry.GetAttributeValueOrChildValueByName( "sampleRate" ).AsFloat32( 0.0f, true );
    if ( rate < minimumSampleRate )
        rate = minimumSampleRate;
    if ( !m_decoder.DecodeClip( curves, name, rate, clip, scalarCurves ) )
    {
        clip.Clear();
        reason = "its curves cannot be decoded";
        return false;
    }
    clip.GetInfo().loop = entry.GetAttributeValueOrChildValueByName( "loop" ).AsBool( false, true );
    return true;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETCONVERTER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
