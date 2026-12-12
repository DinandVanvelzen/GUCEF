/*
 *  assetpluginUNITY_TestApp: Test application for the Unity plugin of the asset converter (assetpluginUNITY)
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

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#include "AssetConverterLib_CAssetAnimationExporter.h"
#include "AssetConverterLib_CAssetPackContext.h"
#include "AssetConverterLib_CAssetScene.h"
#include "AssetConverterLib_CConversionReport.h"
#include "assetpluginUNITY_CUnityYamlReader.h"
#include "assetpluginUNITY_CUnityYamlFile.h"
#include "assetpluginUNITY_CUnityMeta.h"
#include "assetpluginUNITY_CUnityProject.h"
#include "assetpluginUNITY_CUnityAnimationClipReader.h"
#include "assetpluginUNITY_CUnityHumanoidFacts.h"

#include "TestUnitySupport.h"
#include "TestUnityHumanoid.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

using namespace GUCEF;
using namespace GUCEF::ASSETCONVERTER;
using namespace GUCEF::ASSETPLUGIN::UNITY;

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

#define ERRORHERE       GUCEF_TESTFW_ERRORHERE
#define ASSERT_TRUE(t)  GUCEF_TESTFW_ASSERT_TRUE(t)
#define ASSERT_FALSE(t) GUCEF_TESTFW_ASSERT_FALSE(t)

namespace {

typedef GUCEF::vector< Float32 > TNumbers;

/** A float curve of the Animator (class 95) with keys "time value inSlope outSlope weightedMode" */
CORE::CString
MuscleCurve( const char* attribute, const char* const* keys, UInt32 keyCount )
{
    CORE::CString text = "  - curve:\n      serializedVersion: 2\n      m_Curve:\n";
    for ( UInt32 k=0; k<keyCount; ++k )
        text += keys[ k ];
    text += "      m_PreInfinity: 2\n      m_PostInfinity: 2\n      m_RotationOrder: 4\n    attribute: " + CORE::CString( attribute ) +
            "\n    path: \n    classID: 95\n    script: {fileID: 0}\n";
    return text;
}

/** A float curve of a SkinnedMeshRenderer (class 137) at the path "Body" */
CORE::CString
ShapeCurve( const char* attribute, const char* const* keys, UInt32 keyCount )
{
    CORE::CString text = "  - curve:\n      serializedVersion: 2\n      m_Curve:\n";
    for ( UInt32 k=0; k<keyCount; ++k )
        text += keys[ k ];
    text += "      m_PreInfinity: 2\n      m_PostInfinity: 2\n      m_RotationOrder: 4\n    attribute: " + CORE::CString( attribute ) +
            "\n    path: Body\n    classID: 137\n    script: {fileID: 0}\n";
    return text;
}

CORE::CString
Key( const char* time, const char* value, const char* inSlope, const char* outSlope, const char* weightedMode = "0" )
{
    return CORE::CString( "      - serializedVersion: 3\n        time: " ) + time + "\n        value: " + value + "\n        inSlope: " + inSlope +
           "\n        outSlope: " + outSlope + "\n        tangentMode: 0\n        weightedMode: " + weightedMode +
           "\n        inWeight: .333333343\n        outWeight: .333333343\n";
}

void
ReadNumbers( const CORE::CDataNode* array, TNumbers& numbers )
{
    numbers.clear();
    if ( GUCEF_NULL == array )
        return;
    for ( CORE::CDataNode::const_iterator i = array->ConstBegin(); i != array->ConstEnd(); ++i )
        numbers.push_back( (*i)->GetValue().AsFloat32( -999.0f, true ) );
}

const CORE::CDataNode*
FindCurve( const CORE::CDataNode& clip, const char* name )
{
    const CORE::CDataNode* curves = clip.FindChild( "curves" );
    if ( GUCEF_NULL == curves )
        return GUCEF_NULL;
    for ( CORE::CDataNode::const_iterator i = curves->ConstBegin(); i != curves->ConstEnd(); ++i )
        if ( name == (*i)->GetAttributeValueOrChildValueByName( "name" ).AsString() )
            return *i;
    return GUCEF_NULL;
}

const CORE::CDataNode*
FindBone( const CORE::CDataNode& avatar, const char* human )
{
    const CORE::CDataNode* bones = avatar.FindChild( "bones" );
    if ( GUCEF_NULL == bones )
        return GUCEF_NULL;
    for ( CORE::CDataNode::const_iterator i = bones->ConstBegin(); i != bones->ConstEnd(); ++i )
        if ( human == (*i)->GetAttributeValueOrChildValueByName( "human" ).AsString() )
            return *i;
    return GUCEF_NULL;
}

/** Reads the first AnimationClip of a YAML text with a fresh project; false when it cannot be read */
bool
ReadClipText( const CORE::CString& text, CAssetScene& scene, CConversionReport& report, CAssetAnimation& animation, bool& read )
{
    CUnityYamlFile file;
    CORE::CString problem;
    if ( !CUnityYamlReader::Parse( text, file, problem ) )
        return false;
    const CUnityYamlDocument* document = file.FindFirstOfClass( 74 );
    if ( GUCEF_NULL == document )
        return false;
    CAssetPackContext context;
    CUnityProject project( context, scene, report, "Assets/Animation/Walk.anim" );
    CUnityAnimationClipReader reader( project );
    const UInt32 root = scene.AddNode( "Root", -1 );
    read = reader.ReadClip( document->body, "Walk.anim", root, animation );
    return true;
}

const char* const ClipHeader = "%YAML 1.1\n%TAG !u! tag:unity3d.com,2011:\n--- !u!74 &7400000\nAnimationClip:\n  m_ObjectHideFlags: 0\n  m_Name: Walk\n"
                               "  serializedVersion: 6\n  m_Legacy: 0\n  m_RotationCurves: []\n  m_PositionCurves: []\n  m_ScaleCurves: []\n  m_FloatCurves:\n";
const char* const ClipFooter = "  m_PPtrCurves: []\n  m_SampleRate: 30\n  m_WrapMode: 0\n  m_AnimationClipSettings:\n    serializedVersion: 2\n    m_StartTime: 0\n"
                               "    m_StopTime: 1.5\n    m_LoopTime: 1\n  m_EditorCurves: []\n  m_Events: []\n";

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      TESTS                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

void
PerformUnityHumanoidTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "assetpluginUNITY.Humanoid" );

    GUCEF_TESTFW_TESTCASE( "Blend shapes: the SkinnedMeshRenderer curves of a path become one weights channel with target names, values 0..1 at the union of the key times" )
    try
    {
        CORE::CString text = ClipHeader;
        const CORE::CString smile[ 2 ] = { Key( "0", "0", "100", "100" ), Key( "1", "100", "100", "100" ) };
        const CORE::CString blink[ 1 ] = { Key( "0", "50", "0", "0" ) };
        const char* k1[ 2 ] = { smile[ 0 ].C_String(), smile[ 1 ].C_String() };
        const char* k2[ 1 ] = { blink[ 0 ].C_String() };
        text += ShapeCurve( "blendShape.Smile", k1, 2 ) + ShapeCurve( "blendShape.Blink", k2, 1 ) + ClipFooter;

        CAssetScene scene;
        CConversionReport report;
        CAssetAnimation animation;
        bool read = false;
        ASSERT_TRUE( ReadClipText( text, scene, report, animation, read ) );
        ASSERT_TRUE( read && 1 == animation.channels.size() );
        ASSERT_TRUE( 0 == CountItems( report, REPORTITEM_SKIPPED, "blendShape" ) );
        if ( 1 == animation.channels.size() )
        {
            const CAssetAnimationChannel& channel = animation.channels[ 0 ];
            ASSERT_TRUE( ANIMATIONPATH_WEIGHTS == channel.path && ANIMATIONINTERPOLATION_LINEAR == channel.interpolation );
            ASSERT_TRUE( "Body" == scene.nodes[ channel.targetNode ].name );
            ASSERT_TRUE( 2 == channel.targetNames.size() && "Smile" == channel.targetNames[ 0 ] && "Blink" == channel.targetNames[ 1 ] );
            ASSERT_TRUE( 2 == channel.times.size() && 4 == channel.values.size() );
            if ( 2 == channel.times.size() && 4 == channel.values.size() )
            {
                ASSERT_TRUE( Near( channel.times[ 1 ], 1.0f ) );
                ASSERT_TRUE( Near( channel.values[ 0 ], 0.0f ) && Near( channel.values[ 1 ], 0.5f ) && Near( channel.values[ 2 ], 1.0f ) && Near( channel.values[ 3 ], 0.5f ) );
            }
        }
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Humanoid: the muscle curves of a clip go to the rig facts with their Hermite keys; a clip of muscle curves only is read" )
    try
    {
        CORE::CString text = ClipHeader;
        const CORE::CString spineKeys[ 2 ] = { Key( "0", "0", "0", ".5" ), Key( "1.5", ".75", ".5", "0" ) };
        const CORE::CString rootKeys[ 2 ] = { Key( "0", "1", "0", "0" ), Key( "1.5", "1.1", "0", "0" ) };
        const CORE::CString stepKeys[ 2 ] = { Key( "0", "-1", "Infinity", "Infinity" ), Key( ".5", "1", "Infinity", "Infinity" ) };
        const CORE::CString weightedKeys[ 2 ] = { Key( "0", ".2", "0", "0", "3" ), Key( "1", ".4", "0", "0", "3" ) };
        const char* k1[ 2 ] = { spineKeys[ 0 ].C_String(), spineKeys[ 1 ].C_String() };
        const char* k2[ 2 ] = { rootKeys[ 0 ].C_String(), rootKeys[ 1 ].C_String() };
        const char* k3[ 2 ] = { stepKeys[ 0 ].C_String(), stepKeys[ 1 ].C_String() };
        const char* k4[ 2 ] = { weightedKeys[ 0 ].C_String(), weightedKeys[ 1 ].C_String() };
        text += MuscleCurve( "Spine Front-Back", k1, 2 );
        text += MuscleCurve( "RootT.y", k2, 2 );
        text += MuscleCurve( "LeftHand.Index.1 Stretched", k3, 2 );
        text += MuscleCurve( "Left Arm Down-Up", k4, 2 );
        text += ClipFooter;

        CAssetScene scene;
        CConversionReport report;
        CAssetAnimation animation;
        bool read = false;
        ASSERT_TRUE( ReadClipText( text, scene, report, animation, read ) );
        ASSERT_TRUE( read && animation.channels.empty() );
        ASSERT_TRUE( 0 == CountItems( report, REPORTITEM_SKIPPED, "humanoid" ) && 0 == CountItems( report, REPORTITEM_WARNING, "animates no transform" ) );
        ASSERT_TRUE( CountItems( report, REPORTITEM_APPROXIMATION, "weighted tangents" ) >= 1 );

        const CORE::CDataNode* clips = CUnityHumanoidFacts::FindClips( scene );
        ASSERT_TRUE( GUCEF_NULL != clips && 1 == clips->GetNrOfDirectChildNodes() );
        if ( GUCEF_NULL != clips && 1 == clips->GetNrOfDirectChildNodes() )
        {
            const CORE::CDataNode& clip = *(*clips->ConstBegin());
            ASSERT_TRUE( "Walk" == clip.GetAttributeValueOrChildValueByName( "name" ).AsString() );
            ASSERT_TRUE( Near( clip.GetAttributeValueOrChildValueByName( "sampleRate" ).AsFloat32( 0.0f, true ), 30.0f ) );
            ASSERT_TRUE( clip.GetAttributeValueOrChildValueByName( "loop" ).AsBool( false, true ) );
            ASSERT_TRUE( Near( clip.GetAttributeValueOrChildValueByName( "stop" ).AsFloat32( 0.0f, true ), 1.5f ) );
            ASSERT_TRUE( GUCEF_NULL == clip.FindChild( "animation" ) && clip.GetAttributeValueOrChildValueByName( "animation" ).AsString().IsNULLOrEmpty() );
            ASSERT_TRUE( 4 == clip.FindChild( "curves" )->GetNrOfDirectChildNodes() );

            TNumbers numbers;
            const CORE::CDataNode* curve = FindCurve( clip, "Spine Front-Back" );
            ASSERT_TRUE( GUCEF_NULL != curve );
            if ( GUCEF_NULL != curve )
            {
                ReadNumbers( curve->FindChild( "times" ), numbers );
                ASSERT_TRUE( 2 == numbers.size() && Near( numbers[ 1 ], 1.5f ) );
                ReadNumbers( curve->FindChild( "values" ), numbers );
                ASSERT_TRUE( 2 == numbers.size() && Near( numbers[ 1 ], 0.75f ) );
                ReadNumbers( curve->FindChild( "outSlopes" ), numbers );
                ASSERT_TRUE( 2 == numbers.size() && Near( numbers[ 0 ], 0.5f ) );
                ReadNumbers( curve->FindChild( "inSlopes" ), numbers );
                ASSERT_TRUE( 2 == numbers.size() && Near( numbers[ 1 ], 0.5f ) );
                ASSERT_TRUE( GUCEF_NULL == curve->FindChild( "stepped" ) && !curve->GetAttributeValueOrChildValueByName( "weighted" ).AsBool( false, true ) );
            }
            curve = FindCurve( clip, "LeftHand.Index.1 Stretched" );
            ASSERT_TRUE( GUCEF_NULL != curve );
            if ( GUCEF_NULL != curve )
            {
                ReadNumbers( curve->FindChild( "stepped" ), numbers );
                ASSERT_TRUE( 2 == numbers.size() && 0.0f == numbers[ 0 ] && 1.0f == numbers[ 1 ] );
                ReadNumbers( curve->FindChild( "outSlopes" ), numbers );
                ASSERT_TRUE( 2 == numbers.size() && 0.0f == numbers[ 0 ] );
            }
            curve = FindCurve( clip, "Left Arm Down-Up" );
            ASSERT_TRUE( GUCEF_NULL != curve && curve->GetAttributeValueOrChildValueByName( "weighted" ).AsBool( false, true ) );
            ASSERT_TRUE( GUCEF_NULL != FindCurve( clip, "RootT.y" ) );
        }

        // the conversion step makes a role space clip of what the reader kept
        MakeWorkFolder( "humanoidclip" );
        report.SelectAsset( "Walk.anim" );
        ASSERT_TRUE( CAssetAnimationExporter::AppliesTo( scene ) );
        ASSERT_TRUE( CAssetAnimationExporter::Export( scene, "work/humanoidclip", "Walk.anim", "rec", report ) );
        const CORE::CDataNode* facts = scene.rig.FindChild( CAssetAnimationExporter::FactsName );
        ASSERT_TRUE( GUCEF_NULL != facts && GUCEF_NULL != facts->FindChild( "clips" ) && 1 == facts->FindChild( "clips" )->GetNrOfDirectChildNodes() );
        if ( GUCEF_NULL != facts && GUCEF_NULL != facts->FindChild( "clips" ) && 1 == facts->FindChild( "clips" )->GetNrOfDirectChildNodes() )
        {
            const CORE::CDataNode& made = *(*facts->FindChild( "clips" )->ConstBegin());
            ASSERT_TRUE( "role" == made.GetAttributeValueOrChildValueByName( "space" ).AsString() );
            ASSERT_TRUE( "muscle" == made.GetAttributeValueOrChildValueByName( "source" ).AsString() );
            ASSERT_TRUE( Near( made.GetAttributeValueOrChildValueByName( "lengthS" ).AsFloat32( 0.0f, true ), 1.5f, 1e-3f ) );
            // the spine, the arm and the finger as rotations, the body position as the root
            ASSERT_TRUE( made.GetAttributeValueOrChildValueByName( "tracks" ).AsUInt32( 0, true ) >= 4 );
        }
        ASSERT_TRUE( CountItems( report, REPORTITEM_APPROXIMATION, "without an avatar" ) >= 1 );

        // an infinite in slope holds the key before it
        {
            const CORE::CString first = Key( "0", "0", "0", "0" );
            const CORE::CString second = Key( ".5", "1", "Infinity", "0" );
            const char* keys[ 2 ] = { first.C_String(), second.C_String() };
            CAssetScene heldScene;
            CConversionReport heldReport;
            ASSERT_TRUE( ReadClipText( CORE::CString( ClipHeader ) + MuscleCurve( "Spine Front-Back", keys, 2 ) + ClipFooter, heldScene, heldReport, animation, read ) );
            const CORE::CDataNode* held = CUnityHumanoidFacts::FindClips( heldScene );
            ASSERT_TRUE( read && GUCEF_NULL != held && 1 == held->GetNrOfDirectChildNodes() );
            if ( GUCEF_NULL != held && 1 == held->GetNrOfDirectChildNodes() )
            {
                const CORE::CDataNode* curve = FindCurve( *(*held->ConstBegin()), "Spine Front-Back" );
                TNumbers numbers;
                ASSERT_TRUE( GUCEF_NULL != curve );
                if ( GUCEF_NULL != curve )
                    ReadNumbers( curve->FindChild( "stepped" ), numbers );
                ASSERT_TRUE( 1 == numbers.size() && 0.0f == numbers[ 0 ] );
            }
        }

        // a clip with transform curves and muscle curves: both, and the entry names the animation
        CORE::CString mixed = CORE::CString( ClipHeader ).ReplaceSubstr( "  m_PositionCurves: []\n",
            "  m_PositionCurves:\n  - curve:\n      serializedVersion: 2\n      m_Curve:\n" + Key( "0", "0", "0", "0" ).ReplaceSubstr( "value: 0", "value: {x: 0, y: 0, z: 0}" )
                .ReplaceSubstr( "inSlope: 0", "inSlope: {x: 0, y: 0, z: 0}" ).ReplaceSubstr( "outSlope: 0", "outSlope: {x: 0, y: 0, z: 0}" ) +
            "      m_PreInfinity: 2\n      m_PostInfinity: 2\n      m_RotationOrder: 4\n    path: Prop\n" );
        mixed += MuscleCurve( "Spine Front-Back", k1, 2 );
        mixed += ClipFooter;
        CAssetScene mixedScene;
        CConversionReport mixedReport;
        ASSERT_TRUE( ReadClipText( mixed, mixedScene, mixedReport, animation, read ) );
        ASSERT_TRUE( read && 1 == animation.channels.size() );
        clips = CUnityHumanoidFacts::FindClips( mixedScene );
        ASSERT_TRUE( GUCEF_NULL != clips && 1 == clips->GetNrOfDirectChildNodes() );
        if ( GUCEF_NULL != clips && 1 == clips->GetNrOfDirectChildNodes() )
            ASSERT_TRUE( "Walk" == (*clips->ConstBegin())->GetAttributeValueOrChildValueByName( "animation" ).AsString() );

        // a clip with neither is still refused
        CAssetScene emptyScene;
        CConversionReport emptyReport;
        ASSERT_TRUE( ReadClipText( CORE::CString( ClipHeader ) + ClipFooter, emptyScene, emptyReport, animation, read ) );
        ASSERT_FALSE( read );
        ASSERT_TRUE( GUCEF_NULL == CUnityHumanoidFacts::FindClips( emptyScene ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Humanoid: the human description of a model's .meta gives role hints and the avatar with its own limits and pose" )
    try
    {
        const CORE::CString meta =
            "fileFormatVersion: 2\nguid: 0123456789abcdef0123456789abcdef\nModelImporter:\n  serializedVersion: 19301\n  animationType: 3\n"
            "  humanDescription:\n    serializedVersion: 3\n    human:\n"
            "    - boneName: mixamorig:Hips\n      humanName: Hips\n      limit:\n        min: {x: 0, y: 0, z: 0}\n        max: {x: 0, y: 0, z: 0}\n"
            "        value: {x: 0, y: 0, z: 0}\n        length: 0\n        modified: 0\n"
            "    - boneName: mixamorig:LeftForeArm\n      humanName: LeftLowerArm\n      limit:\n        min: {x: -90, y: 0, z: -70}\n"
            "        max: {x: 90, y: 0, z: 85}\n        value: {x: 0, y: 0, z: -20}\n        length: .25\n        modified: 1\n"
            "    - boneName: mixamorig:LeftHandThumb1\n      humanName: Left Thumb Proximal\n      limit:\n        min: {x: 0, y: -25, z: -20}\n"
            "        max: {x: 0, y: 25, z: 20}\n        value: {x: 0, y: 0, z: 0}\n        length: 0\n        modified: 0\n"
            "    skeleton:\n    - name: Knight(Clone)\n      parentName: \n      position: {x: 0, y: 0, z: 0}\n      rotation: {x: 0, y: 0, z: 0, w: 1}\n"
            "      scale: {x: 1, y: 1, z: 1}\n    - name: mixamorig:Hips\n      parentName: Knight(Clone)\n      position: {x: 0, y: 1.02, z: .01}\n"
            "      rotation: {x: 0, y: 0, z: 0, w: 1}\n      scale: {x: 1, y: 1, z: 1}\n"
            "    armTwist: .5\n    foreArmTwist: .5\n    upperLegTwist: .5\n    legTwist: .5\n    armStretch: .05\n    legStretch: .05\n"
            "    feetSpacing: 0\n    rootMotionBoneName: \n    hasTranslationDoF: 0\n";
        CUnityMeta parsed;
        CORE::CString problem;
        ASSERT_TRUE( parsed.Parse( meta, problem ) && 3 == parsed.animationType );
        const CORE::CDataNode* importer = parsed.root.FindChild( parsed.importerType );
        ASSERT_TRUE( GUCEF_NULL != importer );
        const CORE::CDataNode missing( "ModelImporter", GUCEF_DATATYPE_OBJECT );
        const CORE::CDataNode& importerNode = GUCEF_NULL != importer ? *importer : missing;

        CAssetScene scene;
        ASSERT_TRUE( 3 == CUnityHumanoidFacts::ReadHumanDescription( importerNode, scene, GUCEF_NULL, "Knight.fbx" ) );
        const CORE::CDataNode* roles = scene.rig.FindChild( "roles" );
        ASSERT_TRUE( GUCEF_NULL != roles && 3 == roles->GetAttCount() );
        if ( GUCEF_NULL != roles )
        {
            ASSERT_TRUE( "Hips" == roles->GetAttributeValueOrChildValueByName( "mixamorig:Hips" ).AsString() );
            ASSERT_TRUE( "LeftLowerArm" == roles->GetAttributeValueOrChildValueByName( "mixamorig:LeftForeArm" ).AsString() );
            ASSERT_TRUE( "LeftThumbProximal" == roles->GetAttributeValueOrChildValueByName( "mixamorig:LeftHandThumb1" ).AsString() );
        }
        const CORE::CDataNode* avatar = CUnityHumanoidFacts::FindAvatar( scene );
        ASSERT_TRUE( GUCEF_NULL != avatar );
        if ( GUCEF_NULL != avatar )
        {
            ASSERT_TRUE( "unity" == avatar->GetAttributeValueOrChildValueByName( "space" ).AsString() );
            ASSERT_TRUE( Near( avatar->GetAttributeValueOrChildValueByName( "armTwist" ).AsFloat32( 0.0f, true ), 0.5f ) );
            ASSERT_TRUE( Near( avatar->GetAttributeValueOrChildValueByName( "legStretch" ).AsFloat32( 0.0f, true ), 0.05f ) );
            ASSERT_FALSE( avatar->GetAttributeValueOrChildValueByName( "hasTranslationDoF" ).AsBool( true, true ) );
            // only the limits that differ from the defaults
            const CORE::CDataNode* hips = FindBone( *avatar, "Hips" );
            const CORE::CDataNode* forearm = FindBone( *avatar, "LeftLowerArm" );
            ASSERT_TRUE( GUCEF_NULL != hips && GUCEF_NULL == hips->FindChild( "limit" ) );
            ASSERT_TRUE( GUCEF_NULL != forearm && GUCEF_NULL != forearm->FindChild( "limit" ) );
            if ( GUCEF_NULL != forearm && GUCEF_NULL != forearm->FindChild( "limit" ) )
            {
                const CORE::CDataNode& limit = *forearm->FindChild( "limit" );
                TNumbers numbers;
                ReadNumbers( limit.FindChild( "min" ), numbers );
                ASSERT_TRUE( 3 == numbers.size() && Near( numbers[ 0 ], -90.0f ) && Near( numbers[ 2 ], -70.0f ) );
                ReadNumbers( limit.FindChild( "max" ), numbers );
                ASSERT_TRUE( 3 == numbers.size() && Near( numbers[ 2 ], 85.0f ) );
                ReadNumbers( limit.FindChild( "center" ), numbers );
                ASSERT_TRUE( 3 == numbers.size() && Near( numbers[ 2 ], -20.0f ) );
                ASSERT_TRUE( Near( limit.GetAttributeValueOrChildValueByName( "length" ).AsFloat32( 0.0f, true ), 0.25f ) );
            }
            // the pose of the avatar
            const CORE::CDataNode* skeleton = avatar->FindChild( "skeleton" );
            ASSERT_TRUE( GUCEF_NULL != skeleton && 2 == skeleton->GetNrOfDirectChildNodes() );
            if ( GUCEF_NULL != skeleton && 2 == skeleton->GetNrOfDirectChildNodes() )
            {
                CORE::CDataNode::const_iterator second = skeleton->ConstBegin();
                ++second;
                ASSERT_TRUE( "mixamorig:Hips" == (*second)->GetAttributeValueOrChildValueByName( "name" ).AsString() );
                ASSERT_TRUE( "Knight(Clone)" == (*second)->GetAttributeValueOrChildValueByName( "parent" ).AsString() );
                TNumbers numbers;
                ReadNumbers( (*second)->FindChild( "position" ), numbers );
                ASSERT_TRUE( 3 == numbers.size() && Near( numbers[ 1 ], 1.02f ) );
                ReadNumbers( (*second)->FindChild( "rotation" ), numbers );
                ASSERT_TRUE( 4 == numbers.size() && Near( numbers[ 3 ], 1.0f ) );
            }
        }

        // older files mark their own limits with useDefaultValues; reading again replaces the avatar
        const CORE::CString older = meta.ReplaceSubstr( "        modified: 1\n", "        useDefaultValues: 0\n" ).ReplaceSubstr( "        modified: 0\n", "        useDefaultValues: 1\n" );
        CUnityMeta olderMeta;
        ASSERT_TRUE( olderMeta.Parse( older, problem ) );
        ASSERT_TRUE( 3 == CUnityHumanoidFacts::ReadHumanDescription( *olderMeta.root.FindChild( olderMeta.importerType ), scene, GUCEF_NULL, "Knight.fbx" ) );
        avatar = CUnityHumanoidFacts::FindAvatar( scene );
        ASSERT_TRUE( GUCEF_NULL != avatar && 1 == scene.rig.FindChild( CUnityHumanoidFacts::MemberName )->GetNrOfDirectChildNodes() );
        if ( GUCEF_NULL != avatar )
        {
            ASSERT_TRUE( GUCEF_NULL != FindBone( *avatar, "LeftLowerArm" ) && GUCEF_NULL != FindBone( *avatar, "LeftLowerArm" )->FindChild( "limit" ) );
            ASSERT_TRUE( GUCEF_NULL == FindBone( *avatar, "Left Thumb Proximal" )->FindChild( "limit" ) );
        }

        // a model without a human description
        CAssetScene plain;
        CORE::CDataNode noDescription( "ModelImporter", GUCEF_DATATYPE_OBJECT );
        ASSERT_TRUE( 0 == CUnityHumanoidFacts::ReadHumanDescription( noDescription, plain, GUCEF_NULL, "Prop.fbx" ) );
        ASSERT_TRUE( GUCEF_NULL == plain.rig.FindChild( "roles" ) && GUCEF_NULL == CUnityHumanoidFacts::FindAvatar( plain ) );
        ASSERT_TRUE( "LeftLittleDistal" == CUnityHumanoidFacts::ToRoleId( "Left Little Distal" ) && "UpperChest" == CUnityHumanoidFacts::ToRoleId( "UpperChest" ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/
