/*
 *  AssetConverterLib_TestApp: Tests of the camera and the sequence of the intermediate model (placeholders of the sub work package WS22g)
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

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#include "AssetConverterLib_CAssetCamera.h"
#include "AssetConverterLib_CAssetSequence.h"
#include "AssetConverterLib_CMergeIdenticalMaterialsPostProcessor.h"
#include "AssetConverterLib_CAssetScene.h"
#include "AssetConverterLib_CAssetNormaliser.h"
#include "AssetConverterLib_CAssetSceneSummary.h"
#include "AssetConverterLib_CConversionSidecar.h"
#include "AssetConverterLib_CConversionReport.h"
#include "AssetConverterLib_CCanonicalJson.h"
#include "AssetConverterLib_CAssetPackContext.h"
#include "TestAssetConverterSupport.h"

#include "TestAssetCameraSequence.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

using namespace GUCEF;
using namespace GUCEF::ASSETCONVERTER;

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

#define ERRORHERE       GUCEF_TESTFW_ERRORHERE
#define ASSERT_TRUE(t)  GUCEF_TESTFW_ASSERT_TRUE(t)
#define ASSERT_FALSE(t) GUCEF_TESTFW_ASSERT_FALSE(t)

static bool
NearValue( Float32 a, Float32 b, Float32 tolerance = 1e-6f )
{
    return a - b <= tolerance && b - a <= tolerance;
}

/*-------------------------------------------------------------------------*/

static CAssetSequence::SKey
MakeKey( Float32 time, Float32 value, Float32 inTangent, Float32 outTangent, CAssetSequence::EInterpolation interpolation )
{
    CAssetSequence::SKey key;
    key.time = time;
    key.value = value;
    key.inTangent = inTangent;
    key.outTangent = outTangent;
    key.interpolation = (UInt8) interpolation;
    return key;
}

/*-------------------------------------------------------------------------*/

static bool
SameKeys( const CAssetSequence::TKeyVector& a, const CAssetSequence::TKeyVector& b )
{
    if ( a.size() != b.size() )
        return false;
    for ( size_t k=0; k<a.size(); ++k )
    {
        if ( !NearValue( a[ k ].time, b[ k ].time ) || !NearValue( a[ k ].value, b[ k ].value ) || !NearValue( a[ k ].inTangent, b[ k ].inTangent ) ||
             !NearValue( a[ k ].outTangent, b[ k ].outTangent ) || a[ k ].interpolation != b[ k ].interpolation )
            return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

/** A sequence with every kind of track; the nodes are 1 to 6 */
static CAssetSequence
MakeFullSequence( void )
{
    CAssetSequence sequence;
    sequence.m_name = "Flythrough";
    sequence.m_node = 1;
    sequence.m_animation = 2;
    sequence.m_start = 0.5f;
    sequence.m_end = 12.25f;
    sequence.m_frameRate = 24.0f;
    sequence.m_autoPlay = true;
    sequence.m_loopCount = -1;
    sequence.m_playRate = 1.5f;
    sequence.m_startTime = 0.25f;
    sequence.m_randomStartTime = true;
    sequence.m_restoreState = true;
    sequence.m_disableCameraCuts = true;
    sequence.m_pauseAtEnd = true;

    CAssetSequence::SPropertyTrack fov;
    fov.node = 2;
    fov.property = "horizontalFov";
    fov.keys.push_back( MakeKey( 0.0f, 1.5f, 0.0f, 0.25f, CAssetSequence::INTERPOLATION_CUBIC ) );
    fov.keys.push_back( MakeKey( 2.0f, 1.0f, -0.5f, 0.0f, CAssetSequence::INTERPOLATION_LINEAR ) );
    sequence.m_properties.push_back( fov );
    CAssetSequence::SPropertyTrack focus;
    focus.node = 2;
    focus.property = "focusDistance";
    focus.keys.push_back( MakeKey( 0.0f, 500.0f, 10.0f, 20.0f, CAssetSequence::INTERPOLATION_CUBIC ) );
    focus.keys.push_back( MakeKey( 1.0f, 100.0f, 0.0f, 0.0f, CAssetSequence::INTERPOLATION_STEP ) );
    sequence.m_properties.push_back( focus );
    CAssetSequence::SPropertyTrack visible;
    visible.node = 3;
    visible.property = "visible";
    visible.keys.push_back( MakeKey( 0.0f, 0.0f, 0.0f, 0.0f, CAssetSequence::INTERPOLATION_STEP ) );
    visible.keys.push_back( MakeKey( 1.5f, 1.0f, 0.0f, 0.0f, CAssetSequence::INTERPOLATION_STEP ) );
    sequence.m_properties.push_back( visible );

    CAssetSequence::SMaterialTrack tint;
    tint.material = 1;
    tint.parameter = "Tint";
    tint.component = 2;
    tint.keys.push_back( MakeKey( 0.0f, 0.25f, 0.0f, 0.5f, CAssetSequence::INTERPOLATION_CUBIC ) );
    tint.keys.push_back( MakeKey( 3.0f, 1.0f, 0.0f, 0.0f, CAssetSequence::INTERPOLATION_LINEAR ) );
    sequence.m_materials.push_back( tint );
    CAssetSequence::SMaterialTrack wetness;
    wetness.collection = "Weather";
    wetness.parameter = "wetness";
    wetness.keys.push_back( MakeKey( 0.0f, 1.0f, 0.0f, 0.0f, CAssetSequence::INTERPOLATION_STEP ) );
    sequence.m_materials.push_back( wetness );

    CAssetSequence::SCameraCut first;
    first.time = 0.0f;
    first.cameraNode = 2;
    sequence.m_cameraCuts.push_back( first );
    CAssetSequence::SCameraCut second;
    second.time = 4.0f;
    second.cameraNode = 4;
    sequence.m_cameraCuts.push_back( second );

    CAssetSequence::SEvent event;
    event.time = 1.0f;
    event.endTime = 3.0f;
    event.name = "Boom";
    event.node = 5;
    event.forwards = true;
    event.backwards = true;
    event.payload.SetAttribute( "strength", 0.75f );
    event.payload.SetAttribute( "label", CORE::CString( "big" ) );
    sequence.m_events.push_back( event );

    CAssetSequence::SAudio sound;
    sound.start = 1.0f;
    sound.end = 6.0f;
    sound.offset = 0.5f;
    sound.node = 6;
    sound.audioEffect = 3;
    sound.volume.push_back( MakeKey( 1.0f, 1.0f, 0.0f, 0.0f, CAssetSequence::INTERPOLATION_LINEAR ) );
    sound.volume.push_back( MakeKey( 6.0f, 0.0f, 0.0f, 0.0f, CAssetSequence::INTERPOLATION_LINEAR ) );
    sound.pitch.push_back( MakeKey( 1.0f, 1.0f, 0.0f, 0.0f, CAssetSequence::INTERPOLATION_STEP ) );
    sequence.m_audio.push_back( sound );

    CAssetSequence::SClip clip;
    clip.start = 2.0f;
    clip.end = 5.0f;
    clip.offset = 0.25f;
    clip.playRate = 2.0f;
    clip.reverse = true;
    clip.node = 3;
    clip.clip = "Walk";
    sequence.m_clips.push_back( clip );

    CAssetSequence::SSubSequence sub;
    sub.start = 6.0f;
    sub.end = 9.0f;
    sub.offset = 1.0f;
    sub.timeScale = 0.5f;
    sub.sequence = 1;
    sub.source = "/Game/Shots/Shot01";
    sequence.m_subSequences.push_back( sub );

    sequence.m_extras.SetAttribute( "cameraShake", CORE::CString( "Shake_A" ) );
    return sequence;
}

/*-------------------------------------------------------------------------*/

static bool
SameSequence( const CAssetSequence& a, const CAssetSequence& b )
{
    if ( a.m_name != b.m_name || a.m_node != b.m_node || a.m_animation != b.m_animation || !NearValue( a.m_start, b.m_start ) || !NearValue( a.m_end, b.m_end ) ||
         !NearValue( a.m_frameRate, b.m_frameRate ) || a.m_autoPlay != b.m_autoPlay || a.m_loopCount != b.m_loopCount || !NearValue( a.m_playRate, b.m_playRate ) ||
         !NearValue( a.m_startTime, b.m_startTime ) || a.m_randomStartTime != b.m_randomStartTime || a.m_restoreState != b.m_restoreState ||
         a.m_disableCameraCuts != b.m_disableCameraCuts || a.m_pauseAtEnd != b.m_pauseAtEnd )
        return false;
    if ( a.m_materials.size() != b.m_materials.size() || a.m_properties.size() != b.m_properties.size() || a.m_cameraCuts.size() != b.m_cameraCuts.size() || a.m_events.size() != b.m_events.size() ||
         a.m_audio.size() != b.m_audio.size() || a.m_clips.size() != b.m_clips.size() || a.m_subSequences.size() != b.m_subSequences.size() )
        return false;
    for ( size_t t=0; t<a.m_properties.size(); ++t )
        if ( a.m_properties[ t ].node != b.m_properties[ t ].node || a.m_properties[ t ].property != b.m_properties[ t ].property || !SameKeys( a.m_properties[ t ].keys, b.m_properties[ t ].keys ) )
            return false;
    for ( size_t t=0; t<a.m_materials.size(); ++t )
        if ( a.m_materials[ t ].material != b.m_materials[ t ].material || a.m_materials[ t ].collection != b.m_materials[ t ].collection || a.m_materials[ t ].parameter != b.m_materials[ t ].parameter ||
             a.m_materials[ t ].component != b.m_materials[ t ].component || !SameKeys( a.m_materials[ t ].keys, b.m_materials[ t ].keys ) )
            return false;
    for ( size_t c=0; c<a.m_cameraCuts.size(); ++c )
        if ( !NearValue( a.m_cameraCuts[ c ].time, b.m_cameraCuts[ c ].time ) || a.m_cameraCuts[ c ].cameraNode != b.m_cameraCuts[ c ].cameraNode )
            return false;
    for ( size_t e=0; e<a.m_events.size(); ++e )
    {
        const CAssetSequence::SEvent& x = a.m_events[ e ];
        const CAssetSequence::SEvent& y = b.m_events[ e ];
        if ( !NearValue( x.time, y.time ) || !NearValue( x.endTime, y.endTime ) || x.name != y.name || x.node != y.node || x.forwards != y.forwards ||
             x.backwards != y.backwards || !NearValue( x.payload.GetAttributeValue( "strength" ).AsFloat32( -1.0f ), y.payload.GetAttributeValue( "strength" ).AsFloat32( -2.0f ) ) ||
             x.payload.GetAttributeValue( "label" ).AsString() != y.payload.GetAttributeValue( "label" ).AsString() )
            return false;
    }
    for ( size_t u=0; u<a.m_audio.size(); ++u )
    {
        const CAssetSequence::SAudio& x = a.m_audio[ u ];
        const CAssetSequence::SAudio& y = b.m_audio[ u ];
        if ( !NearValue( x.start, y.start ) || !NearValue( x.end, y.end ) || !NearValue( x.offset, y.offset ) || x.node != y.node || x.audioEffect != y.audioEffect ||
             !SameKeys( x.volume, y.volume ) || !SameKeys( x.pitch, y.pitch ) )
            return false;
    }
    for ( size_t c=0; c<a.m_clips.size(); ++c )
    {
        const CAssetSequence::SClip& x = a.m_clips[ c ];
        const CAssetSequence::SClip& y = b.m_clips[ c ];
        if ( !NearValue( x.start, y.start ) || !NearValue( x.end, y.end ) || !NearValue( x.offset, y.offset ) || !NearValue( x.playRate, y.playRate ) ||
             x.reverse != y.reverse || x.node != y.node || x.clip != y.clip )
            return false;
    }
    for ( size_t s=0; s<a.m_subSequences.size(); ++s )
    {
        const CAssetSequence::SSubSequence& x = a.m_subSequences[ s ];
        const CAssetSequence::SSubSequence& y = b.m_subSequences[ s ];
        if ( !NearValue( x.start, y.start ) || !NearValue( x.end, y.end ) || !NearValue( x.offset, y.offset ) || !NearValue( x.timeScale, y.timeScale ) ||
             x.sequence != y.sequence || x.source != y.source )
            return false;
    }
    return a.m_extras.GetAttributeValue( "cameraShake" ).AsString() == b.m_extras.GetAttributeValue( "cameraShake" ).AsString();
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

void
PerformAssetCameraSequenceTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "AssetConverterLib.CameraSequence" );

    GUCEF_TESTFW_TESTCASE( "CameraSequence (WS22g): the camera has its defaults, the vertical field of view follows the viewport aspect and the distances scale" )
    try
    {
        CAssetCamera camera;
        ASSERT_TRUE( CAssetCamera::PROJECTION_PERSPECTIVE == camera.projection );
        ASSERT_FALSE( camera.constrainAspectRatio );
        camera.horizontalFov = 1.57079633f;
        const Float32 vertical = camera.GetVerticalFov( 16.0f / 9.0f );
        ASSERT_TRUE( vertical > 1.02470f && vertical < 1.02480f );
        ASSERT_TRUE( camera.GetVerticalFov( 0.0f ) == camera.horizontalFov );
        camera.nearClip = 10.0f;
        camera.focusDistance = 500.0f;
        camera.ScaleDistances( 0.01f );
        ASSERT_TRUE( camera.nearClip > 0.0999f && camera.nearClip < 0.1001f );
        ASSERT_TRUE( camera.focusDistance > 4.999f && camera.focusDistance < 5.001f );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "CameraSequence (WS22g): the sequence has its defaults and an empty sequence serialises to its header only" )
    try
    {
        CAssetSequence sequence;
        ASSERT_TRUE( -1 == sequence.m_node && -1 == sequence.m_animation );
        ASSERT_TRUE( 1.0f == sequence.m_playRate && 0 == sequence.m_loopCount );
        ASSERT_FALSE( sequence.m_autoPlay );
        ASSERT_TRUE( sequence.m_properties.empty() && sequence.m_cameraCuts.empty() && sequence.m_events.empty() );
        ASSERT_TRUE( sequence.m_audio.empty() && sequence.m_clips.empty() && sequence.m_subSequences.empty() );
        CORE::CDataNode node( "sequence", GUCEF_DATATYPE_OBJECT );
        ASSERT_TRUE( sequence.Serialize( node ) );
        ASSERT_FALSE( node.HasChildren() );
        CAssetSequence back;
        ASSERT_TRUE( back.Deserialize( node ) && SameSequence( sequence, back ) );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "CameraSequence (WS22g): a sequence with every kind of track survives Serialize and Deserialize, also through JSON" )
    try
    {
        const CAssetSequence sequence = MakeFullSequence();
        CORE::CDataNode node( "sequence", GUCEF_DATATYPE_OBJECT );
        ASSERT_TRUE( sequence.Serialize( node ) );
        CAssetSequence back;
        ASSERT_TRUE( back.Deserialize( node ) );
        ASSERT_TRUE( SameSequence( sequence, back ) );

        CORE::CDataNode parsed;
        ASSERT_TRUE( CCanonicalJson::Parse( CCanonicalJson::ToJson( node ), parsed ) );
        CAssetSequence fromJson;
        ASSERT_TRUE( fromJson.Deserialize( parsed ) );
        ASSERT_TRUE( SameSequence( sequence, fromJson ) );

        // an interpolation that is none of step, linear and cubic is refused
        CORE::CDataNode broken;
        ASSERT_TRUE( sequence.Serialize( broken ) );
        CORE::CDataNode* key = broken.FindChild( "properties" )->GetFirstChild()->FindChild( "keys" )->GetFirstChild();
        key->SetAttribute( "interpolation", (Int32) 3 );
        CAssetSequence refused;
        ASSERT_FALSE( refused.Deserialize( broken ) );

        // so is a component beyond the four of a value
        CORE::CDataNode beyond;
        ASSERT_TRUE( sequence.Serialize( beyond ) );
        beyond.FindChild( "materials" )->GetFirstChild()->SetAttribute( "component", (Int32) 4 );
        ASSERT_FALSE( refused.Deserialize( beyond ) );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "CameraSequence (WS22g): RemapNodes renumbers the tracks and drops those of removed nodes" )
    try
    {
        // nodes 0..6 become: 0->0, 1->1, 2->-1 (removed camera node), 3->2, 4->3, 5->4, 6->-1
        GUCEF::vector< Int32 > map;
        const Int32 values[] = { 0, 1, -1, 2, 3, 4, -1 };
        map.assign( values, values + 7 );
        CAssetSequence sequence = MakeFullSequence();
        sequence.RemapNodes( map );

        // fov and focus tracks of node 2 go, the visible track of node 3 now names node 2
        ASSERT_TRUE( 1 == sequence.m_properties.size() && "visible" == sequence.m_properties[ 0 ].property && 2 == sequence.m_properties[ 0 ].node );
        // the cut to node 2 goes, the cut to node 4 names node 3
        ASSERT_TRUE( 1 == sequence.m_cameraCuts.size() && 3 == sequence.m_cameraCuts[ 0 ].cameraNode && NearValue( 4.0f, sequence.m_cameraCuts[ 0 ].time ) );
        // the event of node 5 names node 4
        ASSERT_TRUE( 1 == sequence.m_events.size() && 4 == sequence.m_events[ 0 ].node );
        // the positional sound of node 6 goes; the clip of node 3 names node 2
        ASSERT_TRUE( sequence.m_audio.empty() );
        ASSERT_TRUE( 1 == sequence.m_clips.size() && 2 == sequence.m_clips[ 0 ].node );
        ASSERT_TRUE( 1 == sequence.m_node );

        // an event of a removed node keeps firing, without a node; the actor node of a removed node becomes -1
        CAssetSequence other = MakeFullSequence();
        other.m_events[ 0 ].node = 6;
        other.m_node = 2;
        other.m_audio[ 0 ].node = -1;
        other.RemapNodes( map );
        ASSERT_TRUE( 1 == other.m_events.size() && -1 == other.m_events[ 0 ].node && -1 == other.m_node );
        ASSERT_TRUE( 1 == other.m_audio.size() && -1 == other.m_audio[ 0 ].node );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "CameraSequence (WS22g): the scene removes nodes through its sequences, the normaliser scales focus distance values and tangents" )
    try
    {
        CAssetScene scene;
        scene.m_coordinateSystem = MATH::CCoordinateSystem( MATH::SIGNEDAXIS_POSITIVE_X, MATH::SIGNEDAXIS_POSITIVE_Z, MATH::SIGNEDAXIS_NEGATIVE_Y, 100.0 );
        for ( UInt32 n=0; n<7; ++n )
            scene.AddNode( "Node" + CORE::UInt32ToString( n ), n > 0 ? 0 : -1 );
        scene.m_sequences.push_back( MakeFullSequence() );

        CConversionReport report;
        report.SelectAsset( "sequence.stub" );
        ASSERT_TRUE( CAssetNormaliser::Normalise( scene, report ) );
        // centimetres to metres: 500 -> 5 with the tangents ( 10, 20 ) -> ( 0.1, 0.2 ), the angles of the field of view stay
        const CAssetSequence& normalised = scene.m_sequences[ 0 ];
        ASSERT_TRUE( NearValue( 5.0f, normalised.m_properties[ 1 ].keys[ 0 ].value, 1e-4f ) && NearValue( 1.0f, normalised.m_properties[ 1 ].keys[ 1 ].value, 1e-4f ) );
        ASSERT_TRUE( NearValue( 0.1f, normalised.m_properties[ 1 ].keys[ 0 ].inTangent, 1e-5f ) && NearValue( 0.2f, normalised.m_properties[ 1 ].keys[ 0 ].outTangent, 1e-5f ) );
        ASSERT_TRUE( NearValue( 1.5f, normalised.m_properties[ 0 ].keys[ 0 ].value ) && NearValue( 0.25f, normalised.m_properties[ 0 ].keys[ 0 ].outTangent ) );
        ASSERT_TRUE( 1.0f == normalised.m_properties[ 2 ].keys[ 1 ].value );

        // the scene removes nodes and its sequences follow
        CAssetScene::TUInt32Set removed;
        removed.insert( 2 );
        ASSERT_TRUE( 1 == scene.RemoveNodes( removed ) );
        ASSERT_TRUE( 1 == scene.m_sequences.size() && 1 == scene.m_sequences[ 0 ].m_properties.size() );
        ASSERT_TRUE( 2 == scene.m_sequences[ 0 ].m_properties[ 0 ].node );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "CameraSequence: the material tracks follow the materials of the scene, and a material that a sequence moves is not merged with one that looks the same" )
    try
    {
        // 0 and 1 look the same, 1 is moved; 2 and 3 look the same
        CAssetScene scene;
        CAssetMaterial material;
        for ( UInt32 m=0; m<4; ++m )
        {
            material.m_name = "Material" + CORE::UInt32ToString( m );
            material.m_roughnessFactor = m < 2 ? 0.25f : 0.75f;
            scene.m_materials.push_back( material );
        }
        scene.m_sequences.push_back( MakeFullSequence() );
        ASSERT_TRUE( scene.m_sequences[ 0 ].HasTrackOfMaterial( 1 ) && !scene.m_sequences[ 0 ].HasTrackOfMaterial( 0 ) );
        CConversionReport report;
        report.SelectAsset( "sequence.stub" );
        CMergeIdenticalMaterialsPostProcessor merge;
        ASSERT_TRUE( merge.Process( scene, CORE::CDataNode(), report ) );
        ASSERT_TRUE( 3 == scene.m_materials.size() && 2 == scene.m_sequences[ 0 ].m_materials.size() );

        CAssetScene::TUInt32Set removed;
        removed.insert( 0 );
        ASSERT_TRUE( 1 == scene.RemoveMaterials( removed ) );
        ASSERT_TRUE( 2 == scene.m_sequences[ 0 ].m_materials.size() && 0 == scene.m_sequences[ 0 ].m_materials[ 0 ].material && -1 == scene.m_sequences[ 0 ].m_materials[ 1 ].material );
        ASSERT_TRUE( "Material1" == scene.m_materials[ 0 ].m_name );
        scene.ReplaceMaterial( 0, 1 );
        ASSERT_TRUE( 1 == scene.m_sequences[ 0 ].m_materials[ 0 ].material );

        // the track goes with its material, that of the collection stays
        removed.clear();
        removed.insert( 1 );
        ASSERT_TRUE( 1 == scene.RemoveMaterials( removed ) );
        ASSERT_TRUE( 1 == scene.m_sequences[ 0 ].m_materials.size() && "Weather" == scene.m_sequences[ 0 ].m_materials[ 0 ].collection );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "CameraSequence (WS22g): the sidecar keeps the cameras and the sequences, a scene without them writes neither list" )
    try
    {
        CAssetScene scene;
        scene.AddNode( "Root" );
        for ( UInt32 n=1; n<7; ++n )
            scene.AddNode( "Node" + CORE::UInt32ToString( n ), 0 );
        CAssetCamera camera;
        camera.name = "Cut";
        camera.horizontalFov = 1.5707964f;
        camera.focalLength = 35.0f;
        scene.m_cameras.push_back( camera );
        scene.m_nodes[ 2 ].camera = 0;
        scene.m_sequences.push_back( MakeFullSequence() );

        CConversionReportEntry entry;
        CAssetPackContext context;
        CORE::CDataNode sidecar;
        CConversionSidecar::Build( scene, entry, CORE::CString::StringVector(), "licence", context, "intermediate", sidecar );
        CORE::CDataNode parsed;
        ASSERT_TRUE( CCanonicalJson::Parse( CCanonicalJson::ToJson( sidecar ), parsed ) );

        GUCEF::vector< CAssetCamera > cameras;
        ASSERT_TRUE( CConversionSidecar::ReadCameras( parsed, cameras ) && 1 == cameras.size() && "Cut" == cameras[ 0 ].name );
        GUCEF::vector< CAssetSequence > sequences;
        ASSERT_TRUE( CConversionSidecar::ReadSequences( parsed, sequences ) && 1 == sequences.size() );
        ASSERT_TRUE( SameSequence( scene.m_sequences[ 0 ], sequences[ 0 ] ) );
        const CORE::CDataNode* list = parsed.FindChild( "sequences" );
        ASSERT_TRUE( GUCEF_NULL != list && GUCEF_NULL != list->GetFirstChild() );
        ASSERT_TRUE( "Node1" == list->GetFirstChild()->GetAttributeValueOrChildValueByName( "nodeName" ).AsString() );

        CAssetSceneSummary summary;
        summary.Compute( scene );
        CORE::CDataNode summaryNode( "summary", GUCEF_DATATYPE_OBJECT );
        ASSERT_TRUE( 1 == summary.sequenceCount && summary.Serialize( summaryNode ) && 1 == summaryNode.GetAttributeValueOrChildValueByName( "sequences" ).AsInt32( 0 ) );

        // without sequences and cameras nothing of either is written
        CAssetScene none;
        none.AddNode( "Root" );
        CORE::CDataNode plainSidecar;
        CConversionSidecar::Build( none, entry, CORE::CString::StringVector(), "licence", context, "intermediate", plainSidecar );
        ASSERT_TRUE( GUCEF_NULL == plainSidecar.FindChild( "sequences" ) && GUCEF_NULL == plainSidecar.FindChild( "cameras" ) );
        GUCEF::vector< CAssetSequence > noSequences;
        ASSERT_TRUE( CConversionSidecar::ReadSequences( plainSidecar, noSequences ) && noSequences.empty() );
        CAssetSceneSummary plainSummary;
        plainSummary.Compute( none );
        CORE::CDataNode plainSummaryNode( "summary", GUCEF_DATATYPE_OBJECT );
        ASSERT_TRUE( plainSummary.Serialize( plainSummaryNode ) && !plainSummaryNode.IsAttribute( "sequences" ) );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/
