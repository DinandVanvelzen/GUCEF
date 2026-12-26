/*
 *  assetpluginUNREAL: Reads an AnimSequence export of an editor package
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

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALANIMSEQUENCEREADER_H
#include "assetpluginUNREAL_CUnrealAnimSequenceReader.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALANIMSEQUENCEREADER_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALANIMSEQUENCEREADER_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_UNREALVERSIONS_H
#include "assetpluginUNREAL_UnrealVersions.h"
#define GUCEF_ASSETPLUGIN_UNREAL_UNREALVERSIONS_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_UNREALVERSIONS_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALPROPERTYREADER_H
#include "assetpluginUNREAL_CUnrealPropertyReader.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALPROPERTYREADER_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALPROPERTYREADER_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALPROPERTYTAG_H
#include "assetpluginUNREAL_CUnrealPropertyTag.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALPROPERTYTAG_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALPROPERTYTAG_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALTRANSFORMMATH_H
#include "assetpluginUNREAL_CUnrealTransformMath.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALTRANSFORMMATH_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALTRANSFORMMATH_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALOBJECTPROPERTIES_H
#include "assetpluginUNREAL_CUnrealObjectProperties.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALOBJECTPROPERTIES_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALOBJECTPROPERTIES_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALSTRIPDATAFLAGS_H
#include "assetpluginUNREAL_CUnrealStripDataFlags.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALSTRIPDATAFLAGS_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALSTRIPDATAFLAGS_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALANIMSEQUENCERMODELREADER_H
#include "assetpluginUNREAL_CUnrealAnimSequencerModelReader.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALANIMSEQUENCERMODELREADER_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALANIMSEQUENCERMODELREADER_H ? */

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
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

/** Reads an array of fixed size elements written as: element size, count, the elements; doubles are narrowed to floats */
static bool
ReadBulkFloats( CUnrealArchiveReader& reader, UInt32 components, GUCEF::vector< Float32 >& values )
{GUCEF_TRACE;

    values.clear();
    const Int32 elementSize = reader.ReadInt32();
    const Int32 count = reader.ReadInt32();
    if ( reader.HasError() )
        return false;
    if ( count < 0 || elementSize < 0 )
        return reader.SetError( "An animation key array has a negative size" );
    if ( 0 == count )
        return true;
    const bool singles = (UInt32) elementSize == components * 4;
    const bool doubles = (UInt32) elementSize == components * 8;
    if ( !singles && !doubles )
        return reader.SetError( "An animation key array has the element size " + CORE::Int32ToString( elementSize ) + ", " + CORE::UInt32ToString( components ) + " components expected" );
    if ( !reader.CheckCount( (UInt64) count, (UInt64) elementSize, "animation keys" ) )
        return false;
    values.resize( (size_t) count * components );
    for ( size_t i=0; i<values.size(); ++i )
        values[ i ] = singles ? reader.ReadFloat32() : (Float32) reader.ReadFloat64();
    return !reader.HasError();
}

/*-------------------------------------------------------------------------*/

/** One FRawAnimSequenceTrack: the position, rotation and scale keys as three bulk arrays; when the reader ends with the track, absent scale keys are accepted */
static bool
ReadRawTrack( CUnrealArchiveReader& reader, CUnrealAnimSequence::STrack& track, bool endsWithTrack )
{GUCEF_TRACE;

    if ( !ReadBulkFloats( reader, 3, track.positions ) )
        return false;
    if ( !ReadBulkFloats( reader, 4, track.rotations ) )
        return false;
    if ( ( !endsWithTrack || reader.GetRemaining() >= 8 ) && !ReadBulkFloats( reader, 3, track.scales ) )
        return false;
    return true;
}

/*-------------------------------------------------------------------------*/

/** The bytes of one element of a key array: components of 4 or 8 bytes each; 0 for another size */
static UInt32
KeyComponentSize( Int64 elementSize, UInt32 components )
{GUCEF_TRACE;

    return elementSize == (Int64) components * 4 ? 4 : ( elementSize == (Int64) components * 8 ? 8 : 0 );
}

/*-------------------------------------------------------------------------*/

/** The value of an array property of vectors or quaternions: a count, in the classic layout the tag of the elements, and the components */
static bool
ReadTaggedKeys( CUnrealArchiveReader& reader, CUnrealPackage& package, const CUnrealPropertyTag& tag, UInt32 components, GUCEF::vector< Float32 >& values )
{GUCEF_TRACE;

    values.clear();
    const Int32 count = reader.ReadInt32();
    if ( reader.HasError() || count < 0 )
        return reader.HasError() ? false : reader.SetError( "The number of keys of " + tag.name + " is negative" );
    if ( tag.isClassic && reader.GetRemaining() > 0 )
    {
        CUnrealPropertyTag innerTag;
        bool innerNone = false;
        if ( !innerTag.Read( reader, package.GetNames(), package.GetVersions(), package.GetLimits(), innerNone ) || innerNone )
            return reader.HasError() ? false : reader.SetError( "The tag of the keys of " + tag.name + " is not valid" );
    }
    if ( 0 == count )
        return true;
    const Int64 remaining = (Int64) reader.GetRemaining();
    const UInt32 componentSize = 0 == remaining % count ? KeyComponentSize( remaining / count, components ) : 0;
    if ( 0 == componentSize )
        return reader.SetError( CORE::Int32ToString( count ) + " keys of " + tag.name + " do not fit the " + CORE::Int64ToString( remaining ) + " bytes of their array" );
    if ( !reader.CheckCount( (UInt64) count, (UInt64) components * componentSize, "animation keys" ) )
        return false;
    values.resize( (size_t) count * components );
    for ( size_t i=0; i<values.size(); ++i )
        values[ i ] = 4 == componentSize ? reader.ReadFloat32() : (Float32) reader.ReadFloat64();
    return !reader.HasError();
}

/*-------------------------------------------------------------------------*/

/** Whether the track data that starts here is a list of tagged properties: a property name of the track or the end of the list */
static bool
IsTaggedTrack( CUnrealArchiveReader& reader, CUnrealPackage& package )
{GUCEF_TRACE;

    const UInt64 begin = reader.GetPosition();
    const CUnrealNameTable& names = package.GetNames();
    CORE::CString name;
    CORE::CString type;
    bool tagged = false;
    if ( reader.GetRemaining() >= 16 && names.ReadName( reader, name ) && ( "PosKeys" == name || "RotKeys" == name || "ScaleKeys" == name ) )
        tagged = names.ReadName( reader, type ) && "ArrayProperty" == type;
    else
        tagged = 8 == reader.GetEnd() - begin && "None" == name;
    if ( reader.HasError() )
        reader.ClearError();
    reader.Seek( begin );
    return tagged;
}

/*-------------------------------------------------------------------------*/

/** One FRawAnimSequenceTrack as tagged properties: the arrays PosKeys, RotKeys and ScaleKeys, any of which may be absent */
static bool
ReadTaggedTrack( CUnrealArchiveReader& reader, CUnrealPackage& package, CUnrealAnimSequence::STrack& track )
{GUCEF_TRACE;

    CUnrealPropertyTag tag;
    bool isNone = false;
    while ( tag.Read( reader, package.GetNames(), package.GetVersions(), package.GetLimits(), isNone ) && !isNone )
    {
        if ( tag.size < 0 || (UInt64) tag.size > reader.GetRemaining() )
            return reader.SetError( "The property " + tag.name + " of an animation track exceeds its container" );
        const UInt64 dataEnd = reader.GetPosition() + (UInt64) tag.size;
        const UInt64 previousEnd = reader.NarrowEnd( dataEnd );
        bool read = true;
        if ( "PosKeys" == tag.name )
            read = ReadTaggedKeys( reader, package, tag, 3, track.positions );
        else
        if ( "RotKeys" == tag.name )
            read = ReadTaggedKeys( reader, package, tag, 4, track.rotations );
        else
        if ( "ScaleKeys" == tag.name )
            read = ReadTaggedKeys( reader, package, tag, 3, track.scales );
        reader.RestoreEnd( previousEnd );
        if ( !read )
            return false;
        reader.Seek( dataEnd );
    }
    if ( !reader.HasError() && !isNone )
        reader.SetError( "The properties of an animation track have no end" );
    return !reader.HasError();
}

/*-------------------------------------------------------------------------*/

/** The raw tracks of the UE 4 layout: a count and then the tracks */
static bool
ReadRawTrackArray( CUnrealArchiveReader& reader, CUnrealAnimSequence::TTrackVector& tracks )
{GUCEF_TRACE;

    tracks.clear();
    const Int32 count = reader.ReadInt32();
    if ( reader.HasError() || count < 0 || !reader.CheckCount( (UInt64) count, 12, "raw animation tracks" ) )
        return reader.HasError() ? false : reader.SetError( "The number of raw animation tracks is not valid" );
    tracks.resize( (size_t) count );
    for ( Int32 i=0; i<count; ++i )
        if ( !ReadRawTrack( reader, tracks[ (size_t) i ], false ) )
            return false;
    return true;
}

/*-------------------------------------------------------------------------*/

/** The float curves of a RawCurveData or CurveData property: name and keys (time, value) */
static void
ReadFloatCurves( const CUnrealObjectProperties& values, const CORE::CString& path, CUnrealAnimSequence& out )
{GUCEF_TRACE;

    const UInt32 count = values.GetCount( path );
    for ( UInt32 i=0; i<count; ++i )
    {
        const CORE::CString base = path + "/" + CORE::UInt32ToString( i );
        CUnrealAnimSequence::SCurve curve;
        curve.name = values.GetString( base + "/Name/DisplayName" );
        if ( curve.name.IsNULLOrEmpty() )
            curve.name = values.GetString( base + "/Name" );
        if ( curve.name.IsNULLOrEmpty() )
            curve.name = values.GetString( base + "/CurveName" );
        const CORE::CDataNode* keys = values.Find( base + "/FloatCurve/Keys" );
        for ( const CORE::CDataNode* key = GUCEF_NULL != keys ? keys->GetFirstChild() : GUCEF_NULL; GUCEF_NULL != key; key = key->GetNext() )
        {
            curve.times.push_back( key->GetAttributeValue( "time" ).AsFloat32( 0.0f, true ) );
            curve.values.push_back( key->GetAttributeValue( "value" ).AsFloat32( 0.0f, true ) );
        }
        out.curves.push_back( curve );
    }
}

/*-------------------------------------------------------------------------*/

/** The properties both layouts share */
static void
ReadCommonProperties( const CUnrealObjectProperties& values, CUnrealAnimSequence& out )
{GUCEF_TRACE;

    out.skeletonPath = values.GetString( "Skeleton" );
    const CORE::CString interpolation = values.GetString( "Interpolation" );
    out.stepInterpolation = interpolation.HasSubstr( "Step" ) >= 0;
    out.loop = values.GetBool( "bLoop", false );
    const CORE::CString additive = values.GetString( "AdditiveAnimType" );
    if ( additive.HasSubstr( "LocalSpaceBase" ) >= 0 )
        out.additiveType = 1;
    else
    if ( additive.HasSubstr( "RotationOffsetMeshSpace" ) >= 0 )
        out.additiveType = 2;
    out.refPoseType = values.GetString( "RefPoseType" );
    out.additiveBasePath = values.GetString( "RefPoseSeq" );
    out.notifyCount = values.GetCount( "Notifies" );

    // the pose the animation was made on: a retarget source of the skeleton by name, or a mesh with the pose it had
    const CORE::CString source = values.GetString( "RetargetSource" );
    out.retargetSource = "None" == source ? CORE::CString::Empty : source;
    const CORE::CString sourceAsset = values.GetString( "RetargetSourceAsset" );
    out.retargetSourceAsset = "None" == sourceAsset ? CORE::CString::Empty : sourceAsset;
    if ( values.Has( "RetargetSourceAssetReferencePose" ) && !CUnrealTransformMath::ReadTransformList( values, "RetargetSourceAssetReferencePose", out.retargetSourcePose ) )
    {
        out.retargetSourcePose.clear();
        out.notes.push_back( "the reference pose of the retarget source asset is stored in a form that is not known and is left out" );
    }
}

/*-------------------------------------------------------------------------*/

/** The name of the class of the object an object property refers to: of an export of the package, else the name of the import; empty for none */
static CORE::CString
NotifyClassName( const CUnrealPackage& package, const CUnrealObjectProperties& values, const CORE::CString& path )
{GUCEF_TRACE;

    const CORE::CDataNode* node = values.Find( path );
    if ( GUCEF_NULL == node )
        return CORE::CString::Empty;
    const CUnrealPackageIndex index( node->GetValue().AsInt32() );
    if ( index.IsExport() && index.ToExportIndex() < package.GetExports().size() )
        return package.GetClassName( package.GetExports()[ index.ToExportIndex() ] );
    if ( index.IsImport() )
    {
        CORE::CString name = package.GetObjectName( index );
        if ( name.StartsWith( "Default__" ) )
            name = name.CutChars( 9, true );
        return name;
    }
    return CORE::CString::Empty;
}

/*-------------------------------------------------------------------------*/

/**
 *  The time of a notify in seconds: the link value as stored (Absolute), after the start of the segment it is linked to (Relative),
 *  or the fraction of that segment (Proportional); the trigger offset the editor stores to fire a notify inside its frame is added.
 */
static Float64
NotifyTime( const CUnrealObjectProperties& values, const CORE::CString& base )
{GUCEF_TRACE;

    Float64 time = values.GetDouble( base + "/LinkValue", 0.0 );
    if ( !values.Has( base + "/LinkValue" ) && values.Has( base + "/DisplayTime" ) )
        time = values.GetDouble( base + "/DisplayTime", 0.0 );
    const CORE::CString method = values.GetString( base + "/LinkMethod" );
    if ( method.HasSubstr( "Relative" ) >= 0 )
        time += values.GetDouble( base + "/SegmentBeginTime", 0.0 );
    else
    if ( method.HasSubstr( "Proportional" ) >= 0 )
        time = values.GetDouble( base + "/SegmentBeginTime", 0.0 ) + time * values.GetDouble( base + "/SegmentLength", 0.0 );
    return time;
}

/*-------------------------------------------------------------------------*/

/** The notifies (events and, with a duration, states), the sync markers, the play rate and the root lock */
static void
ReadEventProperties( const CUnrealPackage& package, const CUnrealObjectProperties& values, CUnrealAnimSequence& out )
{GUCEF_TRACE;

    const UInt32 notifyCount = values.GetCount( "Notifies" );
    for ( UInt32 n=0; n<notifyCount; ++n )
    {
        const CORE::CString base = "Notifies/" + CORE::UInt32ToString( n );
        CORE::CString name = values.GetString( base + "/NotifyName" );
        if ( "None" == name )
            name = CORE::CString::Empty;
        if ( name.IsNULLOrEmpty() )
        {
            name = NotifyClassName( package, values, base + "/Notify" );
            if ( name.IsNULLOrEmpty() )
                name = NotifyClassName( package, values, base + "/NotifyStateClass" );
        }
        if ( name.IsNULLOrEmpty() )
        {
            out.notes.push_back( "notify " + CORE::UInt32ToString( n ) + " has no name and no notify class and is left out" );
            continue;
        }
        const Float64 time = NotifyTime( values, base );
        const Float64 begin = time + values.GetDouble( base + "/TriggerTimeOffset", 0.0 );
        Float64 duration = values.GetDouble( base + "/Duration", 0.0 );
        if ( duration > 0.0 )
            duration += values.GetDouble( base + "/EndTriggerTimeOffset", 0.0 ) - ( begin - time );
        ASSETCONVERTER::CAssetAnimationEvent event( (Float32) begin, name );
        event.duration = duration > 0.0 ? (Float32) duration : 0.0f;
        out.notifies.push_back( event );
    }

    const UInt32 markerCount = values.GetCount( "AuthoredSyncMarkers" );
    for ( UInt32 m=0; m<markerCount; ++m )
    {
        const CORE::CString base = "AuthoredSyncMarkers/" + CORE::UInt32ToString( m );
        const CORE::CString name = values.GetString( base + "/MarkerName" );
        if ( name.IsNULLOrEmpty() || "None" == name )
        {
            out.notes.push_back( "sync marker " + CORE::UInt32ToString( m ) + " has no name and is left out" );
            continue;
        }
        out.syncMarkers.push_back( ASSETCONVERTER::CAssetSyncMarker( name, (Float32) values.GetDouble( base + "/Time", 0.0 ) ) );
    }

    out.rateScale = values.GetDouble( "RateScale", 1.0 );
    out.forceRootLock = values.GetBool( "bForceRootLock", false );
}

/*-------------------------------------------------------------------------*/

/** The key count of the longest track, which is the key count of a full track */
static UInt32
LongestTrack( const CUnrealAnimSequence& sequence )
{GUCEF_TRACE;

    UInt32 longest = 0;
    for ( size_t t=0; t<sequence.tracks.size(); ++t )
    {
        const CUnrealAnimSequence::STrack& track = sequence.tracks[ t ];
        const UInt32 counts[ 3 ] = { (UInt32) ( track.positions.size() / 3 ), (UInt32) ( track.rotations.size() / 4 ), (UInt32) ( track.scales.size() / 3 ) };
        for ( UInt32 c=0; c<3; ++c )
            if ( counts[ c ] > longest )
                longest = counts[ c ];
    }
    return longest;
}

/*-------------------------------------------------------------------------*/

/**
 *  The tracks of the AnimDataModel: the track list is walked tag by tag because the track data of a bone (InternalTrackData) is a
 *  struct whose binary form (three bulk arrays) the property reader cannot keep. Files of engine 5.0 and 5.1 store it as tagged
 *  properties instead. Per element: the bone tree index, the bone name and the keys.
 */
static bool
ReadModelTracks( CUnrealPackage& package, UInt32 modelExport, CUnrealAnimSequence& out, CORE::CString& error )
{GUCEF_TRACE;

    CUnrealArchiveReader reader;
    if ( !package.OpenExportRange( modelExport, reader ) )
    {
        error = "The data of the animation data model cannot be opened";
        return false;
    }
    const CUnrealVersionContext& versions = package.GetVersions();
    if ( versions.IsAtLeast( UE5_PROPERTY_TAG_EXTENSION_AND_OVERRIDABLE_SERIALIZATION ) )
    {
        const UInt8 control = reader.ReadUInt8();
        if ( control & UE_TAGEXT_OVERRIDABLE_INFORMATION )
            reader.ReadUInt8();
    }

    CUnrealPropertyTag tag;
    bool isNone = false;
    while ( !reader.HasError() && reader.GetRemaining() > 0 )
    {
        if ( !tag.Read( reader, package.GetNames(), versions, package.GetLimits(), isNone ) )
            break;
        if ( isNone )
            break;
        const UInt64 dataEnd = reader.GetPosition() + (UInt64) tag.size;
        if ( dataEnd > reader.GetEnd() )
            break;
        if ( "BoneAnimationTracks" != tag.name )
        {
            reader.Seek( dataEnd );
            continue;
        }

        const UInt64 previousEnd = reader.NarrowEnd( dataEnd );
        const Int32 count = reader.ReadInt32();
        if ( reader.HasError() || count < 0 || !reader.CheckCount( (UInt64) count, 4, "bone animation tracks" ) )
        {
            error = "The number of bone animation tracks is not valid";
            return false;
        }
        if ( tag.isClassic && count > 0 )
        {
            CUnrealPropertyTag innerTag;
            bool innerNone = false;
            if ( !innerTag.Read( reader, package.GetNames(), versions, package.GetLimits(), innerNone ) || innerNone )
            {
                error = "The tag of the bone animation tracks is not valid";
                return false;
            }
        }
        for ( Int32 i=0; i<count; ++i )
        {
            CUnrealAnimSequence::STrack track;
            bool haveKeys = false;
            CUnrealPropertyTag elementTag;
            bool elementNone = false;
            while ( !reader.HasError() )
            {
                if ( !elementTag.Read( reader, package.GetNames(), versions, package.GetLimits(), elementNone ) || elementNone )
                    break;
                const UInt64 elementEnd = reader.GetPosition() + (UInt64) elementTag.size;
                if ( elementEnd > reader.GetEnd() )
                {
                    error = "A property of a bone animation track exceeds its container";
                    return false;
                }
                if ( "InternalTrackData" == elementTag.name )
                {
                    const UInt64 trackEnd = reader.NarrowEnd( elementEnd );
                    const bool tagged = IsTaggedTrack( reader, package );
                    bool read = tagged ? ReadTaggedTrack( reader, package, track ) : ReadRawTrack( reader, track, true );
                    haveKeys = !track.positions.empty() || !track.rotations.empty() || !track.scales.empty();
                    if ( read && !tagged && !haveKeys && reader.GetRemaining() > 0 )
                        read = reader.SetError( "the track data has a form that is not known" );
                    reader.RestoreEnd( trackEnd );
                    if ( !read )
                    {
                        error = "The keys of track " + CORE::Int32ToString( i ) + " cannot be read: " + reader.GetError();
                        return false;
                    }
                }
                else
                if ( "BoneTreeIndex" == elementTag.name )
                    track.boneTreeIndex = reader.ReadInt32();
                else
                if ( "Name" == elementTag.name )
                    package.GetNames().ReadName( reader, track.boneName );
                reader.Seek( elementEnd );
            }
            if ( reader.HasError() || !elementNone )
            {
                error = "The bone animation track " + CORE::Int32ToString( i ) + " is not valid: " + reader.GetError();
                return false;
            }
            if ( !haveKeys )
                out.notes.push_back( "The bone animation track of " + track.boneName + " holds no keys that can be read" );
            else
                out.tracks.push_back( track );
        }
        reader.RestoreEnd( previousEnd );
        reader.Seek( dataEnd );
        return true;
    }
    if ( reader.HasError() )
    {
        error = "The animation data model cannot be read: " + reader.GetError();
        return false;
    }
    // no list of tracks: the sequence has no animated bones
    return true;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CUnrealAnimSequenceReader::CUnrealAnimSequenceReader( void )
    : m_error()
    , m_notes()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

bool
CUnrealAnimSequenceReader::Read( CUnrealPackage& package, UInt32 exportIndex, CUnrealAnimSequence& out )
{GUCEF_TRACE;

    out.Clear();
    m_notes.clear();
    m_error = CORE::CString();
    if ( exportIndex >= package.GetExports().size() )
    {
        m_error = "The export " + CORE::UInt32ToString( exportIndex ) + " does not exist";
        return false;
    }
    out.name = package.GetExports()[ exportIndex ].objectName;

    CUnrealArchiveReader reader;
    if ( !package.OpenExportRange( exportIndex, reader ) )
    {
        m_error = "The data of the animation sequence cannot be opened";
        return false;
    }
    CORE::CDataNode root( "root" );
    CUnrealPropertyReader properties( package );
    if ( !properties.ReadExport( reader, root, "AnimSequence" ) )
    {
        m_error = "The properties of the animation sequence cannot be read: " + reader.GetError();
        return false;
    }
    const CUnrealObjectProperties values( root );
    ReadCommonProperties( values, out );
    ReadEventProperties( package, values, out );

    if ( values.Has( "DataModelInterface" ) )
    {
        // the sequencer model of UE 5.2 and later
        const CORE::CDataNode* model = values.Find( "DataModelInterface" );
        const Int32 modelIndex = GUCEF_NULL != model ? model->GetValue().AsInt32() : 0;
        if ( modelIndex <= 0 )
        {
            m_error = "The animation data model of the sequence is not an object of this package";
            return false;
        }
        if ( !CUnrealAnimSequencerModelReader::Read( package, modelIndex - 1, out, m_error, m_notes ) )
            return false;
        ReadFloatCurves( values, "RawCurveData/FloatCurves", out );
        return true;
    }

    if ( values.Has( "DataModel" ) )
    {
        // UE 5.0 and 5.1: an AnimDataModel export holds the tracks
        const CORE::CDataNode* model = values.Find( "DataModel" );
        const Int32 modelIndex = GUCEF_NULL != model ? model->GetValue().AsInt32() : 0;
        if ( modelIndex <= 0 || (size_t) modelIndex > package.GetExports().size() )
        {
            m_error = "The animation data model of the sequence is not an object of this package";
            return false;
        }
        const UInt32 modelExport = (UInt32) modelIndex - 1;
        CUnrealArchiveReader modelReader;
        if ( !package.OpenExportRange( modelExport, modelReader ) )
        {
            m_error = "The data of the animation data model cannot be opened";
            return false;
        }
        CORE::CDataNode modelRoot( "root" );
        CUnrealPropertyReader modelProperties( package );
        if ( !modelProperties.ReadExport( modelReader, modelRoot, "AnimDataModel" ) )
        {
            m_error = "The properties of the animation data model cannot be read: " + modelReader.GetError();
            return false;
        }
        const CUnrealObjectProperties modelValues( modelRoot );
        if ( !ReadModelTracks( package, modelExport, out, m_error ) )
            return false;

        out.frameRateNumerator = modelValues.GetInt32( "FrameRate/Numerator", 0 );
        out.frameRateDenominator = modelValues.GetInt32( "FrameRate/Denominator", 1 );
        if ( out.frameRateNumerator <= 0 || out.frameRateDenominator <= 0 )
        {
            out.frameRateNumerator = 0;
            out.frameRateDenominator = 1;
        }
        out.keyCount = (UInt32) modelValues.GetInt32( "NumberOfKeys", 0 );
        if ( 0 == out.keyCount && modelValues.Has( "NumberOfFrames" ) )
            out.keyCount = (UInt32) modelValues.GetInt32( "NumberOfFrames", 0 ) + 1;
        if ( 0 == out.keyCount )
            out.keyCount = LongestTrack( out );
        out.duration = modelValues.GetDouble( "PlayLength", 0.0 );
        if ( out.frameRateNumerator > 0 && out.keyCount > 1 )
            out.duration = (Float64) ( out.keyCount - 1 ) * (Float64) out.frameRateDenominator / (Float64) out.frameRateNumerator;
        ReadFloatCurves( modelValues, "CurveData/FloatCurves", out );
        return true;
    }

    // UE 4: the keys follow the properties as native data
    out.keyCount = (UInt32) values.GetInt32( "NumFrames", 0 );
    out.duration = values.GetDouble( "SequenceLength", 0.0 );
    ReadFloatCurves( values, "RawCurveData/FloatCurves", out );

    if ( reader.ReadBool32() )
    {
        CUnrealGuid guid;
        reader.ReadGuid( guid );
    }
    CUnrealStripDataFlags stripFlags;
    if ( !stripFlags.Read( reader ) )
    {
        m_error = "The strip flags of the animation sequence cannot be read: " + reader.GetError();
        return false;
    }
    if ( stripFlags.IsEditorDataStripped() )
    {
        m_error = "The raw animation data is stripped from the package (a cooked package holds compressed keys only)";
        return false;
    }
    if ( !ReadRawTrackArray( reader, out.tracks ) )
    {
        m_error = "The raw animation tracks cannot be read: " + reader.GetError();
        out.tracks.clear();
        return false;
    }

    // the raw data before the edits of the track curves: used only to notice that it differs
    CUnrealAnimSequence::TTrackVector source;
    if ( reader.GetRemaining() >= 4 )
    {
        if ( ReadRawTrackArray( reader, source ) )
        {
            if ( !source.empty() && source.size() != out.tracks.size() )
                m_notes.push_back( "The source animation data has " + CORE::UInt64ToString( source.size() ) + " tracks, the animation data " + CORE::UInt64ToString( out.tracks.size() ) );
        }
        else
            reader.ClearError();
    }

    // the names and skeleton bones of the tracks
    const UInt32 nameCount = values.GetCount( "AnimationTrackNames" );
    const UInt32 mapCount = values.GetCount( "TrackToSkeletonMapTable" );
    for ( size_t t=0; t<out.tracks.size(); ++t )
    {
        const CORE::CString index = CORE::UInt64ToString( (UInt64) t );
        if ( t < nameCount )
            out.tracks[ t ].boneName = values.GetString( "AnimationTrackNames/" + index );
        if ( t < mapCount )
            out.tracks[ t ].boneTreeIndex = values.GetInt32( "TrackToSkeletonMapTable/" + index + "/BoneTreeIndex", -1 );
    }
    if ( nameCount != out.tracks.size() || mapCount != out.tracks.size() )
        m_notes.push_back( "The animation has " + CORE::UInt64ToString( out.tracks.size() ) + " tracks, " + CORE::UInt32ToString( nameCount ) + " track names and " + CORE::UInt32ToString( mapCount ) + " skeleton map entries" );

    if ( 0 == out.keyCount )
        out.keyCount = LongestTrack( out );
    return true;
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CUnrealAnimSequenceReader::GetError( void ) const
{GUCEF_TRACE;

    return m_error;
}

/*-------------------------------------------------------------------------*/

const CORE::CString::StringVector&
CUnrealAnimSequenceReader::GetNotes( void ) const
{GUCEF_TRACE;

    return m_notes;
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
