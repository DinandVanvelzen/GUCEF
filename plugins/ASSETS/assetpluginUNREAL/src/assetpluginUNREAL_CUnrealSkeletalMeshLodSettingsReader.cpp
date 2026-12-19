/*
 *  assetpluginUNREAL: Reads a SkeletalMeshLODSettings export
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

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALSKELETALMESHLODSETTINGSREADER_H
#include "assetpluginUNREAL_CUnrealSkeletalMeshLodSettingsReader.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALSKELETALMESHLODSETTINGSREADER_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALSKELETALMESHLODSETTINGSREADER_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

#include <string.h>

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

namespace {

/** The enumerator of a value such as "EBoneFilterActionOption::Remove" in lower case at its first letter: "remove" */
CORE::CString
EnumToken( const CORE::CString& text )
{GUCEF_TRACE;

    const char* raw = text.C_String();
    const char* colon = GUCEF_NULL == raw ? GUCEF_NULL : strrchr( raw, ':' );
    CORE::CString token( GUCEF_NULL == colon ? ( GUCEF_NULL == raw ? "" : raw ) : colon + 1 );
    if ( token.IsNULLOrEmpty() )
        return token;
    return token.SubstrToIndex( 1, true ).Lowercase() + token.SubstrFromRange( 1, token.Length() );
}

/*-------------------------------------------------------------------------*/

/** A per platform value (PerPlatformInt or PerPlatformFloat): the default and the platforms that override it, as attributes of 'target' named 'name' */
void
AddPerPlatform( const CUnrealObjectProperties& values, const CORE::CString& path, const char* name, CORE::CDataNode& target, bool isFloat )
{GUCEF_TRACE;

    if ( !values.Has( path ) )
        return;
    CORE::CDataNode* node = target.AddChild( name, GUCEF_DATATYPE_OBJECT );
    if ( isFloat )
        node->SetAttribute( "default", (Float32) values.GetComponent( path, "default", 0.0 ) );
    else
        node->SetAttribute( "default", (Int32) values.GetComponent( path, "default", 0.0 ) );
    const CORE::CDataNode* platforms = values.Find( path + "/values" );
    if ( GUCEF_NULL == platforms )
        return;
    CORE::CDataNode* overrides = node->AddChild( "platforms", GUCEF_DATATYPE_OBJECT );
    for ( CORE::CDataNode::TAttributeMap::const_iterator a = platforms->AttributeBegin(); a != platforms->AttributeEnd(); ++a )
    {
        if ( isFloat )
            overrides->SetAttribute( (*a).first, (*a).second.AsFloat32() );
        else
            overrides->SetAttribute( (*a).first, (*a).second.AsInt32() );
    }
}

/*-------------------------------------------------------------------------*/

/** One member of the reduction settings: the number or text as the file has it, when the file has it */
void
AddReductionMember( const CUnrealObjectProperties& values, const CORE::CString& prefix, const char* member, const char* name, CORE::CDataNode& target )
{GUCEF_TRACE;

    const CORE::CString path = prefix + member;
    if ( !values.Has( path ) )
        return;
    const CORE::CString type = values.GetType( path );
    if ( type.HasSubstr( "BoolProperty" ) == 0 )
        target.SetAttribute( name, values.GetBool( path, false ) );
    else
    if ( type.HasSubstr( "FloatProperty" ) == 0 || type.HasSubstr( "DoubleProperty" ) == 0 )
        target.SetAttribute( name, (Float32) values.GetDouble( path, 0.0 ) );
    else
    if ( type.HasSubstr( "IntProperty" ) == 0 || type.HasSubstr( "Int32Property" ) == 0 || type.HasSubstr( "UInt32Property" ) == 0 )
        target.SetAttribute( name, (Int32) values.GetInt64( path, 0 ) );
    else
        target.SetAttribute( name, values.GetString( path ) );
}

}

/*-------------------------------------------------------------------------*/

CUnrealSkeletalMeshLodSettingsReader::CUnrealSkeletalMeshLodSettingsReader( void )
    : m_error()
    , m_notes()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

bool
CUnrealSkeletalMeshLodSettingsReader::Read( CUnrealPackage& package, UInt32 exportIndex, CORE::CDataNode& out )
{GUCEF_TRACE;

    m_notes.clear();
    m_error = CORE::CString();
    out.Clear();
    out.SetNodeType( GUCEF_DATATYPE_OBJECT );

    if ( exportIndex >= package.GetExports().size() )
    {
        m_error = "The export " + CORE::UInt32ToString( exportIndex ) + " does not exist";
        return false;
    }
    CUnrealExportPropertyCache cache;
    const CORE::CDataNode* root = cache.Get( package, (Int32) exportIndex );
    if ( GUCEF_NULL == root )
    {
        m_error = cache.GetError();
        return false;
    }
    const CUnrealObjectProperties values( *root );
    out.SetAttribute( "name", package.GetExports()[ exportIndex ].objectName );
    AddPerPlatform( values, "MinLod", "minLod", out, false );

    CORE::CDataNode* groups = out.AddChild( "groups", GUCEF_DATATYPE_ARRAY );
    const UInt32 groupCount = values.GetCount( "LODGroups" );
    for ( UInt32 g=0; g<groupCount; ++g )
    {
        const CORE::CString at = "LODGroups/" + CORE::UInt32ToString( g ) + "/";
        CORE::CDataNode* group = groups->AddChild( "group", GUCEF_DATATYPE_OBJECT );
        AddPerPlatform( values, at + "ScreenSize", "screenSize", *group, true );
        group->SetAttribute( "hysteresis", (Float32) values.GetDouble( at + "LODHysteresis", 0.0 ) );

        // the bone filter: the bones the action applies to, with or without the bone itself
        const CORE::CString action = values.Has( at + "BoneFilterActionOption" ) ? EnumToken( values.GetString( at + "BoneFilterActionOption" ) ) : CORE::CString( "remove" );
        group->SetAttribute( "boneFilterAction", action );
        CORE::CDataNode* bones = group->AddChild( "bones", GUCEF_DATATYPE_ARRAY );
        const UInt32 boneCount = values.GetCount( at + "BoneList" );
        for ( UInt32 b=0; b<boneCount; ++b )
        {
            const CORE::CString boneAt = at + "BoneList/" + CORE::UInt32ToString( b ) + "/";
            const CORE::CString bone = values.GetString( boneAt + "BoneName" );
            if ( bone.IsNULLOrEmpty() || "None" == bone )
                continue;
            CORE::CDataNode* entry = bones->AddChild( "bone", GUCEF_DATATYPE_OBJECT );
            entry->SetAttribute( "bone", bone );
            entry->SetAttribute( "excludeSelf", values.GetBool( boneAt + "bExcludeSelf", false ) );
        }

        CORE::CDataNode* prioritised = group->AddChild( "bonesToPrioritize", GUCEF_DATATYPE_ARRAY );
        const UInt32 prioritisedCount = values.GetCount( at + "BonesToPrioritize" );
        for ( UInt32 b=0; b<prioritisedCount; ++b )
            prioritised->AddChild( CORE::CString::Empty, GUCEF_DATATYPE_STRING )->SetValue( CORE::CVariant( values.GetString( at + "BonesToPrioritize/" + CORE::UInt32ToString( b ) ) ) );
        CORE::CDataNode* sections = group->AddChild( "sectionsToPrioritize", GUCEF_DATATYPE_ARRAY );
        const UInt32 sectionCount = values.GetCount( at + "SectionsToPrioritize" );
        for ( UInt32 s=0; s<sectionCount; ++s )
            sections->AddChild( CORE::CString::Empty, GUCEF_DATATYPE_INT32 )->SetValue( CORE::CVariant( values.GetInt32( at + "SectionsToPrioritize/" + CORE::UInt32ToString( s ), 0 ) ) );
        group->SetAttribute( "weightOfPrioritization", (Float32) values.GetDouble( at + "WeightOfPrioritization", 1.0 ) );

        // the reduction the editor applies to generate the level
        if ( values.Has( at + "ReductionSettings" ) )
        {
            CORE::CDataNode* reduction = group->AddChild( "reduction", GUCEF_DATATYPE_OBJECT );
            const CORE::CString r = at + "ReductionSettings/";
            AddReductionMember( values, r, "TerminationCriterion", "terminationCriterion", *reduction );
            AddReductionMember( values, r, "NumOfTrianglesPercentage", "trianglesPercentage", *reduction );
            AddReductionMember( values, r, "NumOfVertPercentage", "verticesPercentage", *reduction );
            AddReductionMember( values, r, "MaxNumOfTriangles", "maxTriangles", *reduction );
            AddReductionMember( values, r, "MaxNumOfVerts", "maxVertices", *reduction );
            AddReductionMember( values, r, "MaxDeviationPercentage", "maxDeviationPercentage", *reduction );
            AddReductionMember( values, r, "ReductionMethod", "reductionMethod", *reduction );
            AddReductionMember( values, r, "SilhouetteImportance", "silhouetteImportance", *reduction );
            AddReductionMember( values, r, "TextureImportance", "textureImportance", *reduction );
            AddReductionMember( values, r, "ShadingImportance", "shadingImportance", *reduction );
            AddReductionMember( values, r, "SkinningImportance", "skinningImportance", *reduction );
            AddReductionMember( values, r, "WeldingThreshold", "weldingThreshold", *reduction );
            AddReductionMember( values, r, "NormalsThreshold", "normalsThreshold", *reduction );
            AddReductionMember( values, r, "MaxBonesPerVertex", "maxBonesPerVertex", *reduction );
            AddReductionMember( values, r, "bRecalcNormals", "recalcNormals", *reduction );
            AddReductionMember( values, r, "BaseLOD", "baseLod", *reduction );
        }
    }
    if ( 0 == groupCount )
        m_notes.push_back( "the LOD settings hold no LOD groups" );
    return true;
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CUnrealSkeletalMeshLodSettingsReader::GetError( void ) const
{GUCEF_TRACE;

    return m_error;
}

/*-------------------------------------------------------------------------*/

const CORE::CString::StringVector&
CUnrealSkeletalMeshLodSettingsReader::GetNotes( void ) const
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
