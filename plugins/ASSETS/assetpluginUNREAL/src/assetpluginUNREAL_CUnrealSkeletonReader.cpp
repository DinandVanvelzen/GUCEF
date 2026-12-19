/*
 *  assetpluginUNREAL: Reads the reference skeleton and the sockets of a Skeleton asset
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

#include <string.h>

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALPROPERTYREADER_H
#include "assetpluginUNREAL_CUnrealPropertyReader.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALPROPERTYREADER_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALPROPERTYREADER_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALOBJECTPROPERTIES_H
#include "assetpluginUNREAL_CUnrealObjectProperties.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALOBJECTPROPERTIES_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALOBJECTPROPERTIES_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALSKELETONREADER_H
#include "assetpluginUNREAL_CUnrealSkeletonReader.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALSKELETONREADER_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALSKELETONREADER_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_UNREALVERSIONS_H
#include "assetpluginUNREAL_UnrealVersions.h"
#define GUCEF_ASSETPLUGIN_UNREAL_UNREALVERSIONS_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_UNREALVERSIONS_H ? */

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

namespace {

/** The token of a translation retargeting mode as the rig facts name it: "EBoneTranslationRetargetingMode::AnimationScaled" gives "animationScaled"; empty for the default */
CORE::CString
ModeToken( const CORE::CString& text )
{GUCEF_TRACE;

    static const char* const byOrdinal[ 5 ] = { "animation", "skeleton", "animationScaled", "animationRelative", "orientAndScale" };
    const char* raw = text.C_String();
    if ( GUCEF_NULL == raw || '\0' == *raw )
        return CORE::CString::Empty;
    if ( *raw >= '0' && *raw <= '9' )
    {
        const Int32 ordinal = (Int32) ( *raw - '0' );
        return ordinal > 0 && ordinal < 5 ? CORE::CString( byOrdinal[ ordinal ] ) : CORE::CString::Empty;
    }
    const char* colon = strrchr( raw, ':' );
    CORE::CString token( GUCEF_NULL == colon ? raw : colon + 1 );
    if ( token.IsNULLOrEmpty() )
        return token;
    token = token.SubstrToIndex( 1, true ).Lowercase() + token.SubstrFromRange( 1, token.Length() );
    return "animation" == token ? CORE::CString::Empty : token;
}

/*-------------------------------------------------------------------------*/

/** Whether a retarget source with a pose of 'boneCount' transforms starts at the position of the reader; the position is not changed */
bool
SourceStartsHere( CUnrealArchiveReader& reader, const CUnrealNameTable& names, UInt32 boneCount )
{GUCEF_TRACE;

    const UInt64 start = reader.GetPosition();
    CORE::CString name;
    CORE::CString poseName;
    const bool plausible = names.ReadName( reader, name ) && names.ReadName( reader, poseName ) && (Int32) boneCount == reader.ReadInt32() && !reader.HasError();
    reader.ClearError();
    reader.Seek( start );
    return plausible;
}

/*-------------------------------------------------------------------------*/

/**
 *  The map of retarget sources: the count, then per source the key, the name of the pose, the transforms and in editor packages the
 *  reference mesh (an object index, in the early UE 5 releases twelve bytes). The width of the mesh reference is decided by what
 *  follows it; a source that does not fit ends the list.
 */
void
ReadRetargetSources( CUnrealArchiveReader& reader, const CUnrealPackage& package, UInt32 boneCount, bool hasEditorData, CUnrealSkeletonReader::TRetargetSourceVector& sources, CORE::CString::StringVector& notes )
{GUCEF_TRACE;

    const bool doubles = package.GetVersions().IsAtLeast( UE5_LARGE_WORLD_COORDINATES );
    const Int32 count = reader.ReadInt32();
    if ( reader.HasError() || count < 0 || count > 1024 )
    {
        reader.ClearError();
        notes.push_back( "the retarget sources of the skeleton cannot be read: the count is not valid" );
        return;
    }
    UInt32 meshWidth = 0;
    for ( Int32 s=0; s<count; ++s )
    {
        CUnrealSkeletonReader::SRetargetSource source;
        CORE::CString poseName;
        if ( !package.GetNames().ReadName( reader, source.name ) || !package.GetNames().ReadName( reader, poseName ) )
        {
            notes.push_back( "retarget source " + CORE::Int32ToString( s ) + " of the skeleton cannot be read and ends the list" );
            break;
        }
        const Int32 transforms = reader.ReadInt32();
        if ( reader.HasError() || transforms < 0 || (UInt32) transforms != boneCount || !reader.CheckCount( (UInt64) transforms, doubles ? 80 : 40, "retarget source pose" ) )
        {
            notes.push_back( "the retarget source " + source.name + " holds " + CORE::Int32ToString( transforms ) + " transforms for " + CORE::UInt32ToString( boneCount ) + " bones and ends the list" );
            break;
        }
        source.pose.resize( (size_t) transforms * 10 );
        for ( size_t v=0; v<source.pose.size(); ++v )
            source.pose[ v ] = doubles ? reader.ReadFloat64() : (Float64) reader.ReadFloat32();
        if ( reader.HasError() )
        {
            notes.push_back( "the retarget source " + source.name + " is truncated and ends the list" );
            break;
        }
        sources.push_back( source );
        if ( !hasEditorData )
            continue;

        // the reference mesh of the source (editor data)
        const UInt64 after = reader.GetPosition();
        if ( s + 1 < count )
        {
            static const UInt32 widths[ 2 ] = { 4, 12 };
            bool found = false;
            for ( UInt32 w=0; w<2 && !found; ++w )
            {
                if ( 0 != meshWidth && widths[ w ] != meshWidth )
                    continue;
                reader.Seek( after + widths[ w ] );
                if ( SourceStartsHere( reader, package.GetNames(), boneCount ) )
                {
                    meshWidth = widths[ w ];
                    found = true;
                }
            }
            if ( !found )
            {
                notes.push_back( "the retarget sources after " + source.name + " cannot be read and are left out" );
                break;
            }
            reader.Seek( after + meshWidth );
        }
    }
}

}

/*-------------------------------------------------------------------------*/

CUnrealSkeletonReader::CUnrealSkeletonReader( void )
    : m_error()
    , m_socketCount( 0 )
    , m_virtualBoneCount( 0 )
    , m_translationModes()
    , m_retargetSources()
    , m_notes()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

bool
CUnrealSkeletonReader::Read( CUnrealPackage& package, UInt32 exportIndex, CUnrealReferenceSkeleton& skeleton )
{GUCEF_TRACE;

    m_error = CORE::CString();
    m_socketCount = 0;
    m_virtualBoneCount = 0;
    m_translationModes.clear();
    m_retargetSources.clear();
    m_notes.clear();
    skeleton.Clear();

    CUnrealArchiveReader reader;
    if ( !package.OpenExportRange( exportIndex, reader ) )
    {
        m_error = "The data of the export " + CORE::UInt32ToString( exportIndex ) + " cannot be opened";
        return false;
    }
    CORE::CDataNode root( "root" );
    CUnrealPropertyReader properties( package );
    if ( !properties.ReadExport( reader, root, "Skeleton" ) )
    {
        m_error = "The properties of the skeleton cannot be read: " + reader.GetError();
        return false;
    }
    const CUnrealObjectProperties values( root );
    m_socketCount = values.GetCount( "Sockets" );
    m_virtualBoneCount = values.GetCount( "VirtualBones" );

    if ( reader.ReadBool32() )
    {
        CUnrealGuid guid;
        reader.ReadGuid( guid );
    }
    if ( !skeleton.Read( reader, package.GetNames(), package.GetVersions(), 0 == ( package.GetSummary().packageFlags & 0x80000000 ) ) )
    {
        m_error = "The reference skeleton cannot be read: " + reader.GetError();
        skeleton.Clear();
        return false;
    }

    // the translation retargeting mode of the bone at each index of the reference skeleton
    const UInt32 boneCount = (UInt32) skeleton.GetBones().size();
    const UInt32 nodeCount = values.GetCount( "BoneTree" );
    m_translationModes.assign( boneCount, CORE::CString::Empty );
    for ( UInt32 b=0; b<nodeCount && b<boneCount; ++b )
        m_translationModes[ b ] = ModeToken( values.GetString( "BoneTree/" + CORE::UInt32ToString( b ) + "/TranslationRetargetingMode" ) );
    if ( nodeCount > 0 && nodeCount != boneCount )
        m_notes.push_back( "the bone tree has " + CORE::UInt32ToString( nodeCount ) + " nodes for " + CORE::UInt32ToString( boneCount ) + " bones: the modes of the bones that have no node stay at the default" );

    // the retarget sources follow the reference skeleton; a failure here does not fail the skeleton
    ReadRetargetSources( reader, package, boneCount, 0 == ( package.GetSummary().packageFlags & 0x80000000 ), m_retargetSources, m_notes );
    return true;
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CUnrealSkeletonReader::GetError( void ) const
{GUCEF_TRACE;

    return m_error;
}

/*-------------------------------------------------------------------------*/

UInt32
CUnrealSkeletonReader::GetSocketCount( void ) const
{GUCEF_TRACE;

    return m_socketCount;
}

/*-------------------------------------------------------------------------*/

UInt32
CUnrealSkeletonReader::GetVirtualBoneCount( void ) const
{GUCEF_TRACE;

    return m_virtualBoneCount;
}

/*-------------------------------------------------------------------------*/

const CORE::CString::StringVector&
CUnrealSkeletonReader::GetTranslationModes( void ) const
{GUCEF_TRACE;

    return m_translationModes;
}

/*-------------------------------------------------------------------------*/

const CUnrealSkeletonReader::TRetargetSourceVector&
CUnrealSkeletonReader::GetRetargetSources( void ) const
{GUCEF_TRACE;

    return m_retargetSources;
}

/*-------------------------------------------------------------------------*/

const CORE::CString::StringVector&
CUnrealSkeletonReader::GetNotes( void ) const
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
