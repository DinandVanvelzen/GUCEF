/*
 *  assetpluginUNITY: the facts of Unity humanoid rigs and clips in the intermediate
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

#ifndef ASSETCONVERTERLIB_CASSETSCENE_H
#include "AssetConverterLib_CAssetScene.h"
#define ASSETCONVERTERLIB_CASSETSCENE_H
#endif /* ASSETCONVERTERLIB_CASSETSCENE_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNITY_CUNITYYAMLREADER_H
#include "assetpluginUNITY_CUnityYamlReader.h"
#define GUCEF_ASSETPLUGIN_UNITY_CUNITYYAMLREADER_H
#endif /* GUCEF_ASSETPLUGIN_UNITY_CUNITYYAMLREADER_H ? */

#include "assetpluginUNITY_CUnityHumanoidFacts.h"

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
//      GLOBAL VARS                                                        //
//                                                                         //
//-------------------------------------------------------------------------*/

const char* const CUnityHumanoidFacts::MemberName = "humanoid";

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

inline bool
IsFiniteValue( Float32 value )
{
    return value == value && value < 1e30f && value > -1e30f;
}

/** Replaces the member 'name' of 'node' with an array of the numbers */
void
WriteNumbers( CORE::CDataNode& node, const char* name, const Float32* values, UInt32 count )
{
    CORE::CDataNode* array = node.FindOrAddChild( name, GUCEF_DATATYPE_ARRAY );
    array->Clear();
    array->SetName( name );
    array->SetNodeType( GUCEF_DATATYPE_ARRAY );
    for ( UInt32 i=0; i<count; ++i )
    {
        CORE::CDataNode* element = array->AddChild( CORE::CString::Empty, GUCEF_DATATYPE_FLOAT32 );
        element->SetValue( CORE::CVariant( IsFiniteValue( values[ i ] ) ? values[ i ] : 0.0f ) );
    }
}

/** A vector or quaternion member of a YAML mapping as numbers; false when it is not there */
bool
CopyComponents( const CORE::CDataNode& mapping, const char* key, const char* components, CORE::CDataNode& out, const char* name )
{
    Float32 values[ 4 ] = { 0.0f, 0.0f, 0.0f, 0.0f };
    if ( !CUnityYamlReader::GetComponents( mapping, key, components, values ) )
        return false;
    UInt32 count = 0;
    while ( '\0' != components[ count ] && count < 4 )
        ++count;
    WriteNumbers( out, name, values, count );
    return true;
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CORE::CString
CUnityHumanoidFacts::ToRoleId( const CORE::CString& humanName )
{GUCEF_TRACE;

    return humanName.RemoveChar( ' ' );
}

/*-------------------------------------------------------------------------*/

UInt32
CUnityHumanoidFacts::ReadHumanDescription( const CORE::CDataNode& importer       ,
                                           ASSETCONVERTER::CAssetScene& scene    ,
                                           CUnityProject* project                ,
                                           const CORE::CString& subject          )
{GUCEF_TRACE;

    const CORE::CDataNode* description = importer.FindChild( "humanDescription" );
    if ( GUCEF_NULL == description )
        return 0;
    CUnityYamlReader::TNodeList human;
    CUnityYamlReader::GetItems( description->FindChild( "human" ), human );
    if ( human.empty() )
        return 0;

    CORE::CDataNode* roles = scene.m_rig.FindOrAddChild( "roles", GUCEF_DATATYPE_OBJECT );
    CORE::CDataNode* humanoid = scene.m_rig.FindOrAddChild( MemberName, GUCEF_DATATYPE_OBJECT );
    while ( GUCEF_NULL != humanoid->FindChild( "avatar" ) )
        humanoid->DelChild( "avatar" );
    CORE::CDataNode* avatar = humanoid->AddChild( "avatar", GUCEF_DATATYPE_OBJECT );
    avatar->SetAttribute( "source", CORE::CString( "unity" ) );
    avatar->SetAttribute( "space", CORE::CString( "unity" ) );

    // the human bones: the role hints, and the limits that are not the defaults
    CORE::CDataNode* bones = avatar->AddChild( "bones", GUCEF_DATATYPE_ARRAY );
    UInt32 mapped = 0;
    UInt32 ownLimits = 0;
    for ( size_t i=0; i<human.size(); ++i )
    {
        const CORE::CDataNode& item = *human[ i ];
        const CORE::CString bone = CUnityYamlReader::GetString( item, "boneName" );
        const CORE::CString humanName = CUnityYamlReader::GetString( item, "humanName" );
        if ( bone.IsNULLOrEmpty() || humanName.IsNULLOrEmpty() )
            continue;
        const CORE::CString role = ToRoleId( humanName );
        roles->SetAttribute( bone, role );
        CORE::CDataNode* entry = bones->AddChild( CORE::CString::Empty, GUCEF_DATATYPE_OBJECT );
        entry->SetAttribute( "bone", bone );
        entry->SetAttribute( "human", humanName );
        entry->SetAttribute( "role", role );
        ++mapped;

        // the limits apply when they are marked as changed ("modified", older files "useDefaultValues: 0")
        const CORE::CDataNode* limit = item.FindChild( "limit" );
        if ( GUCEF_NULL == limit )
            continue;
        const bool modified = CUnityYamlReader::HasScalar( *limit, "modified" ) ? CUnityYamlReader::GetBool( *limit, "modified", false )
                                                                                 : !CUnityYamlReader::GetBool( *limit, "useDefaultValues", true );
        if ( !modified )
            continue;
        CORE::CDataNode* limits = entry->AddChild( "limit", GUCEF_DATATYPE_OBJECT );
        CopyComponents( *limit, "min", "xyz", *limits, "min" );
        CopyComponents( *limit, "max", "xyz", *limits, "max" );
        if ( !CopyComponents( *limit, "value", "xyz", *limits, "center" ) )
            CopyComponents( *limit, "center", "xyz", *limits, "center" );
        limits->SetAttribute( "length", CUnityYamlReader::GetFloat( *limit, "length", 0.0f ) );
        ++ownLimits;
    }

    // the pose of the avatar
    CUnityYamlReader::TNodeList skeleton;
    CUnityYamlReader::GetItems( description->FindChild( "skeleton" ), skeleton );
    if ( !skeleton.empty() )
    {
        CORE::CDataNode* pose = avatar->AddChild( "skeleton", GUCEF_DATATYPE_ARRAY );
        for ( size_t i=0; i<skeleton.size(); ++i )
        {
            const CORE::CDataNode& item = *skeleton[ i ];
            CORE::CDataNode* entry = pose->AddChild( CORE::CString::Empty, GUCEF_DATATYPE_OBJECT );
            entry->SetAttribute( "name", CUnityYamlReader::GetString( item, "name" ) );
            entry->SetAttribute( "parent", CUnityYamlReader::GetString( item, "parentName" ) );
            CopyComponents( item, "position", "xyz", *entry, "position" );
            CopyComponents( item, "rotation", "xyzw", *entry, "rotation" );
            CopyComponents( item, "scale", "xyz", *entry, "scale" );
        }
    }

    // the settings of the description
    static const char* const numbers[] = { "armTwist", "foreArmTwist", "upperLegTwist", "legTwist", "armStretch", "legStretch", "feetSpacing", "globalScale" };
    for ( size_t n=0; n<sizeof( numbers ) / sizeof( numbers[ 0 ] ); ++n )
        if ( CUnityYamlReader::HasScalar( *description, numbers[ n ] ) )
            avatar->SetAttribute( numbers[ n ], CUnityYamlReader::GetFloat( *description, numbers[ n ], 0.0f ) );
    if ( CUnityYamlReader::HasScalar( *description, "hasTranslationDoF" ) )
        avatar->SetAttribute( "hasTranslationDoF", CUnityYamlReader::GetBool( *description, "hasTranslationDoF", false ) );
    const CORE::CString rootMotionBone = CUnityYamlReader::GetString( *description, "rootMotionBoneName" );
    if ( !rootMotionBone.IsNULLOrEmpty() )
        avatar->SetAttribute( "rootMotionBone", rootMotionBone );

    if ( GUCEF_NULL != project )
        project->Info( subject, "the humanoid avatar maps " + CORE::UInt32ToString( mapped ) + " bone(s) to human bones (role hints)" +
                       ( ownLimits > 0 ? ", " + CORE::UInt32ToString( ownLimits ) + " with limits of their own" : CORE::CString::Empty ) );
    return mapped;
}

/*-------------------------------------------------------------------------*/

CORE::CDataNode*
CUnityHumanoidFacts::AddClip( ASSETCONVERTER::CAssetScene& scene, const CORE::CString& name )
{GUCEF_TRACE;

    CORE::CDataNode* humanoid = scene.m_rig.FindOrAddChild( MemberName, GUCEF_DATATYPE_OBJECT );
    CORE::CDataNode* clips = humanoid->FindOrAddChild( "clips", GUCEF_DATATYPE_ARRAY );
    CORE::CDataNode* clip = clips->AddChild( CORE::CString::Empty, GUCEF_DATATYPE_OBJECT );
    clip->SetAttribute( "name", name );
    clip->AddChild( "curves", GUCEF_DATATYPE_ARRAY );
    return clip;
}

/*-------------------------------------------------------------------------*/

bool
CUnityHumanoidFacts::AddCurve( CORE::CDataNode& clip                 ,
                               const CORE::CString& name             ,
                               const TFloatVector& times             ,
                               const TFloatVector& values            ,
                               const TFloatVector& inSlopes          ,
                               const TFloatVector& outSlopes         ,
                               bool weighted                         )
{GUCEF_TRACE;

    const size_t keys = times.size();
    if ( 0 == keys || values.size() != keys || inSlopes.size() != keys || outSlopes.size() != keys )
        return false;
    CORE::CDataNode* curves = clip.FindOrAddChild( "curves", GUCEF_DATATYPE_ARRAY );
    CORE::CDataNode* curve = curves->AddChild( CORE::CString::Empty, GUCEF_DATATYPE_OBJECT );
    curve->SetAttribute( "name", name );
    WriteNumbers( *curve, "times", &times[ 0 ], (UInt32) keys );
    WriteNumbers( *curve, "values", &values[ 0 ], (UInt32) keys );
    WriteNumbers( *curve, "inSlopes", &inSlopes[ 0 ], (UInt32) keys );
    WriteNumbers( *curve, "outSlopes", &outSlopes[ 0 ], (UInt32) keys );
    TFloatVector stepped;
    for ( size_t k=0; k<keys; ++k )
        if ( !IsFiniteValue( outSlopes[ k ] ) || ( k+1 < keys && !IsFiniteValue( inSlopes[ k+1 ] ) ) )
            stepped.push_back( (Float32) k );
    if ( !stepped.empty() )
        WriteNumbers( *curve, "stepped", &stepped[ 0 ], (UInt32) stepped.size() );
    if ( weighted )
        curve->SetAttribute( "weighted", true );
    return true;
}

/*-------------------------------------------------------------------------*/

const CORE::CDataNode*
CUnityHumanoidFacts::FindClips( const ASSETCONVERTER::CAssetScene& scene )
{GUCEF_TRACE;

    const CORE::CDataNode* humanoid = scene.m_rig.FindChild( MemberName );
    return GUCEF_NULL != humanoid ? humanoid->FindChild( "clips" ) : GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

const CORE::CDataNode*
CUnityHumanoidFacts::FindAvatar( const ASSETCONVERTER::CAssetScene& scene )
{GUCEF_TRACE;

    const CORE::CDataNode* humanoid = scene.m_rig.FindChild( MemberName );
    return GUCEF_NULL != humanoid ? humanoid->FindChild( "avatar" ) : GUCEF_NULL;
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
