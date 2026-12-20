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
    sequence.name = "Flythrough";
    sequence.node = 1;
    sequence.animation = 2;
    sequence.start = 0.5f;
    sequence.end = 12.25f;
    sequence.frameRate = 24.0f;
    sequence.autoPlay = true;
    sequence.loopCount = -1;
    sequence.playRate = 1.5f;
    sequence.startTime = 0.25f;
    sequence.randomStartTime = true;
    sequence.restoreState = true;
    sequence.disableCameraCuts = true;
    sequence.pauseAtEnd = true;

    CAssetSequence::SPropertyTrack fov;
    fov.node = 2;
    fov.property = "horizontalFov";
    fov.keys.push_back( MakeKey( 0.0f, 1.5f, 0.0f, 0.25f, CAssetSequence::INTERPOLATION_CUBIC ) );
    fov.keys.push_back( MakeKey( 2.0f, 1.0f, -0.5f, 0.0f, CAssetSequence::INTERPOLATION_LINEAR ) );
    sequence.properties.push_back( fov );
    CAssetSequence::SPropertyTrack focus;
    focus.node = 2;
    focus.property = "focusDistance";
    focus.keys.push_back( MakeKey( 0.0f, 500.0f, 10.0f, 20.0f, CAssetSequence::INTERPOLATION_CUBIC ) );
    focus.keys.push_back( MakeKey( 1.0f, 100.0f, 0.0f, 0.0f, CAssetSequence::INTERPOLATION_STEP ) );
    sequence.properties.push_back( focus );
    CAssetSequence::SPropertyTrack visible;
    visible.node = 3;
    visible.property = "visible";
    visible.keys.push_back( MakeKey( 0.0f, 0.0f, 0.0f, 0.0f, CAssetSequence::INTERPOLATION_STEP ) );
    visible.keys.push_back( MakeKey( 1.5f, 1.0f, 0.0f, 0.0f, CAssetSequence::INTERPOLATION_STEP ) );
    sequence.properties.push_back( visible );

    CAssetSequence::SMaterialTrack tint;
    tint.material = 1;
    tint.parameter = "Tint";
    tint.component = 2;
    tint.keys.push_back( MakeKey( 0.0f, 0.25f, 0.0f, 0.5f, CAssetSequence::INTERPOLATION_CUBIC ) );
    tint.keys.push_back( MakeKey( 3.0f, 1.0f, 0.0f, 0.0f, CAssetSequence::INTERPOLATION_LINEAR ) );
    sequence.materials.push_back( tint );
    CAssetSequence::SMaterialTrack wetness;
    wetness.collection = "Weather";
    wetness.parameter = "wetness";
    wetness.keys.push_back( MakeKey( 0.0f, 1.0f, 0.0f, 0.0f, CAssetSequence::INTERPOLATION_STEP ) );
    sequence.materials.push_back( wetness );

    CAssetSequence::SCameraCut first;
    first.time = 0.0f;
    first.cameraNode = 2;
    sequence.cameraCuts.push_back( first );
    CAssetSequence::SCameraCut second;
    second.time = 4.0f;
    second.cameraNode = 4;
    sequence.cameraCuts.push_back( second );

    CAssetSequence::SEvent event;
    event.time = 1.0f;
    event.endTime = 3.0f;
    event.name = "Boom";
    event.node = 5;
    event.forwards = true;
    event.backwards = true;
    event.payload.SetAttribute( "strength", 0.75f );
    event.payload.SetAttribute( "label", CORE::CString( "big" ) );
    sequence.events.push_back( event );

    CAssetSequence::SAudio sound;
    sound.start = 1.0f;
    sound.end = 6.0f;
    sound.offset = 0.5f;
    sound.node = 6;
    sound.audioEffect = 3;
    sound.volume.push_back( MakeKey( 1.0f, 1.0f, 0.0f, 0.0f, CAssetSequence::INTERPOLATION_LINEAR ) );
    sound.volume.push_back( MakeKey( 6.0f, 0.0f, 0.0f, 0.0f, CAssetSequence::INTERPOLATION_LINEAR ) );
    sound.pitch.push_back( MakeKey( 1.0f, 1.0f, 0.0f, 0.0f, CAssetSequence::INTERPOLATION_STEP ) );
    sequence.audio.push_back( sound );

    CAssetSequence::SClip clip;
    clip.start = 2.0f;
    clip.end = 5.0f;
    clip.offset = 0.25f;
    clip.playRate = 2.0f;
    clip.reverse = true;
    clip.node = 3;
    clip.clip = "Walk";
    sequence.clips.push_back( clip );

    CAssetSequence::SSubSequence sub;
    sub.start = 6.0f;
    sub.end = 9.0f;
    sub.offset = 1.0f;
    sub.timeScale = 0.5f;
    sub.sequence = 1;
    sub.source = "/Game/Shots/Shot01";
    sequence.subSequences.push_back( sub );

    sequence.extras.SetAttribute( "cameraShake", CORE::CString( "Shake_A" ) );
    return sequence;
}

/*-------------------------------------------------------------------------*/

static bool
SameSequence( const CAssetSequence& a, const CAssetSequence& b )
{
    if ( a.name != b.name || a.node != b.node || a.animation != b.animation || !NearValue( a.start, b.start ) || !NearValue( a.end, b.end ) ||
         !NearValue( a.frameRate, b.frameRate ) || a.autoPlay != b.autoPlay || a.loopCount != b.loopCount || !NearValue( a.playRate, b.playRate ) ||
         !NearValue( a.startTime, b.startTime ) || a.randomStartTime != b.randomStartTime || a.restoreState != b.restoreState ||
         a.disableCameraCuts != b.disableCameraCuts || a.pauseAtEnd != b.pauseAtEnd )
        return false;
    if ( a.materials.size() != b.materials.size() || a.properties.size() != b.properties.size() || a.cameraCuts.size() != b.cameraCuts.size() || a.events.size() != b.events.size() ||
         a.audio.size() != b.audio.size() || a.clips.size() != b.clips.size() || a.subSequences.size() != b.subSequences.size() )
        return false;
    for ( size_t t=0; t<a.properties.size(); ++t )
        if ( a.properties[ t ].node != b.properties[ t ].node || a.properties[ t ].property != b.properties[ t ].property || !SameKeys( a.properties[ t ].keys, b.properties[ t ].keys ) )
            return false;
    for ( size_t t=0; t<a.materials.size(); ++t )
        if ( a.materials[ t ].material != b.materials[ t ].material || a.materials[ t ].collection != b.materials[ t ].collection || a.materials[ t ].parameter != b.materials[ t ].parameter ||
             a.materials[ t ].component != b.materials[ t ].component || !SameKeys( a.materials[ t ].keys, b.materials[ t ].keys ) )
            return false;
    for ( size_t c=0; c<a.cameraCuts.size(); ++c )
        if ( !NearValue( a.cameraCuts[ c ].time, b.cameraCuts[ c ].time ) || a.cameraCuts[ c ].cameraNode != b.cameraCuts[ c ].cameraNode )
            return false;
    for ( size_t e=0; e<a.events.size(); ++e )
    {
        const CAssetSequence::SEvent& x = a.events[ e ];
        const CAssetSequence::SEvent& y = b.events[ e ];
        if ( !NearValue( x.time, y.time ) || !NearValue( x.endTime, y.endTime ) || x.name != y.name || x.node != y.node || x.forwards != y.forwards ||
             x.backwards != y.backwards || !NearValue( x.payload.GetAttributeValue( "strength" ).AsFloat32( -1.0f ), y.payload.GetAttributeValue( "strength" ).AsFloat32( -2.0f ) ) ||
             x.payload.GetAttributeValue( "label" ).AsString() != y.payload.GetAttributeValue( "label" ).AsString() )
            return false;
    }
    for ( size_t u=0; u<a.audio.size(); ++u )
    {
        const CAssetSequence::SAudio& x = a.audio[ u ];
        const CAssetSequence::SAudio& y = b.audio[ u ];
        if ( !NearValue( x.start, y.start ) || !NearValue( x.end, y.end ) || !NearValue( x.offset, y.offset ) || x.node != y.node || x.audioEffect != y.audioEffect ||
             !SameKeys( x.volume, y.volume ) || !SameKeys( x.pitch, y.pitch ) )
            return false;
    }
    for ( size_t c=0; c<a.clips.size(); ++c )
    {
        const CAssetSequence::SClip& x = a.clips[ c ];
        const CAssetSequence::SClip& y = b.clips[ c ];
        if ( !NearValue( x.start, y.start ) || !NearValue( x.end, y.end ) || !NearValue( x.offset, y.offset ) || !NearValue( x.playRate, y.playRate ) ||
             x.reverse != y.reverse || x.node != y.node || x.clip != y.clip )
            return false;
    }
    for ( size_t s=0; s<a.subSequences.size(); ++s )
    {
        const CAssetSequence::SSubSequence& x = a.subSequences[ s ];
        const CAssetSequence::SSubSequence& y = b.subSequences[ s ];
        if ( !NearValue( x.start, y.start ) || !NearValue( x.end, y.end ) || !NearValue( x.offset, y.offset ) || !NearValue( x.timeScale, y.timeScale ) ||
             x.sequence != y.sequence || x.source != y.source )
            return false;
    }
    return a.extras.GetAttributeValue( "cameraShake" ).AsString() == b.extras.GetAttributeValue( "cameraShake" ).AsString();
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
        ASSERT_TRUE( -1 == sequence.node && -1 == sequence.animation );
        ASSERT_TRUE( 1.0f == sequence.playRate && 0 == sequence.loopCount );
        ASSERT_FALSE( sequence.autoPlay );
        ASSERT_TRUE( sequence.properties.empty() && sequence.cameraCuts.empty() && sequence.events.empty() );
        ASSERT_TRUE( sequence.audio.empty() && sequence.clips.empty() && sequence.subSequences.empty() );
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
        ASSERT_TRUE( 1 == sequence.properties.size() && "visible" == sequence.properties[ 0 ].property && 2 == sequence.properties[ 0 ].node );
        // the cut to node 2 goes, the cut to node 4 names node 3
        ASSERT_TRUE( 1 == sequence.cameraCuts.size() && 3 == sequence.cameraCuts[ 0 ].cameraNode && NearValue( 4.0f, sequence.cameraCuts[ 0 ].time ) );
        // the event of node 5 names node 4
        ASSERT_TRUE( 1 == sequence.events.size() && 4 == sequence.events[ 0 ].node );
        // the positional sound of node 6 goes; the clip of node 3 names node 2
        ASSERT_TRUE( sequence.audio.empty() );
        ASSERT_TRUE( 1 == sequence.clips.size() && 2 == sequence.clips[ 0 ].node );
        ASSERT_TRUE( 1 == sequence.node );

        // an event of a removed node keeps firing, without a node; the actor node of a removed node becomes -1
        CAssetSequence other = MakeFullSequence();
        other.events[ 0 ].node = 6;
        other.node = 2;
        other.audio[ 0 ].node = -1;
        other.RemapNodes( map );
        ASSERT_TRUE( 1 == other.events.size() && -1 == other.events[ 0 ].node && -1 == other.node );
        ASSERT_TRUE( 1 == other.audio.size() && -1 == other.audio[ 0 ].node );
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
        scene.coordinateSystem = MATH::CCoordinateSystem( MATH::SIGNEDAXIS_POSITIVE_X, MATH::SIGNEDAXIS_POSITIVE_Z, MATH::SIGNEDAXIS_NEGATIVE_Y, 100.0 );
        for ( UInt32 n=0; n<7; ++n )
            scene.AddNode( "Node" + CORE::UInt32ToString( n ), n > 0 ? 0 : -1 );
        scene.sequences.push_back( MakeFullSequence() );

        CConversionReport report;
        report.SelectAsset( "sequence.stub" );
        ASSERT_TRUE( CAssetNormaliser::Normalise( scene, report ) );
        // centimetres to metres: 500 -> 5 with the tangents ( 10, 20 ) -> ( 0.1, 0.2 ), the angles of the field of view stay
        const CAssetSequence& normalised = scene.sequences[ 0 ];
        ASSERT_TRUE( NearValue( 5.0f, normalised.properties[ 1 ].keys[ 0 ].value, 1e-4f ) && NearValue( 1.0f, normalised.properties[ 1 ].keys[ 1 ].value, 1e-4f ) );
        ASSERT_TRUE( NearValue( 0.1f, normalised.properties[ 1 ].keys[ 0 ].inTangent, 1e-5f ) && NearValue( 0.2f, normalised.properties[ 1 ].keys[ 0 ].outTangent, 1e-5f ) );
        ASSERT_TRUE( NearValue( 1.5f, normalised.properties[ 0 ].keys[ 0 ].value ) && NearValue( 0.25f, normalised.properties[ 0 ].keys[ 0 ].outTangent ) );
        ASSERT_TRUE( 1.0f == normalised.properties[ 2 ].keys[ 1 ].value );

        // the scene removes nodes and its sequences follow
        CAssetScene::TUInt32Set removed;
        removed.insert( 2 );
        ASSERT_TRUE( 1 == scene.RemoveNodes( removed ) );
        ASSERT_TRUE( 1 == scene.sequences.size() && 1 == scene.sequences[ 0 ].properties.size() );
        ASSERT_TRUE( 2 == scene.sequences[ 0 ].properties[ 0 ].node );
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
            material.name = "Material" + CORE::UInt32ToString( m );
            material.roughnessFactor = m < 2 ? 0.25f : 0.75f;
            scene.materials.push_back( material );
        }
        scene.sequences.push_back( MakeFullSequence() );
        ASSERT_TRUE( scene.sequences[ 0 ].HasTrackOfMaterial( 1 ) && !scene.sequences[ 0 ].HasTrackOfMaterial( 0 ) );
        CConversionReport report;
        report.SelectAsset( "sequence.stub" );
        CMergeIdenticalMaterialsPostProcessor merge;
        ASSERT_TRUE( merge.Process( scene, CORE::CDataNode(), report ) );
        ASSERT_TRUE( 3 == scene.materials.size() && 2 == scene.sequences[ 0 ].materials.size() );

        CAssetScene::TUInt32Set removed;
        removed.insert( 0 );
        ASSERT_TRUE( 1 == scene.RemoveMaterials( removed ) );
        ASSERT_TRUE( 2 == scene.sequences[ 0 ].materials.size() && 0 == scene.sequences[ 0 ].materials[ 0 ].material && -1 == scene.sequences[ 0 ].materials[ 1 ].material );
        ASSERT_TRUE( "Material1" == scene.materials[ 0 ].name );
        scene.ReplaceMaterial( 0, 1 );
        ASSERT_TRUE( 1 == scene.sequences[ 0 ].materials[ 0 ].material );

        // the track goes with its material, that of the collection stays
        removed.clear();
        removed.insert( 1 );
        ASSERT_TRUE( 1 == scene.RemoveMaterials( removed ) );
        ASSERT_TRUE( 1 == scene.sequences[ 0 ].materials.size() && "Weather" == scene.sequences[ 0 ].materials[ 0 ].collection );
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
        scene.cameras.push_back( camera );
        scene.nodes[ 2 ].camera = 0;
        scene.sequences.push_back( MakeFullSequence() );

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
        ASSERT_TRUE( SameSequence( scene.sequences[ 0 ], sequences[ 0 ] ) );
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
