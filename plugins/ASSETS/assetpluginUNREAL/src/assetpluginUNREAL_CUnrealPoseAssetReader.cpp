/*
 *  assetpluginUNREAL: Reads a PoseAsset export of an editor package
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

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALPOSEASSETREADER_H
#include "assetpluginUNREAL_CUnrealPoseAssetReader.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALPOSEASSETREADER_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALPOSEASSETREADER_H ? */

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

/** The first of the paths that exists below 'base' (the tagged form names members in capitals, the native form in lower case) */
static CORE::CString
FirstExisting( const CUnrealObjectProperties& values, const CORE::CString& base, const char* first, const char* second )
{GUCEF_TRACE;

    return values.Has( base + "/" + first ) ? base + "/" + first : base + "/" + second;
}

/*-------------------------------------------------------------------------*/

/** Reads the Transform at 'path'; false when there is none */
static bool
ReadTransform( const CUnrealObjectProperties& values, const CORE::CString& path, CUnrealPoseAsset::SBoneTransform& out )
{GUCEF_TRACE;

    if ( !values.Has( path ) )
        return false;
    const CORE::CString rotation = FirstExisting( values, path, "rotation", "Rotation" );
    const CORE::CString translation = FirstExisting( values, path, "translation", "Translation" );
    const CORE::CString scale = FirstExisting( values, path, "scale3D", "Scale3D" );
    static const char* const xyzw[ 4 ] = { "x", "y", "z", "w" };
    for ( UInt32 c=0; c<4; ++c )
        out.rotation[ c ] = values.GetComponent( rotation, xyzw[ c ], 3 == c ? 1.0 : 0.0 );
    for ( UInt32 c=0; c<3; ++c )
    {
        out.translation[ c ] = values.GetComponent( translation, xyzw[ c ], 0.0 );
        out.scale[ c ] = values.GetComponent( scale, xyzw[ c ], 1.0 );
    }
    out.present = true;
    return true;
}

/*-------------------------------------------------------------------------*/

/** The strings of the array at 'path': names (their value) or structs that carry the name in the member 'member' */
static void
ReadNameArray( const CUnrealObjectProperties& values, const CORE::CString& path, const char* member, CORE::CString::StringVector& out )
{GUCEF_TRACE;

    const UInt32 count = values.GetCount( path );
    for ( UInt32 i=0; i<count; ++i )
    {
        const CORE::CString element = path + "/" + CORE::UInt32ToString( i );
        CORE::CString name;
        if ( GUCEF_NULL != member && values.Has( element + "/" + member ) )
            name = values.GetString( element + "/" + member );
        else
            name = values.GetString( element );
        out.push_back( name );
    }
}

/*-------------------------------------------------------------------------*/

CUnrealPoseAssetReader::CUnrealPoseAssetReader( void )
    : m_error()
    , m_notes()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

bool
CUnrealPoseAssetReader::Read( CUnrealPackage& package, UInt32 poseAssetExport, CUnrealPoseAsset& out )
{GUCEF_TRACE;

    m_notes.clear();
    m_error = CORE::CString();
    out = CUnrealPoseAsset();

    const CUnrealPackage::TExportVector& exports = package.GetExports();
    if ( poseAssetExport >= exports.size() )
    {
        m_error = "The export " + CORE::UInt32ToString( poseAssetExport ) + " does not exist";
        return false;
    }
    CUnrealExportPropertyCache cache;
    const CORE::CDataNode* root = cache.Get( package, (Int32) poseAssetExport );
    if ( GUCEF_NULL == root )
    {
        m_error = cache.GetError();
        return false;
    }
    const CUnrealObjectProperties values( *root );
    out.name = exports[ poseAssetExport ].objectName;
    out.skeletonPath = values.GetString( "Skeleton" );
    out.sourceAnimationPath = values.GetString( "SourceAnimation" );
    out.additive = values.GetBool( "bAdditivePose", false );
    out.basePose = values.GetInt32( "BasePoseIndex", 0 );

    const CORE::CString container = "PoseContainer";
    if ( values.Has( container + "/PoseFNames" ) )
        ReadNameArray( values, container + "/PoseFNames", GUCEF_NULL, out.poseNames );
    else
        ReadNameArray( values, container + "/PoseNames", "DisplayName", out.poseNames );
    ReadNameArray( values, container + "/Tracks", GUCEF_NULL, out.trackNames );
    if ( values.Has( container + "/Curves" ) )
        ReadNameArray( values, container + "/Curves", "CurveName", out.curveNames );
    if ( out.curveNames.empty() && values.Has( container + "/Curves/0/Name" ) )
    {
        out.curveNames.clear();
        const UInt32 curves = values.GetCount( container + "/Curves" );
        for ( UInt32 c=0; c<curves; ++c )
        {
            const CORE::CString element = container + "/Curves/" + CORE::UInt32ToString( c );
            CORE::CString name = values.GetString( element + "/Name/DisplayName" );
            out.curveNames.push_back( name.IsNULLOrEmpty() ? values.GetString( element + "/Name" ) : name );
        }
    }

    const UInt32 poseCount = values.GetCount( container + "/Poses" );
    const UInt32 trackCount = (UInt32) out.trackNames.size();
    const bool hasInfluences = values.GetCount( container + "/TrackPoseInfluenceIndices" ) > 0;
    bool anyDelta = false;
    for ( UInt32 p=0; p<poseCount; ++p )
    {
        const CORE::CString pose = container + "/Poses/" + CORE::UInt32ToString( p );
        CUnrealPoseAsset::SPose data;
        data.tracks.resize( trackCount );
        const UInt32 sourceCount = values.GetCount( pose + "/SourceLocalSpacePose" );
        const UInt32 localCount = values.GetCount( pose + "/LocalSpacePose" );
        if ( sourceCount > 0 && sourceCount == trackCount )
        {
            for ( UInt32 t=0; t<trackCount; ++t )
                ReadTransform( values, pose + "/SourceLocalSpacePose/" + CORE::UInt32ToString( t ), data.tracks[ t ] );
        }
        else
        if ( localCount > 0 && localCount == trackCount && !hasInfluences )
        {
            for ( UInt32 t=0; t<trackCount; ++t )
                ReadTransform( values, pose + "/LocalSpacePose/" + CORE::UInt32ToString( t ), data.tracks[ t ] );
            anyDelta = anyDelta || out.additive;
        }
        else
        {
            // the transforms of the influenced tracks only, found through the influence table of the track
            for ( UInt32 t=0; t<trackCount; ++t )
            {
                const CORE::CString influences = container + "/TrackPoseInfluenceIndices/" + CORE::UInt32ToString( t ) + "/Influences";
                const UInt32 entries = values.GetCount( influences );
                for ( UInt32 e=0; e<entries; ++e )
                {
                    const CORE::CString entry = influences + "/" + CORE::UInt32ToString( e );
                    if ( (UInt32) values.GetInt32( entry + "/PoseIndex", 0 ) != p )
                        continue;
                    const Int32 index = values.GetInt32( entry + "/BoneTransformIndex", 0 );
                    if ( index >= 0 )
                        ReadTransform( values, pose + "/LocalSpacePose/" + CORE::Int32ToString( index ), data.tracks[ t ] );
                    break;
                }
            }
            if ( localCount > 0 )
                anyDelta = anyDelta || out.additive;
        }
        const UInt32 curveCount = values.GetCount( pose + "/CurveData" );
        for ( UInt32 c=0; c<curveCount; ++c )
            data.curves.push_back( (Float32) values.GetDouble( pose + "/CurveData/" + CORE::UInt32ToString( c ), 0.0 ) );
        out.poses.push_back( data );
    }
    out.poseTracksAreDelta = anyDelta;
    while ( out.poseNames.size() < out.poses.size() )
        out.poseNames.push_back( "pose" + CORE::UInt64ToString( out.poseNames.size() ) );
    if ( out.poses.empty() )
        out.notes.push_back( "the pose asset holds no poses" );
    m_notes = out.notes;
    return true;
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CUnrealPoseAssetReader::GetError( void ) const
{GUCEF_TRACE;

    return m_error;
}

/*-------------------------------------------------------------------------*/

const CORE::CString::StringVector&
CUnrealPoseAssetReader::GetNotes( void ) const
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
