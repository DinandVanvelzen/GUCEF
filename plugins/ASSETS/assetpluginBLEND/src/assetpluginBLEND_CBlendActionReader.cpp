/*
 *  assetpluginBLEND: Reads the actions and NLA strips of the objects of a file as animation clips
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

#include <string.h>

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#ifndef GUCEF_ASSETPLUGIN_BLEND_CBLENDFCURVE_H
#include "assetpluginBLEND_CBlendFCurve.h"
#define GUCEF_ASSETPLUGIN_BLEND_CBLENDFCURVE_H
#endif /* GUCEF_ASSETPLUGIN_BLEND_CBLENDFCURVE_H ? */

#ifndef GUCEF_ASSETPLUGIN_BLEND_CBLENDSLOTTEDACTION_H
#include "assetpluginBLEND_CBlendSlottedAction.h"
#define GUCEF_ASSETPLUGIN_BLEND_CBLENDSLOTTEDACTION_H
#endif /* GUCEF_ASSETPLUGIN_BLEND_CBLENDSLOTTEDACTION_H ? */

#ifndef GUCEF_ASSETPLUGIN_BLEND_CBLENDOBJECTREADER_H
#include "assetpluginBLEND_CBlendObjectReader.h"
#define GUCEF_ASSETPLUGIN_BLEND_CBLENDOBJECTREADER_H
#endif /* GUCEF_ASSETPLUGIN_BLEND_CBLENDOBJECTREADER_H ? */

#include "assetpluginBLEND_CBlendActionReader.h"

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

/** NlaStrip.type: a strip that plays an action */
static const Int64 NlaStripTypeClip = 0;

/** Reads the name that an RNA path has between [" and "], with the escapes of Blender; 'rest' is what follows the name (without the dot) */
bool
ParseIndexed( const CORE::CString& path, const char* prefix, CORE::CString& name, CORE::CString& rest )
{
    const char* text = path.C_String();
    const size_t length = strlen( text );
    const size_t prefixLength = strlen( prefix );
    if ( length <= prefixLength || 0 != strncmp( text, prefix, prefixLength ) )
        return false;
    CORE::CString result;
    size_t p = prefixLength;
    for ( ; p < length; ++p )
    {
        if ( '\\' == text[ p ] && p + 1 < length )
        {
            ++p;
            result += CORE::CString( text + p, 1 );
            continue;
        }
        if ( '"' == text[ p ] && p + 1 < length && ']' == text[ p + 1 ] )
        {
            name = result;
            p += 2;
            if ( p < length && '.' == text[ p ] )
                ++p;
            rest = p < length ? CORE::CString( text + p ) : CORE::CString::Empty;
            return true;
        }
        result += CORE::CString( text + p, 1 );
    }
    return false;
}

bool
ParseProperty( const CORE::CString& name, CBlendClipBuilder::EProperty& property )
{
    if ( "location" == name ) { property = CBlendClipBuilder::PROPERTY_LOCATION; return true; }
    if ( "rotation_euler" == name ) { property = CBlendClipBuilder::PROPERTY_EULER; return true; }
    if ( "rotation_quaternion" == name ) { property = CBlendClipBuilder::PROPERTY_QUATERNION; return true; }
    if ( "rotation_axis_angle" == name ) { property = CBlendClipBuilder::PROPERTY_AXISANGLE; return true; }
    if ( "scale" == name ) { property = CBlendClipBuilder::PROPERTY_SCALE; return true; }
    return false;
}

/** The values that the properties of an object or a pose channel have where no curve animates them */
void
ReadBases( CBlendClipBuilder& builder, UInt32 target, const CBlendStructView& source, const char* eulerField )
{
    Float32 values[ 4 ] = { 0, 0, 0, 0 };
    if ( 3 == source.GetFloats( "loc", values, 3 ) )
        for ( UInt32 c=0; c<3; ++c )
            builder.SetBase( target, CBlendClipBuilder::PROPERTY_LOCATION, c, values[ c ] );

    values[ 0 ] = values[ 1 ] = values[ 2 ] = 0.0f;
    if ( 3 == source.GetFloats( eulerField, values, 3 ) )
        for ( UInt32 c=0; c<3; ++c )
            builder.SetBase( target, CBlendClipBuilder::PROPERTY_EULER, c, values[ c ] );

    values[ 0 ] = 1.0f; values[ 1 ] = values[ 2 ] = values[ 3 ] = 0.0f;
    if ( 4 == source.GetFloats( "quat", values, 4 ) )
        for ( UInt32 c=0; c<4; ++c )
            builder.SetBase( target, CBlendClipBuilder::PROPERTY_QUATERNION, c, values[ c ] );

    Float32 axis[ 3 ] = { 0.0f, 1.0f, 0.0f };
    source.GetFloats( "rotAxis", axis, 3 );
    builder.SetBase( target, CBlendClipBuilder::PROPERTY_AXISANGLE, 0, (Float32) source.GetFloat( "rotAngle", 0.0 ) );
    for ( UInt32 c=0; c<3; ++c )
        builder.SetBase( target, CBlendClipBuilder::PROPERTY_AXISANGLE, c + 1, axis[ c ] );

    values[ 0 ] = values[ 1 ] = values[ 2 ] = 1.0f;
    if ( 3 == source.GetFloats( source.Has( "scale" ) ? "scale" : "size", values, 3 ) )
        for ( UInt32 c=0; c<3; ++c )
            builder.SetBase( target, CBlendClipBuilder::PROPERTY_SCALE, c, values[ c ] );
}

/** The delta rotation of an object in its rotation mode */
MATH::TFloat32Quaternion
ReadDeltaRotation( const CBlendStructView& object, Int64 mode )
{
    Float32 values[ 4 ] = { 0, 0, 0, 0 };
    if ( mode > 0 )
    {
        object.GetFloats( "drot", values, 3 );
        return CBlendObjectReader::EulerToQuaternion( values, mode );
    }
    if ( mode < 0 )
    {
        Float32 axis[ 3 ] = { 0.0f, 1.0f, 0.0f };
        object.GetFloats( "drotAxis", axis, 3 );
        return CBlendObjectReader::AxisAngleToQuaternion( axis, (Float32) object.GetFloat( "drotAngle", 0.0 ) );
    }
    values[ 0 ] = 1.0f;
    if ( 4 != object.GetFloats( "dquat", values, 4 ) )
        return MATH::TFloat32Quaternion();
    return MATH::TFloat32Quaternion::FromWXYZ( values[ 0 ], values[ 1 ], values[ 2 ], values[ 3 ] ).Normalized();
}

}

/*-------------------------------------------------------------------------*/

CBlendActionReader::CEntry::CEntry( const CBlendStructView& object, UInt32 node, Int32 armature, const CBlendStructView& key )
    : m_object( object )
    , m_node( node )
    , m_armature( armature )
    , m_key( key )
    , m_objectName( object.GetIdName() )
    , m_keyName( key.IsValid() ? key.GetIdName() : CORE::CString::Empty )
{GUCEF_TRACE;

}

const CBlendStructView& CBlendActionReader::CEntry::GetObject( void ) const { return m_object; }
UInt32 CBlendActionReader::CEntry::GetNode( void ) const { return m_node; }
Int32 CBlendActionReader::CEntry::GetArmature( void ) const { return m_armature; }
const CBlendStructView& CBlendActionReader::CEntry::GetKey( void ) const { return m_key; }
const CORE::CString& CBlendActionReader::CEntry::GetObjectName( void ) const { return m_objectName; }
const CORE::CString& CBlendActionReader::CEntry::GetKeyName( void ) const { return m_keyName; }

/*-------------------------------------------------------------------------*/

CBlendActionReader::CBlendActionReader( ASSETCONVERTER::CAssetScene& scene, ASSETCONVERTER::CConversionReport& report, const CBlendArmatureReader& armatures, Float32 frameRate )
    : m_scene( scene )
    , m_report( report )
    , m_armatures( armatures )
    , m_frameRate( frameRate > 0.0f ? frameRate : 24.0f )
    , m_entries()
    , m_played()
    , m_names()
    , m_clipCount( 0 )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CBlendActionReader::AddObject( const CBlendStructView& object, UInt32 node, Int32 armature, const CBlendStructView& meshData )
{GUCEF_TRACE;

    const CBlendStructView key = meshData.IsValid() ? meshData.Deref( "key" ) : CBlendStructView();
    m_entries.push_back( CEntry( object, node, armature, key ) );
}

/*-------------------------------------------------------------------------*/

CORE::CString
CBlendActionReader::KeyOf( const CBlendStructView& action, Int64 slot ) const
{GUCEF_TRACE;

    return CORE::UInt64ToString( (UInt64) (size_t) action.GetFile() ) + ":" + CORE::UInt64ToString( action.GetOffset() ) + ":" + CORE::Int64ToString( slot );
}

/*-------------------------------------------------------------------------*/

CORE::CString
CBlendActionReader::UniqueName( const CORE::CString& name )
{GUCEF_TRACE;

    UInt32& count = m_names[ name ];
    ++count;
    return 1 == count ? name : name + "." + CORE::UInt32ToString( count );
}

/*-------------------------------------------------------------------------*/

Int32
CBlendActionReader::MakeObjectTarget( CBlendClipBuilder& builder, const CEntry& entry ) const
{GUCEF_TRACE;

    const CBlendStructView& object = entry.GetObject();
    MATH::TFloat32Transform3D inverse;
    if ( 0 != object.GetPointer( "parent" ) )
    {
        Float32 matrix[ 16 ];
        if ( 16 == object.GetFloats( "parentinv", matrix, 16 ) )
            if ( !MATH::TFloat32Transform3D::FromMatrix( MATH::TFloat32Matrix4D::FromColumnMajor( matrix ), inverse ) )
                inverse = MATH::TFloat32Transform3D();
    }
    CBlendClipBuilder::CPrefix prefix( inverse );
    const Int64 mode = object.GetInt( "rotmode", 1 );
    Float32 deltaLocation[ 3 ] = { 0, 0, 0 }, deltaScale[ 3 ] = { 1, 1, 1 };
    object.GetFloats( "dloc", deltaLocation, 3 );
    object.GetFloats( "dscale", deltaScale, 3 );
    prefix.SetDelta( deltaLocation, ReadDeltaRotation( object, mode ), deltaScale );

    const UInt32 target = builder.AddTransformTarget( entry.GetNode(), entry.GetObjectName(), mode, prefix );
    ReadBases( builder, target, object, "rot" );
    return (Int32) target;
}

/*-------------------------------------------------------------------------*/

Int32
CBlendActionReader::MakeBoneTarget( CBlendClipBuilder& builder, const CEntry& entry, UInt32 bone, const CBlendStructView& poseChannel ) const
{GUCEF_TRACE;

    const CBlendArmatureReader::CBone& blendBone = m_armatures.GetArmature( (UInt32) entry.GetArmature() ).GetBone( bone );
    const Int64 mode = poseChannel.IsValid() ? poseChannel.GetInt( "rotmode", 0 ) : 0;
    const UInt32 target = builder.AddTransformTarget( (UInt32) blendBone.GetNode(), entry.GetObjectName() + "/" + blendBone.GetName(), mode, CBlendClipBuilder::CPrefix( blendBone.GetRestLocal() ) );
    if ( poseChannel.IsValid() )
        ReadBases( builder, target, poseChannel, "eul" );
    return (Int32) target;
}

/*-------------------------------------------------------------------------*/

void
CBlendActionReader::RouteCurves( CBlendClipBuilder& builder, const CBlendStructView::TViewVector& views, Int32 transformOwner, const TIndexVector& weightOwners, const CORE::CString& clipName )
{GUCEF_TRACE;

    Int32 objectTarget = -1;
    GUCEF::map< CORE::CString, Int32 > boneTargets;
    GUCEF::vector< Int32 > weightTargets( weightOwners.size(), -1 );
    CBlendStructView::TViewVector poseChannels;
    bool hasPoseChannels = false;
    UInt32 unsupported = 0;
    CORE::CString examples;
    UInt32 exampleCount = 0;

    for ( size_t v=0; v<views.size(); ++v )
    {
        CBlendFCurve curve;
        if ( !curve.Read( views[ v ] ) )
            continue;
        const CORE::CString& path = curve.GetDataPath();
        const Int32 index = curve.GetArrayIndex();
        bool isRouted = false;
        CORE::CString name, rest;
        CBlendClipBuilder::EProperty property = CBlendClipBuilder::PROPERTY_LOCATION;

        if ( ParseIndexed( path, "key_blocks[\"", name, rest ) )
        {
            if ( "value" == rest )
                for ( size_t o=0; o<weightOwners.size(); ++o )
                {
                    if ( weightTargets[ o ] < 0 )
                        weightTargets[ o ] = (Int32) builder.AddWeightsTarget( m_entries[ weightOwners[ o ] ].GetNode() );
                    builder.AddWeightCurve( (UInt32) weightTargets[ o ], name, builder.AddCurve( curve ) );
                    isRouted = true;
                }
        }
        else
        if ( transformOwner >= 0 && ParseIndexed( path, "pose.bones[\"", name, rest ) )
        {
            const CEntry& entry = m_entries[ (size_t) transformOwner ];
            const CBlendArmatureReader::CArmature* armature = entry.GetArmature() >= 0 ? &m_armatures.GetArmature( (UInt32) entry.GetArmature() ) : GUCEF_NULL;
            const Int32 bone = GUCEF_NULL != armature ? armature->FindBone( name ) : -1;
            if ( bone >= 0 && armature->GetBone( (UInt32) bone ).GetNode() >= 0 && ParseProperty( rest, property ) && index >= 0 && (UInt32) index < ( CBlendClipBuilder::PROPERTY_QUATERNION == property || CBlendClipBuilder::PROPERTY_AXISANGLE == property ? 4U : 3U ) )
            {
                if ( !hasPoseChannels )
                {
                    entry.GetObject().Deref( "pose" ).GetList( "chanbase", poseChannels );
                    hasPoseChannels = true;
                }
                GUCEF::map< CORE::CString, Int32 >::iterator known = boneTargets.find( name );
                if ( known == boneTargets.end() )
                {
                    CBlendStructView channel;
                    for ( size_t c=0; c<poseChannels.size(); ++c )
                        if ( poseChannels[ c ].GetString( "name" ) == name )
                            channel = poseChannels[ c ];
                    boneTargets[ name ] = MakeBoneTarget( builder, entry, (UInt32) bone, channel );
                    known = boneTargets.find( name );
                }
                builder.SetCurve( (UInt32) (*known).second, property, (UInt32) index, builder.AddCurve( curve ) );
                isRouted = true;
            }
        }
        else
        if ( transformOwner >= 0 && ParseProperty( path, property ) && index >= 0 && (UInt32) index < ( CBlendClipBuilder::PROPERTY_QUATERNION == property || CBlendClipBuilder::PROPERTY_AXISANGLE == property ? 4U : 3U ) )
        {
            if ( objectTarget < 0 )
                objectTarget = MakeObjectTarget( builder, m_entries[ (size_t) transformOwner ] );
            builder.SetCurve( (UInt32) objectTarget, property, (UInt32) index, builder.AddCurve( curve ) );
            isRouted = true;
        }

        if ( !isRouted )
        {
            ++unsupported;
            if ( exampleCount < 3 && examples.HasSubstr( path ) < 0 )
            {
                examples += ( 0 == exampleCount ? "" : ", " ) + path;
                ++exampleCount;
            }
        }
    }
    if ( unsupported > 0 )
        m_report.AddSkipped( SourceName, clipName, CORE::UInt32ToString( unsupported ) + " curve(s) drive properties that are not exported (" + examples + ( unsupported > exampleCount ? " ..." : "" ) + ")" );
}

/*-------------------------------------------------------------------------*/

void
CBlendActionReader::AddAction( const CBlendStructView& action, Int64 slot, Int32 transformOwner, const TIndexVector& weightOwners, const CBlendClipBuilder::CTimeMap& timeMap, const CORE::CString& nameHint )
{GUCEF_TRACE;

    if ( !action.IsValid() )
        return;
    CBlendSlottedAction slotted( action );
    CBlendStructView::TViewVector views;
    CORE::CString name = nameHint.IsNULLOrEmpty() ? action.GetIdName() : nameHint;
    // an action of the layered kind that has no slots can still carry its curves in the list of the earlier kind
    if ( slotted.IsSlotted() && slotted.GetSlotCount() > 0 )
    {
        if ( GUCEF_NULL == slotted.FindSlot( slot ) )
            slot = slotted.GetSlot( 0 ).GetHandle();
        slotted.GetFCurves( slot, views );
        if ( slotted.GetSlotCount() > 1 )
            name += "_" + slotted.FindSlot( slot )->GetIdName();
    }
    else
    {
        slot = -1;
        action.GetList( "curves", views );
    }
    m_played[ KeyOf( action, slot ) ] = 1;
    if ( views.empty() )
        return;

    CBlendClipBuilder builder( m_report, name, m_frameRate );
    builder.SetTimeMap( timeMap );
    RouteCurves( builder, views, transformOwner, weightOwners, name );
    ASSETCONVERTER::CAssetAnimation animation;
    if ( !builder.Finish( animation ) )
        return;
    animation.name = UniqueName( name );
    m_scene.m_animations.push_back( animation );
    ++m_clipCount;
}

/*-------------------------------------------------------------------------*/

void
CBlendActionReader::ReadAnimData( const CBlendStructView& animData, Int32 transformOwner, const TIndexVector& weightOwners )
{GUCEF_TRACE;

    if ( !animData.IsValid() )
        return;
    const CBlendStructView action = animData.Deref( "action" );
    const Int64 slot = CBlendSlottedAction::GetAssignedSlot( animData );
    if ( action.IsValid() )
        AddAction( action, slot, transformOwner, weightOwners, CBlendClipBuilder::CTimeMap(), CORE::CString::Empty );

    CBlendStructView::TViewVector tracks;
    animData.GetList( "nla_tracks", tracks );
    UInt32 notApplied = 0, notClips = 0;
    for ( size_t t=0; t<tracks.size(); ++t )
    {
        CBlendStructView::TViewVector strips;
        tracks[ t ].GetList( "strips", strips );
        for ( size_t s=0; s<strips.size(); ++s )
        {
            const CBlendStructView& strip = strips[ s ];
            const CBlendStructView stripAction = strip.Deref( "act" );
            if ( NlaStripTypeClip != strip.GetInt( "type", NlaStripTypeClip ) || !stripAction.IsValid() )
            {
                ++notClips;
                continue;
            }
            if ( 0 != strip.GetInt( "blendmode" ) || strip.GetFloat( "influence", 1.0 ) < 0.999 || strip.GetFloat( "blendin" ) > 0.0 || strip.GetFloat( "blendout" ) > 0.0 )
                ++notApplied;
            const CBlendClipBuilder::CTimeMap timeMap( (Float32) strip.GetFloat( "start" ), (Float32) strip.GetFloat( "actstart" ), (Float32) strip.GetFloat( "actend" ), (Float32) strip.GetFloat( "scale", 1.0 ), (Float32) strip.GetFloat( "repeat", 1.0 ) );
            const CORE::CString stripName = strip.GetString( "name" );
            AddAction( stripAction, CBlendSlottedAction::GetAssignedSlot( strip ), transformOwner, weightOwners, timeMap, stripName.IsNULLOrEmpty() ? CORE::CString::Empty : stripName );
        }
    }
    const CORE::CString subject = transformOwner >= 0 ? m_entries[ (size_t) transformOwner ].GetObjectName() : ( weightOwners.empty() ? CORE::CString::Empty : m_entries[ weightOwners[ 0 ] ].GetKeyName() );
    if ( notClips > 0 )
        m_report.AddSkipped( SourceName, subject, CORE::UInt32ToString( notClips ) + " NLA strip(s) are transitions, meta strips or sounds: they are not exported" );
    if ( notApplied > 0 )
        m_report.AddApproximation( SourceName, subject, CORE::UInt32ToString( notApplied ) + " NLA strip(s) have a blend mode, an influence below 1 or a blend in or out: each is exported as its own clip at full influence" );
}

/*-------------------------------------------------------------------------*/

void
CBlendActionReader::ReadUnassigned( const GUCEF::vector< CBlendFile* >& files )
{GUCEF_TRACE;

    for ( size_t f=0; f<files.size(); ++f )
    {
        GUCEF::vector< UInt32 > blocks;
        files[ f ]->FindBlocksByCode( "AC", blocks );
        for ( size_t b=0; b<blocks.size(); ++b )
        {
            const CBlendStructView action = CBlendStructView::OfBlock( *files[ f ], blocks[ b ] );
            if ( !action.IsValid() )
                continue;
            const CBlendSlottedAction slotted( action );
            if ( slotted.IsSlotted() && slotted.GetSlotCount() > 0 )
            {
                for ( UInt32 s=0; s<slotted.GetSlotCount(); ++s )
                {
                    const CBlendSlottedAction::CSlot& slot = slotted.GetSlot( s );
                    if ( m_played.find( KeyOf( action, slot.GetHandle() ) ) != m_played.end() )
                        continue;
                    const CORE::CString code = slot.GetIdCode();
                    const CORE::CString idName = slot.GetIdName();
                    Int32 transformOwner = -1;
                    TIndexVector weightOwners;
                    for ( size_t e=0; e<m_entries.size(); ++e )
                    {
                        if ( "OB" == code && m_entries[ e ].GetObjectName() == idName && transformOwner < 0 )
                            transformOwner = (Int32) e;
                        if ( "KE" == code && m_entries[ e ].GetKey().IsValid() && m_entries[ e ].GetKeyName() == idName )
                            weightOwners.push_back( (UInt32) e );
                    }
                    if ( transformOwner >= 0 || !weightOwners.empty() )
                        AddAction( action, slot.GetHandle(), transformOwner, weightOwners, CBlendClipBuilder::CTimeMap(), CORE::CString::Empty );
                    else
                        m_report.AddSkipped( SourceName, action.GetIdName(), "the action is not played and its slot " + slot.GetIdentifier() + " names no object or shape key of the scene: it is not exported" );
                }
                continue;
            }

            if ( m_played.find( KeyOf( action, -1 ) ) != m_played.end() )
                continue;
            CBlendStructView::TViewVector views;
            action.GetList( "curves", views );
            if ( views.empty() )
                continue;

            // the armature that has the bones that the curves name, the shape keys that have the blocks that they name
            GUCEF::map< CORE::CString, UInt32 > boneNames, blockNames;
            for ( size_t v=0; v<views.size(); ++v )
            {
                CORE::CString name, rest;
                CBlendFCurve curve;
                if ( !curve.Read( views[ v ] ) )
                    continue;
                const CORE::CString& path = curve.GetDataPath();
                if ( ParseIndexed( path, "pose.bones[\"", name, rest ) )
                    boneNames[ name ] = 1;
                else
                if ( ParseIndexed( path, "key_blocks[\"", name, rest ) )
                    blockNames[ name ] = 1;
            }
            Int32 transformOwner = -1;
            UInt32 best = 0;
            TIndexVector weightOwners;
            for ( size_t e=0; e<m_entries.size(); ++e )
            {
                if ( m_entries[ e ].GetArmature() >= 0 && !boneNames.empty() )
                {
                    const CBlendArmatureReader::CArmature& armature = m_armatures.GetArmature( (UInt32) m_entries[ e ].GetArmature() );
                    UInt32 matches = 0;
                    for ( GUCEF::map< CORE::CString, UInt32 >::const_iterator n = boneNames.begin(); n != boneNames.end(); ++n )
                        if ( armature.FindBone( (*n).first ) >= 0 )
                            ++matches;
                    if ( matches > best )
                    {
                        best = matches;
                        transformOwner = (Int32) e;
                    }
                }
                if ( m_entries[ e ].GetKey().IsValid() && !blockNames.empty() )
                {
                    CBlendStructView::TViewVector keyBlocks;
                    m_entries[ e ].GetKey().GetList( "block", keyBlocks );
                    for ( size_t k=0; k<keyBlocks.size(); ++k )
                        if ( blockNames.find( keyBlocks[ k ].GetString( "name" ) ) != blockNames.end() )
                        {
                            weightOwners.push_back( (UInt32) e );
                            break;
                        }
                }
            }
            if ( transformOwner >= 0 || !weightOwners.empty() )
                AddAction( action, -1, transformOwner, weightOwners, CBlendClipBuilder::CTimeMap(), CORE::CString::Empty );
            else
                m_report.AddSkipped( SourceName, action.GetIdName(), "the action is not played and its curves name no bone or shape key of the scene: it is not exported" );
        }
    }
}

/*-------------------------------------------------------------------------*/

UInt32
CBlendActionReader::Read( const GUCEF::vector< CBlendFile* >& files )
{GUCEF_TRACE;

    m_clipCount = 0;
    GUCEF::map< UInt64, UInt32 > keysDone;
    for ( size_t e=0; e<m_entries.size(); ++e )
    {
        ReadAnimData( m_entries[ e ].GetObject().Deref( "adt" ), (Int32) e, TIndexVector() );

        // the animation of the shape keys: once per Key block, for every object that uses it
        const CBlendStructView& key = m_entries[ e ].GetKey();
        if ( key.IsValid() && keysDone.find( key.GetOffset() ) == keysDone.end() )
        {
            keysDone[ key.GetOffset() ] = 1;
            TIndexVector owners;
            for ( size_t o=e; o<m_entries.size(); ++o )
                if ( m_entries[ o ].GetKey().IsValid() && m_entries[ o ].GetKey().GetOffset() == key.GetOffset() && m_entries[ o ].GetKey().GetFile() == key.GetFile() )
                    owners.push_back( (UInt32) o );
            ReadAnimData( key.Deref( "adt" ), -1, owners );
        }
    }
    ReadUnassigned( files );
    return m_clipCount;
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
