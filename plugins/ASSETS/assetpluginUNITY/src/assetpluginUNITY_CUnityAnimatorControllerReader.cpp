/*
 *  assetpluginUNITY: the reader of Unity AnimatorControllers (.controller) and AnimatorOverrideControllers (.overridecontroller)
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

#ifndef ASSETCONVERTERLIB_CVFSPATHS_H
#include "AssetConverterLib_CVfsPaths.h"
#define ASSETCONVERTERLIB_CVFSPATHS_H
#endif /* ASSETCONVERTERLIB_CVFSPATHS_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNITY_CUNITYYAMLREADER_H
#include "assetpluginUNITY_CUnityYamlReader.h"
#define GUCEF_ASSETPLUGIN_UNITY_CUNITYYAMLREADER_H
#endif /* GUCEF_ASSETPLUGIN_UNITY_CUNITYYAMLREADER_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNITY_CUNITYMETA_H
#include "assetpluginUNITY_CUnityMeta.h"
#define GUCEF_ASSETPLUGIN_UNITY_CUNITYMETA_H
#endif /* GUCEF_ASSETPLUGIN_UNITY_CUNITYMETA_H ? */

#include "assetpluginUNITY_CUnityAnimatorControllerReader.h"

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

typedef CUnityAnimatorController TController;

/** The file ID of a reference mapping ({fileID: 1101, guid: ..}), 0 for none */
Int64
ReferenceId( const CORE::CDataNode* reference )
{GUCEF_TRACE;

    return GUCEF_NULL == reference ? 0 : CUnityYamlReader::GetInt64( *reference, "fileID", 0 );
}

/*-------------------------------------------------------------------------*/

Int64
MemberReferenceId( const CORE::CDataNode& body, const char* member )
{GUCEF_TRACE;

    return ReferenceId( body.FindChild( member ) );
}

/*-------------------------------------------------------------------------*/

/** The last component of a transform path */
CORE::CString
LastComponent( const CORE::CString& path )
{GUCEF_TRACE;

    return ASSETCONVERTER::CVfsPaths::NameOf( path );
}

/*-------------------------------------------------------------------------*/

const char*
ParameterTypeName( Int32 type )
{GUCEF_TRACE;

    switch ( type )
    {
        case TController::PARAMETERTYPE_INT: return "int";
        case TController::PARAMETERTYPE_BOOL: return "bool";
        case TController::PARAMETERTYPE_TRIGGER: return "trigger";
        default: return "float";
    }
}

/*-------------------------------------------------------------------------*/

bool
IsFloatEqual( Float32 a, Float32 b )
{GUCEF_TRACE;

    return fabsf( a - b ) <= 1.0e-6f;
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CUnityAnimatorControllerReader::SMachine::SMachine( void )
    : defaultState( 0 )
    , ownFileIds()
    , ownStates()
    , allStates()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CUnityAnimatorControllerReader::SLayerContext::SLayerContext( void )
    : file( GUCEF_NULL )
    , layer( GUCEF_NULL )
    , machines()
    , states()
    , topMachine( 0 )
    , subject()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CUnityAnimatorControllerReader::CUnityAnimatorControllerReader( CUnityProject& project )
    : m_project( project )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

bool
CUnityAnimatorControllerReader::ReadAsset( const CORE::CString& vfsPath, CUnityAnimatorController& out )
{GUCEF_TRACE;

    const CUnityYamlFile* file = m_project.GetYaml( vfsPath );
    if ( GUCEF_NULL == file )
        return false;
    if ( GUCEF_NULL != file->FindFirstOfClass( 91 ) )
        return ReadController( vfsPath, out );
    const CUnityYamlDocument* overrideDocument = file->FindFirstOfClass( 221 );
    if ( GUCEF_NULL != overrideDocument )
        return ReadOverride( vfsPath, overrideDocument->body, out );
    m_project.Warn( m_project.Describe( vfsPath ), "the file holds no AnimatorController or AnimatorOverrideController" );
    return false;
}

/*-------------------------------------------------------------------------*/

bool
CUnityAnimatorControllerReader::ReadOverride( const CORE::CString& vfsPath, const CORE::CDataNode& body, CUnityAnimatorController& out )
{GUCEF_TRACE;

    const CORE::CString subject = m_project.Describe( vfsPath );
    const CORE::CDataNode* controllerReference = body.FindChild( "m_Controller" );
    const CORE::CString guid = GUCEF_NULL == controllerReference ? CORE::CString::Empty : CUnityYamlReader::GetString( *controllerReference, "guid" );
    CORE::CString basePath;
    if ( guid.IsNULLOrEmpty() || !m_project.ResolveGuid( guid, basePath ) )
    {
        m_project.AddUnresolvedReference( ASSETCONVERTER::CAssetReference::KindDependsOn, guid );
        m_project.Warn( subject, "the controller that the override controller overrides is not in the package" );
        return false;
    }
    m_project.AddReference( ASSETCONVERTER::CAssetReference::KindDependsOn, basePath, guid );
    const CUnityYamlFile* baseFile = m_project.GetYaml( basePath );
    if ( GUCEF_NULL == baseFile || GUCEF_NULL == baseFile->FindFirstOfClass( 91 ) )
    {
        m_project.Warn( subject, "the file that the override controller overrides holds no AnimatorController" );
        return false;
    }
    if ( !ReadController( basePath, out ) )
        return false;

    // the clips: every motion that plays an original clip plays its replacement
    CUnityYamlReader::TNodeList items;
    CUnityYamlReader::GetItems( body.FindChild( "m_Clips" ), items );
    for ( size_t i=0; i<items.size(); ++i )
    {
        TController::SClip original;
        TController::SClip replacement;
        const CORE::CDataNode* originalReference = items[ i ]->FindChild( "m_OriginalClip" );
        const CORE::CDataNode* overrideReference = items[ i ]->FindChild( "m_OverrideClip" );
        if ( GUCEF_NULL == originalReference || GUCEF_NULL == overrideReference || 0 == ReferenceId( overrideReference ) )
            continue;
        original.guid = CUnityYamlReader::GetString( *originalReference, "guid" );
        original.fileId = ReferenceId( originalReference );
        if ( !ResolveClip( overrideReference, replacement ) )
            continue;
        for ( size_t l=0; l<out.layers.size(); ++l )
        {
            for ( size_t s=0; s<out.layers[ l ].states.size(); ++s )
            {
                TController::SState& state = out.layers[ l ].states[ s ];
                if ( !state.hasTree && state.clip.IsSame( original ) )
                    state.clip = replacement;
                for ( size_t c=0; c<state.children.size(); ++c )
                    if ( state.children[ c ].clip.IsSame( original ) )
                        state.children[ c ].clip = replacement;
            }
        }
    }
    const CORE::CString ownName = CUnityYamlReader::GetString( body, "m_Name" );
    out.name = ownName.IsNULLOrEmpty() ? ASSETCONVERTER::CVfsPaths::StemOf( vfsPath ) : ownName;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CUnityAnimatorControllerReader::ReadController( const CORE::CString& vfsPath, CUnityAnimatorController& out )
{GUCEF_TRACE;

    const CUnityYamlFile* file = m_project.GetYaml( vfsPath );
    const CUnityYamlDocument* document = GUCEF_NULL == file ? GUCEF_NULL : file->FindFirstOfClass( 91 );
    if ( GUCEF_NULL == document )
        return false;
    const CORE::CString subject = m_project.Describe( vfsPath );
    const CORE::CDataNode& body = document->body;
    out = CUnityAnimatorController();
    out.name = CUnityYamlReader::GetString( body, "m_Name" );
    if ( out.name.IsNULLOrEmpty() )
        out.name = ASSETCONVERTER::CVfsPaths::StemOf( vfsPath );

    CUnityYamlReader::TNodeList items;
    CUnityYamlReader::GetItems( body.FindChild( "m_AnimatorParameters" ), items );
    for ( size_t i=0; i<items.size(); ++i )
    {
        TController::SParameter parameter;
        parameter.name = CUnityYamlReader::GetString( *items[ i ], "m_Name" );
        parameter.type = CUnityYamlReader::GetInt32( *items[ i ], "m_Type", TController::PARAMETERTYPE_FLOAT );
        if ( parameter.name.IsNULLOrEmpty() )
            continue;
        if ( TController::PARAMETERTYPE_INT == parameter.type )
            parameter.defaultValue = (Float32) CUnityYamlReader::GetInt32( *items[ i ], "m_DefaultInt", 0 );
        else
        if ( TController::PARAMETERTYPE_BOOL == parameter.type || TController::PARAMETERTYPE_TRIGGER == parameter.type )
            parameter.defaultValue = CUnityYamlReader::GetBool( *items[ i ], "m_DefaultBool", false ) ? 1.0f : 0.0f;
        else
        if ( TController::PARAMETERTYPE_FLOAT == parameter.type )
            parameter.defaultValue = CUnityYamlReader::GetFloat( *items[ i ], "m_DefaultFloat", 0.0f );
        else
        {
            m_project.Warn( subject, "the parameter \"" + parameter.name + "\" has an unknown type and is not converted" );
            continue;
        }
        out.parameters.push_back( parameter );
    }

    CUnityYamlReader::GetItems( body.FindChild( "m_AnimatorLayers" ), items );
    for ( size_t l=0; l<items.size(); ++l )
        ReadLayer( *file, *items[ l ], (UInt32) l, subject, out );
    return true;
}

/*-------------------------------------------------------------------------*/

void
CUnityAnimatorControllerReader::ReadMask( const CORE::CDataNode& layerNode, const CORE::CString& subject, CUnityAnimatorController::SLayer& layer )
{GUCEF_TRACE;

    const CORE::CDataNode* reference = layerNode.FindChild( "m_Mask" );
    if ( 0 == ReferenceId( reference ) )
        return;
    const CORE::CString guid = CUnityYamlReader::GetString( *reference, "guid" );
    CORE::CString maskPath;
    if ( guid.IsNULLOrEmpty() || !m_project.ResolveGuid( guid, maskPath ) )
    {
        m_project.AddUnresolvedReference( ASSETCONVERTER::CAssetReference::KindDependsOn, guid, true );
        m_project.Warn( subject, "the AvatarMask of the layer \"" + layer.name + "\" is not in the package: the layer has no mask" );
        return;
    }
    m_project.AddReference( ASSETCONVERTER::CAssetReference::KindDependsOn, maskPath, guid );
    const CUnityYamlFile* file = m_project.GetYaml( maskPath );
    const CUnityYamlDocument* document = GUCEF_NULL == file ? GUCEF_NULL : file->FindFirstOfClass( 319 );
    if ( GUCEF_NULL == document )
    {
        m_project.Warn( subject, "the AvatarMask of the layer \"" + layer.name + "\" cannot be read: the layer has no mask" );
        return;
    }
    CUnityYamlReader::TNodeList elements;
    CUnityYamlReader::GetItems( document->body.FindChild( "m_Elements" ), elements );
    for ( size_t e=0; e<elements.size(); ++e )
    {
        const CORE::CString path = CUnityYamlReader::GetString( *elements[ e ], "m_Path" );
        if ( !path.IsNULLOrEmpty() && CUnityYamlReader::GetFloat( *elements[ e ], "m_Weight", 1.0f ) > 0.0f )
            layer.maskBones.push_back( LastComponent( path ) );
    }
}

/*-------------------------------------------------------------------------*/

void
CUnityAnimatorControllerReader::ReadLayer( const CUnityYamlFile& file, const CORE::CDataNode& layerNode, UInt32 index, const CORE::CString& subject, CUnityAnimatorController& out )
{GUCEF_TRACE;

    TController::SLayer layer;
    layer.name = CUnityYamlReader::GetString( layerNode, "m_Name" );
    if ( CUnityYamlReader::GetInt32( layerNode, "m_SyncedLayerIndex", -1 ) >= 0 )
    {
        m_project.Warn( subject, "the layer \"" + layer.name + "\" is synced with another layer: synced layers are not converted" );
        return;
    }
    if ( CUnityYamlReader::GetBool( layerNode, "m_IKPass", false ) )
        m_project.Warn( subject, "the layer \"" + layer.name + "\" has an IK pass: not converted" );
    layer.weight = 0 == index ? 1.0f : CUnityYamlReader::GetFloat( layerNode, "m_DefaultWeight", 0.0f );
    layer.blendingMode = CUnityYamlReader::GetInt32( layerNode, "m_BlendingMode", 0 );
    ReadMask( layerNode, subject, layer );

    SLayerContext context;
    context.file = &file;
    context.layer = &layer;
    context.subject = subject;
    context.topMachine = MemberReferenceId( layerNode, "m_StateMachine" );
    GUCEF::vector< Int32 > all;
    CollectMachine( context, context.topMachine, CORE::CString::Empty, all );
    TMachineMap::const_iterator top = context.machines.find( context.topMachine );
    if ( top != context.machines.end() && !layer.states.empty() )
    {
        TStateMap::const_iterator entry = context.states.find( (*top).second.defaultState );
        layer.entryState = entry != context.states.end() ? (*entry).second : 0;
    }
    ReadTransitions( context, context.topMachine );
    out.layers.push_back( layer );
}

/*-------------------------------------------------------------------------*/

void
CUnityAnimatorControllerReader::CollectMachine( SLayerContext& context, Int64 machineId, const CORE::CString& prefix, GUCEF::vector< Int32 >& all )
{GUCEF_TRACE;

    const CUnityYamlDocument* document = context.file->FindDocument( machineId );
    if ( GUCEF_NULL == document || 1107 != document->classId )
    {
        m_project.Warn( context.subject, "a state machine of the layer \"" + context.layer->name + "\" is not in the file" );
        return;
    }
    const CORE::CDataNode& body = document->body;
    SMachine& machine = context.machines[ machineId ];
    machine.defaultState = MemberReferenceId( body, "m_DefaultState" );

    CUnityYamlReader::TNodeList items;
    CUnityYamlReader::GetItems( body.FindChild( "m_ChildStates" ), items );
    for ( size_t i=0; i<items.size(); ++i )
    {
        const Int64 stateId = MemberReferenceId( *items[ i ], "m_State" );
        const CUnityYamlDocument* stateDocument = context.file->FindDocument( stateId );
        if ( GUCEF_NULL == stateDocument || 1102 != stateDocument->classId )
            continue;
        TController::SState state;
        ReadState( context, stateDocument->body, prefix, state );
        const Int32 stateIndex = (Int32) context.layer->states.size();
        context.layer->states.push_back( state );
        context.states[ stateId ] = stateIndex;
        context.machines[ machineId ].ownFileIds.push_back( stateId );
        context.machines[ machineId ].ownStates.push_back( stateIndex );
        all.push_back( stateIndex );
    }
    CUnityYamlReader::GetItems( body.FindChild( "m_ChildStateMachines" ), items );
    for ( size_t i=0; i<items.size(); ++i )
    {
        const Int64 subId = MemberReferenceId( *items[ i ], "m_StateMachine" );
        const CUnityYamlDocument* subDocument = context.file->FindDocument( subId );
        if ( GUCEF_NULL == subDocument )
            continue;
        GUCEF::vector< Int32 > below;
        CollectMachine( context, subId, prefix + CUnityYamlReader::GetString( subDocument->body, "m_Name" ) + "/", below );
        for ( size_t b=0; b<below.size(); ++b )
            all.push_back( below[ b ] );
    }
    context.machines[ machineId ].allStates = all;
}

/*-------------------------------------------------------------------------*/

void
CUnityAnimatorControllerReader::ReadState( SLayerContext& context, const CORE::CDataNode& body, const CORE::CString& prefix, CUnityAnimatorController::SState& state )
{GUCEF_TRACE;

    state.id = prefix + CUnityYamlReader::GetString( body, "m_Name" );
    state.speed = CUnityYamlReader::GetFloat( body, "m_Speed", 1.0f );
    state.speedParameterActive = CUnityYamlReader::GetBool( body, "m_SpeedParameterActive", false );
    state.speedParameter = CUnityYamlReader::GetString( body, "m_SpeedParameter" );
    state.ikOnFeet = CUnityYamlReader::GetBool( body, "m_IKOnFeet", false );
    const CORE::CString about = "the state \"" + state.id + "\" of the layer \"" + context.layer->name + "\"";
    CUnityYamlReader::TNodeList behaviours;
    CUnityYamlReader::GetItems( body.FindChild( "m_StateMachineBehaviours" ), behaviours );
    if ( !behaviours.empty() )
        m_project.Warn( context.subject, about + " has state machine behaviours: they are scripts and not converted" );
    if ( CUnityYamlReader::GetBool( body, "m_Mirror", false ) || CUnityYamlReader::GetBool( body, "m_MirrorParameterActive", false ) )
        m_project.Warn( context.subject, about + " mirrors its motion: mirroring is not converted" );
    if ( !IsFloatEqual( CUnityYamlReader::GetFloat( body, "m_CycleOffset", 0.0f ), 0.0f ) || CUnityYamlReader::GetBool( body, "m_CycleOffsetParameterActive", false ) )
        m_project.Warn( context.subject, about + " has a cycle offset: not converted" );
    if ( CUnityYamlReader::GetBool( body, "m_TimeParameterActive", false ) )
        m_project.Warn( context.subject, about + " takes its time from a parameter: not converted" );
    ReadMotion( context, body.FindChild( "m_Motion" ), state );
}

/*-------------------------------------------------------------------------*/

bool
CUnityAnimatorControllerReader::ResolveClip( const CORE::CDataNode* reference, CUnityAnimatorController::SClip& clip )
{GUCEF_TRACE;

    if ( GUCEF_NULL == reference )
        return false;
    clip.guid = CUnityYamlReader::GetString( *reference, "guid" );
    clip.fileId = ReferenceId( reference );
    CORE::CString path;
    if ( clip.guid.IsNULLOrEmpty() || !m_project.ResolveGuid( clip.guid, path ) )
    {
        if ( !clip.guid.IsNULLOrEmpty() )
        {
            m_project.AddUnresolvedReference( ASSETCONVERTER::CAssetReference::KindUsesAnimation, clip.guid );
            m_project.Warn( m_project.GetAssetPath(), "a clip of the controller is not in the package (GUID " + clip.guid + ")" );
        }
        return false;
    }
    const CORE::CString extension = ASSETCONVERTER::CVfsPaths::ExtensionOf( path );
    if ( "anim" == extension )
    {
        const CUnityYamlFile* file = m_project.GetYaml( path );
        const CUnityYamlDocument* document = GUCEF_NULL == file ? GUCEF_NULL : file->FindFirstOfClass( 74 );
        if ( GUCEF_NULL == document )
        {
            m_project.Warn( m_project.Describe( path ), "the file holds no AnimationClip" );
            return false;
        }
        clip.name = CUnityYamlReader::GetString( document->body, "m_Name" );
        CUnityYamlReader::TNodeList curves;
        CUnityYamlReader::GetItems( document->body.FindChild( "m_FloatCurves" ), curves );
        for ( size_t c=0; c<curves.size() && !clip.humanoid; ++c )
            clip.humanoid = 95 == CUnityYamlReader::GetInt32( *curves[ c ], "classID", 0 );
    }
    else
    {
        const CUnityMeta* meta = m_project.GetMeta( path );
        CUnityMeta::SIdEntry entry;
        if ( GUCEF_NULL != meta && meta->TryGetIdEntry( clip.fileId, entry ) )
            clip.name = entry.name;
        else
            m_project.Warn( m_project.Describe( path ), "the clip with file ID " + CORE::Int64ToString( clip.fileId ) + " is not in the table of the model: the name of the model is used" );
        clip.humanoid = GUCEF_NULL != meta && 3 == meta->animationType;
    }
    if ( clip.name.IsNULLOrEmpty() )
        clip.name = ASSETCONVERTER::CVfsPaths::StemOf( path );
    clip.path = path;
    m_project.AddReference( ASSETCONVERTER::CAssetReference::KindUsesAnimation, path, clip.guid );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CUnityAnimatorControllerReader::FindFirstClip( SLayerContext& context, const CORE::CDataNode* reference, CUnityAnimatorController::SClip& clip, UInt32 depth )
{GUCEF_TRACE;

    if ( GUCEF_NULL == reference || depth > 8 )
        return false;
    if ( !CUnityYamlReader::GetString( *reference, "guid" ).IsNULLOrEmpty() )
        return ResolveClip( reference, clip );
    const CUnityYamlDocument* tree = context.file->FindDocument( ReferenceId( reference ) );
    if ( GUCEF_NULL == tree || 206 != tree->classId )
        return false;
    CUnityYamlReader::TNodeList children;
    CUnityYamlReader::GetItems( tree->body.FindChild( "m_Childs" ), children );
    for ( size_t c=0; c<children.size(); ++c )
        if ( FindFirstClip( context, children[ c ]->FindChild( "m_Motion" ), clip, depth + 1 ) )
            return true;
    return false;
}

/*-------------------------------------------------------------------------*/

void
CUnityAnimatorControllerReader::ReadMotion( SLayerContext& context, const CORE::CDataNode* reference, CUnityAnimatorController::SState& state )
{GUCEF_TRACE;

    if ( 0 == ReferenceId( reference ) )
        return;
    if ( !CUnityYamlReader::GetString( *reference, "guid" ).IsNULLOrEmpty() )
    {
        ResolveClip( reference, state.clip );
        return;
    }
    const CUnityYamlDocument* tree = context.file->FindDocument( ReferenceId( reference ) );
    if ( GUCEF_NULL != tree && 206 == tree->classId )
    {
        state.hasTree = true;
        ReadBlendTree( context, tree->body, state );
    }
}

/*-------------------------------------------------------------------------*/

void
CUnityAnimatorControllerReader::ReadBlendTree( SLayerContext& context, const CORE::CDataNode& tree, CUnityAnimatorController::SState& state )
{GUCEF_TRACE;

    state.blendType = CUnityYamlReader::GetInt32( tree, "m_BlendType", TController::BLENDTYPE_SIMPLE1D );
    state.blendParameter = CUnityYamlReader::GetString( tree, "m_BlendParameter" );
    state.blendParameterY = CUnityYamlReader::GetString( tree, "m_BlendParameterY" );
    state.automaticThresholds = CUnityYamlReader::GetBool( tree, "m_UseAutomaticThresholds", false );
    state.minThreshold = CUnityYamlReader::GetFloat( tree, "m_MinThreshold", 0.0f );
    state.maxThreshold = CUnityYamlReader::GetFloat( tree, "m_MaxThreshold", 1.0f );
    CUnityYamlReader::TNodeList children;
    CUnityYamlReader::GetItems( tree.FindChild( "m_Childs" ), children );
    for ( size_t c=0; c<children.size(); ++c )
    {
        TController::SBlendChild child;
        const CORE::CDataNode* motion = children[ c ]->FindChild( "m_Motion" );
        if ( 0 == ReferenceId( motion ) )
            continue;
        if ( CUnityYamlReader::GetString( *motion, "guid" ).IsNULLOrEmpty() )
        {
            m_project.Approximate( context.subject, "the blend tree of the state \"" + state.id + "\" holds a blend tree: the first clip of it is used" );
            FindFirstClip( context, motion, child.clip, 0 );
        }
        else
            ResolveClip( motion, child.clip );
        child.threshold = CUnityYamlReader::GetFloat( *children[ c ], "m_Threshold", 0.0f );
        CUnityYamlReader::GetComponents( *children[ c ], "m_Position", "xy", child.position );
        child.timeScale = CUnityYamlReader::GetFloat( *children[ c ], "m_TimeScale", 1.0f );
        state.children.push_back( child );
    }
}

/*-------------------------------------------------------------------------*/

void
CUnityAnimatorControllerReader::ReadTransitions( SLayerContext& context, Int64 machineId )
{GUCEF_TRACE;

    const CUnityYamlDocument* document = context.file->FindDocument( machineId );
    TMachineMap::const_iterator found = context.machines.find( machineId );
    if ( GUCEF_NULL == document || found == context.machines.end() )
        return;
    const SMachine machine = (*found).second;
    const CORE::CDataNode& body = document->body;

    for ( size_t s=0; s<machine.ownFileIds.size(); ++s )
    {
        const CUnityYamlDocument* stateDocument = context.file->FindDocument( machine.ownFileIds[ s ] );
        if ( GUCEF_NULL == stateDocument )
            continue;
        GUCEF::vector< Int32 > from;
        from.push_back( machine.ownStates[ s ] );
        AddTransitionsOfReferences( context, stateDocument->body.FindChild( "m_Transitions" ), from );
    }

    // Any State of the top machine starts anywhere, that of a sub machine in the states of that machine
    GUCEF::vector< Int32 > any;
    if ( machineId == context.topMachine )
        any.push_back( -1 );
    else
        any = machine.allStates;
    AddTransitionsOfReferences( context, body.FindChild( "m_AnyStateTransitions" ), any );

    // the transitions that start at a sub state machine start in each of its states
    CUnityYamlReader::TNodeList pairs;
    CUnityYamlReader::GetItems( body.FindChild( "m_StateMachineTransitions" ), pairs );
    for ( size_t p=0; p<pairs.size(); ++p )
    {
        TMachineMap::const_iterator source = context.machines.find( MemberReferenceId( *pairs[ p ], "first" ) );
        if ( source != context.machines.end() )
            AddTransitionsOfReferences( context, pairs[ p ]->FindChild( "second" ), (*source).second.allStates );
    }

    CUnityYamlReader::TNodeList entries;
    CUnityYamlReader::GetItems( body.FindChild( "m_EntryTransitions" ), entries );
    if ( entries.size() > 1 || ( !entries.empty() && machineId != context.topMachine ) )
        m_project.Warn( context.subject, "the entry transitions of a state machine of the layer \"" + context.layer->name + "\" are not converted: the default state is the entry" );

    CUnityYamlReader::TNodeList subs;
    CUnityYamlReader::GetItems( body.FindChild( "m_ChildStateMachines" ), subs );
    for ( size_t i=0; i<subs.size(); ++i )
        ReadTransitions( context, MemberReferenceId( *subs[ i ], "m_StateMachine" ) );
}

/*-------------------------------------------------------------------------*/

void
CUnityAnimatorControllerReader::AddTransitionsOfReferences( SLayerContext& context, const CORE::CDataNode* list, const GUCEF::vector< Int32 >& froms )
{GUCEF_TRACE;

    CUnityYamlReader::TNodeList references;
    CUnityYamlReader::GetItems( list, references );
    for ( size_t r=0; r<references.size(); ++r )
    {
        const CUnityYamlDocument* document = context.file->FindDocument( ReferenceId( references[ r ] ) );
        if ( GUCEF_NULL != document )
            AddTransition( context, document->body, froms );
    }
}

/*-------------------------------------------------------------------------*/

void
CUnityAnimatorControllerReader::AddTransition( SLayerContext& context, const CORE::CDataNode& body, const GUCEF::vector< Int32 >& froms )
{GUCEF_TRACE;

    if ( CUnityYamlReader::GetBool( body, "m_Mute", false ) )
        return;
    if ( CUnityYamlReader::GetBool( body, "m_Solo", false ) )
        m_project.Warn( context.subject, "a transition of the layer \"" + context.layer->name + "\" is soloed: solo is an editor setting and not converted" );
    if ( CUnityYamlReader::GetBool( body, "m_IsExit", false ) )
    {
        m_project.Warn( context.subject, "a transition of the layer \"" + context.layer->name + "\" exits a state machine: exit transitions are not converted" );
        return;
    }

    Int32 to = -1;
    const Int64 stateId = MemberReferenceId( body, "m_DstState" );
    if ( 0 != stateId )
    {
        TStateMap::const_iterator state = context.states.find( stateId );
        if ( state != context.states.end() )
            to = (*state).second;
    }
    else
    {
        TMachineMap::const_iterator machine = context.machines.find( MemberReferenceId( body, "m_DstStateMachine" ) );
        if ( machine != context.machines.end() )
        {
            TStateMap::const_iterator state = context.states.find( (*machine).second.defaultState );
            if ( state != context.states.end() )
                to = (*state).second;
            else
            if ( !(*machine).second.allStates.empty() )
                to = (*machine).second.allStates[ 0 ];
        }
    }
    if ( to < 0 )
    {
        m_project.Warn( context.subject, "a transition of the layer \"" + context.layer->name + "\" has no destination state in the file: it is dropped" );
        return;
    }

    TController::STransition transition;
    transition.to = to;
    transition.hasExitTime = CUnityYamlReader::GetBool( body, "m_HasExitTime", false );
    transition.exitTime = CUnityYamlReader::GetFloat( body, "m_ExitTime", 0.0f );
    transition.duration = CUnityYamlReader::GetFloat( body, "m_TransitionDuration", 0.0f );
    transition.fixedDuration = CUnityYamlReader::GetBool( body, "m_HasFixedDuration", true );
    transition.offset = CUnityYamlReader::GetFloat( body, "m_TransitionOffset", 0.0f );
    transition.interruptionSource = CUnityYamlReader::GetInt32( body, "m_InterruptionSource", 0 );
    transition.canTransitionToSelf = CUnityYamlReader::GetBool( body, "m_CanTransitionToSelf", false );
    if ( transition.interruptionSource >= 3 )
        m_project.Approximate( context.subject, "a transition of the layer \"" + context.layer->name + "\" interrupts by both the source and the destination: the order of the two is not kept" );
    CUnityYamlReader::TNodeList conditions;
    CUnityYamlReader::GetItems( body.FindChild( "m_Conditions" ), conditions );
    for ( size_t c=0; c<conditions.size(); ++c )
    {
        TController::SCondition condition;
        condition.mode = CUnityYamlReader::GetInt32( *conditions[ c ], "m_ConditionMode", TController::CONDITION_IF );
        condition.parameter = CUnityYamlReader::GetString( *conditions[ c ], "m_ConditionEvent" );
        condition.threshold = CUnityYamlReader::GetFloat( *conditions[ c ], "m_EventTreshold", 0.0f );
        transition.conditions.push_back( condition );
    }
    if ( !transition.hasExitTime && transition.conditions.empty() )
    {
        transition.hasExitTime = true;
        transition.exitTime = 0.0f;
    }
    for ( size_t f=0; f<froms.size(); ++f )
    {
        transition.from = froms[ f ];
        context.layer->transitions.push_back( transition );
    }
}

/*-------------------------------------------------------------------------*/

bool
CUnityAnimatorControllerReader::BuildGraph( const CUnityAnimatorController& controller, ASSETCONVERTER::CAssetAnimationGraph& graph )
{GUCEF_TRACE;

    typedef ASSETCONVERTER::CAssetAnimationGraph TGraph;
    const CORE::CString subject = m_project.GetAssetPath();
    graph = TGraph();
    graph.name = controller.name;
    graph.units = "source:unity";

    for ( size_t p=0; p<controller.parameters.size(); ++p )
    {
        TGraph::SParameter parameter;
        parameter.name = controller.parameters[ p ].name;
        parameter.type = ParameterTypeName( controller.parameters[ p ].type );
        parameter.defaultValue[ 0 ] = controller.parameters[ p ].defaultValue;
        parameter.origin = "parameter " + parameter.name;
        graph.AddParameter( parameter );
    }

    bool humanoid = false;
    GUCEF::vector< CORE::CString > machineIds;
    GUCEF::vector< UInt32 > layerIndices;
    for ( size_t l=0; l<controller.layers.size(); ++l )
    {
        const TController::SLayer& layer = controller.layers[ l ];
        const CORE::CString prefix = controller.layers.size() > 1 ? layer.name + ":" : CORE::CString::Empty;

        // the nodes of the states: the state without a motion has none and is left out with its transitions
        GUCEF::vector< CORE::CString > stateNodes( layer.states.size() );
        GUCEF::vector< CORE::CString > stateIds( layer.states.size() );
        CORE::CString::StringSet usedStateIds;
        for ( size_t s=0; s<layer.states.size(); ++s )
        {
            const TController::SState& state = layer.states[ s ];
            const bool speedParameter = state.speedParameterActive && graph.FindParameter( state.speedParameter ) >= 0 && graph.parameters[ graph.FindParameter( state.speedParameter ) ].type == "float";
            if ( state.speedParameterActive && !speedParameter )
                m_project.Warn( subject, "the speed parameter \"" + state.speedParameter + "\" of the state \"" + state.id + "\" is not a float parameter: the speed of the state is used" );

            // the motion: a clip, or the valid children of a blend tree
            TController::TBlendChildVector children;
            if ( state.hasTree )
            {
                for ( size_t c=0; c<state.children.size(); ++c )
                    if ( state.children[ c ].clip.IsValid() )
                        children.push_back( state.children[ c ] );
                if ( state.automaticThresholds && children.size() > 1 )
                    for ( size_t c=0; c<children.size(); ++c )
                        children[ c ].threshold = state.minThreshold + ( state.maxThreshold - state.minThreshold ) * (Float32) c / (Float32) ( children.size() - 1 );
            }
            else
            if ( state.clip.IsValid() )
            {
                TController::SBlendChild single;
                single.clip = state.clip;
                children.push_back( single );
            }
            if ( children.empty() )
            {
                m_project.Warn( subject, "the state \"" + state.id + "\" of the layer \"" + layer.name + "\" has no motion that can be converted: the state and its transitions are left out" );
                continue;
            }
            for ( size_t c=0; c<children.size(); ++c )
                humanoid = humanoid || children[ c ].clip.humanoid;

            CORE::CString kind = "clip";
            if ( state.hasTree )
            {
                const bool oneDimension = TController::BLENDTYPE_SIMPLE1D == state.blendType;
                const bool twoDimensions = TController::BLENDTYPE_SIMPLEDIRECTIONAL2D == state.blendType || TController::BLENDTYPE_FREEFORMDIRECTIONAL2D == state.blendType ||
                                           TController::BLENDTYPE_FREEFORMCARTESIAN2D == state.blendType;
                const bool parametersKnown = graph.FindParameter( state.blendParameter ) >= 0 && ( oneDimension || graph.FindParameter( state.blendParameterY ) >= 0 );
                if ( ( oneDimension || twoDimensions ) && parametersKnown && children.size() > 1 )
                    kind = oneDimension ? "blendSpace1D" : "blendSpace2D";
                else
                    m_project.Warn( subject, "the blend tree of the state \"" + state.id + "\" cannot be converted (" + ( oneDimension || twoDimensions ? "one clip or unknown parameters" : "a Direct blend tree" ) + "): its first clip is used" );
            }
            if ( TController::BLENDTYPE_FREEFORMCARTESIAN2D == state.blendType && "blendSpace2D" == kind )
                m_project.Approximate( subject, "the Freeform Cartesian blend tree of the state \"" + state.id + "\" is a triangulated blend space" );

            // Unity sorts the children of a 1D tree by threshold
            if ( "blendSpace1D" == kind )
                for ( size_t a=1; a<children.size(); ++a )
                    for ( size_t b=a; b>0 && children[ b ].threshold < children[ b - 1 ].threshold; --b )
                    {
                        const TController::SBlendChild swap = children[ b ];
                        children[ b ] = children[ b - 1 ];
                        children[ b - 1 ] = swap;
                    }

            CORE::CString stateId = state.id.IsNULLOrEmpty() ? CORE::CString( "state" ) : state.id;
            while ( usedStateIds.find( stateId ) != usedStateIds.end() )
                stateId += "#2";
            usedStateIds.insert( stateId );
            stateIds[ s ] = stateId;
            stateNodes[ s ] = graph.MakeUniqueNodeId( prefix + stateId );
            CORE::CDataNode* node = graph.AddNode( stateNodes[ s ], kind );
            if ( GUCEF_NULL == node )
                continue;
            if ( "clip" == kind )
            {
                node->SetAttribute( "clip", TGraph::ClipToken( graph.AddClip( children[ 0 ].clip.path, children[ 0 ].clip.name ) ) );
            }
            else
            {
                if ( "blendSpace1D" == kind )
                    node->SetAttribute( "parameter", state.blendParameter );
                else
                {
                    node->SetAttribute( "parameterX", state.blendParameter );
                    node->SetAttribute( "parameterY", state.blendParameterY );
                    node->SetAttribute( "mode", CORE::CString( TController::BLENDTYPE_FREEFORMCARTESIAN2D == state.blendType ? "triangulated" : "directional" ) );
                }
                CORE::CDataNode* samples = node->AddChild( "samples", GUCEF_DATATYPE_ARRAY );
                for ( size_t c=0; c<children.size(); ++c )
                {
                    CORE::CDataNode* sample = samples->AddChild( CORE::CString::Empty, GUCEF_DATATYPE_OBJECT );
                    sample->SetAttribute( "clip", TGraph::ClipToken( graph.AddClip( children[ c ].clip.path, children[ c ].clip.name ) ) );
                    if ( "blendSpace1D" == kind )
                        sample->SetAttribute( "at", children[ c ].threshold );
                    else
                    {
                        CORE::CDataNode* at = sample->AddChild( "at", GUCEF_DATATYPE_ARRAY );
                        at->AddChild( CORE::CString::Empty, GUCEF_DATATYPE_FLOAT32 )->SetValue( CORE::CVariant( children[ c ].position[ 0 ] ) );
                        at->AddChild( CORE::CString::Empty, GUCEF_DATATYPE_FLOAT32 )->SetValue( CORE::CVariant( children[ c ].position[ 1 ] ) );
                    }
                    if ( !IsFloatEqual( children[ c ].timeScale, 1.0f ) && children[ c ].timeScale > 0.0f )
                        sample->SetAttribute( "speed", children[ c ].timeScale );
                }
            }
            if ( state.ikOnFeet )
            {
                // the feet are put on the foot goals of the clips that carry them (humanoid muscle clips); a clip without goals plays as it is
                bool stateHumanoid = false;
                for ( size_t c=0; c<children.size(); ++c )
                    stateHumanoid = stateHumanoid || children[ c ].clip.humanoid;
                if ( stateHumanoid )
                    node->SetAttribute( "footIK", true );
                else
                    m_project.Warn( subject, "the state \"" + state.id + "\" has IK On Feet and a motion that is no humanoid clip: there are no foot goals to follow" );
            }
            if ( speedParameter )
                node->SetAttribute( "speedParam", state.speedParameter );
            else
            if ( !IsFloatEqual( state.speed, 1.0f ) )
                node->SetAttribute( "speed", state.speed );
        }

        // the state machine of the layer
        CORE::CString entry;
        Int32 entryState = layer.entryState;
        if ( entryState < 0 || entryState >= (Int32) layer.states.size() || stateIds[ entryState ].IsNULLOrEmpty() )
        {
            entryState = -1;
            for ( size_t s=0; s<stateIds.size() && entryState < 0; ++s )
                if ( !stateIds[ s ].IsNULLOrEmpty() )
                    entryState = (Int32) s;
            if ( entryState >= 0 && layer.entryState >= 0 )
                m_project.Warn( subject, "the default state of the layer \"" + layer.name + "\" has no motion: the first state with a motion is the entry" );
        }
        if ( entryState < 0 )
            continue;
        const CORE::CString machineId = graph.MakeUniqueNodeId( layer.name.IsNULLOrEmpty() ? controller.name : layer.name );
        CORE::CDataNode* machine = graph.AddNode( machineId, "stateMachine" );
        if ( GUCEF_NULL == machine )
            continue;
        CORE::CDataNode* states = machine->AddChild( "states", GUCEF_DATATYPE_ARRAY );
        for ( size_t s=0; s<layer.states.size(); ++s )
        {
            if ( stateIds[ s ].IsNULLOrEmpty() )
                continue;
            CORE::CDataNode* item = states->AddChild( CORE::CString::Empty, GUCEF_DATATYPE_OBJECT );
            item->SetAttribute( "id", stateIds[ s ] );
            item->SetAttribute( "node", stateNodes[ s ] );
        }
        machine->SetAttribute( "entry", stateIds[ entryState ] );
        CORE::CDataNode* transitions = machine->AddChild( "transitions", GUCEF_DATATYPE_ARRAY );
        for ( size_t t=0; t<layer.transitions.size(); ++t )
        {
            const TController::STransition& source = layer.transitions[ t ];
            if ( source.to < 0 || source.to >= (Int32) stateIds.size() || stateIds[ source.to ].IsNULLOrEmpty() )
                continue;
            if ( source.from >= 0 && ( source.from >= (Int32) stateIds.size() || stateIds[ source.from ].IsNULLOrEmpty() ) )
                continue;

            // the conditions of Unity are all required: one group
            bool valid = true;
            CORE::CDataNode when( "when", GUCEF_DATATYPE_ARRAY );
            if ( !source.conditions.empty() )
            {
                CORE::CDataNode* group = when.AddChild( CORE::CString::Empty, GUCEF_DATATYPE_ARRAY );
                for ( size_t c=0; c<source.conditions.size() && valid; ++c )
                {
                    const TController::SCondition& condition = source.conditions[ c ];
                    const Int32 parameterIndex = graph.FindParameter( condition.parameter );
                    if ( parameterIndex < 0 )
                    {
                        m_project.Warn( subject, "a transition of the layer \"" + layer.name + "\" tests the unknown parameter \"" + condition.parameter + "\": the transition is dropped" );
                        valid = false;
                        break;
                    }
                    const CORE::CString type = graph.parameters[ parameterIndex ].type;
                    CORE::CDataNode* entryNode = group->AddChild( CORE::CString::Empty, GUCEF_DATATYPE_OBJECT );
                    entryNode->SetAttribute( "param", condition.parameter );
                    if ( "trigger" == type )
                    {
                        if ( TController::CONDITION_IF != condition.mode )
                        {
                            m_project.Warn( subject, "a transition of the layer \"" + layer.name + "\" tests the trigger \"" + condition.parameter + "\" other than set: the transition is dropped" );
                            valid = false;
                        }
                    }
                    else
                    if ( "bool" == type )
                    {
                        if ( TController::CONDITION_IFNOT == condition.mode )
                        {
                            entryNode->SetAttribute( "op", CORE::CString( "==" ) );
                            entryNode->SetAttribute( "value", false );
                        }
                    }
                    else
                    {
                        const char* op = GUCEF_NULL;
                        switch ( condition.mode )
                        {
                            case TController::CONDITION_GREATER: op = ">"; break;
                            case TController::CONDITION_LESS: op = "<"; break;
                            case TController::CONDITION_EQUALS: op = "=="; break;
                            case TController::CONDITION_NOTEQUAL: op = "!="; break;
                            default: break;
                        }
                        if ( GUCEF_NULL == op )
                        {
                            m_project.Warn( subject, "a transition of the layer \"" + layer.name + "\" tests the number \"" + condition.parameter + "\" with If or IfNot: the transition is dropped" );
                            valid = false;
                        }
                        else
                        {
                            entryNode->SetAttribute( "op", CORE::CString( op ) );
                            entryNode->SetAttribute( "value", condition.threshold );
                        }
                    }
                }
            }
            if ( !valid )
                continue;

            CORE::CDataNode* item = transitions->AddChild( CORE::CString::Empty, GUCEF_DATATYPE_OBJECT );
            item->SetAttribute( "from", source.from < 0 ? CORE::CString( "any" ) : stateIds[ source.from ] );
            item->SetAttribute( "to", stateIds[ source.to ] );
            if ( !source.conditions.empty() )
                item->AddChild( when );
            if ( source.hasExitTime )
                item->SetAttribute( "exitTime", source.exitTime );
            item->SetAttribute( source.fixedDuration ? "duration" : "durationFraction", source.duration );
            if ( source.offset > 0.0f )
                item->SetAttribute( "offset", source.offset );
            if ( 1 == source.interruptionSource )
                item->SetAttribute( "interruption", CORE::CString( "source" ) );
            else
            if ( 2 == source.interruptionSource )
                item->SetAttribute( "interruption", CORE::CString( "destination" ) );
            else
            if ( source.interruptionSource >= 3 )
                item->SetAttribute( "interruption", CORE::CString( "both" ) );
            if ( source.canTransitionToSelf )
                item->SetAttribute( "canTransitionToSelf", true );
        }
        machineIds.push_back( machineId );
        layerIndices.push_back( (UInt32) l );
    }

    if ( machineIds.empty() )
    {
        m_project.Warn( subject, "the controller \"" + controller.name + "\" has no state with a motion that can be converted: no animation graph" );
        return false;
    }
    graph.root = machineIds[ 0 ];
    if ( machineIds.size() > 1 )
    {
        const CORE::CString layersId = graph.MakeUniqueNodeId( controller.name.IsNULLOrEmpty() ? CORE::CString( "layers" ) : controller.name + ":layers" );
        CORE::CDataNode* layersNode = graph.AddNode( layersId, "layer" );
        if ( GUCEF_NULL != layersNode )
        {
            layersNode->SetAttribute( "base", machineIds[ 0 ] );
            CORE::CDataNode* layers = layersNode->AddChild( "layers", GUCEF_DATATYPE_ARRAY );
            for ( size_t m=1; m<machineIds.size(); ++m )
            {
                const TController::SLayer& layer = controller.layers[ layerIndices[ m ] ];
                CORE::CDataNode* item = layers->AddChild( CORE::CString::Empty, GUCEF_DATATYPE_OBJECT );
                item->SetAttribute( "input", machineIds[ m ] );
                item->SetAttribute( "mode", CORE::CString( 1 == layer.blendingMode ? "additive" : "override" ) );
                item->SetAttribute( "weight", layer.weight );
                if ( !layer.maskBones.empty() )
                {
                    CORE::CDataNode* include = item->AddChild( "mask", GUCEF_DATATYPE_OBJECT )->AddChild( "include", GUCEF_DATATYPE_ARRAY );
                    for ( size_t b=0; b<layer.maskBones.size(); ++b )
                    {
                        CORE::CDataNode* bone = include->AddChild( CORE::CString::Empty, GUCEF_DATATYPE_OBJECT );
                        bone->SetAttribute( "bone", layer.maskBones[ b ] );
                        bone->SetAttribute( "subtree", true );
                    }
                }
            }
            graph.root = layersId;
        }
    }
    if ( humanoid )
        graph.profile = "humanoid";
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
