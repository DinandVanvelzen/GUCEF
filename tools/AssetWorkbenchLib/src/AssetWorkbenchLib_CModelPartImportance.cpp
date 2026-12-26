/*
 *  AssetWorkbenchLib: how much detail the parts of a model get, as a pack item names them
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

#include <algorithm>

#ifndef ASSETWORKBENCHLIB_CMODELPARTIMPORTANCE_H
#include "AssetWorkbenchLib_CModelPartImportance.h"
#define ASSETWORKBENCHLIB_CMODELPARTIMPORTANCE_H
#endif /* ASSETWORKBENCHLIB_CMODELPARTIMPORTANCE_H ? */

#ifndef ASSETCONVERTERLIB_CSURFACEIMPORTANCE_H
#include "AssetConverterLib_CSurfaceImportance.h"
#define ASSETCONVERTERLIB_CSURFACEIMPORTANCE_H
#endif /* ASSETCONVERTERLIB_CSURFACEIMPORTANCE_H ? */

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETWORKBENCH {

const CORE::CString CModelPartImportance::MemberName = "parts";
const Float32 CModelPartImportance::DefaultImportance = 1.0f;

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

using ASSETCONVERTER::CAssetScene;
using ASSETCONVERTER::CAssetSubMesh;

typedef CModelPartImportance::TPartVector TPartVector;
typedef GUCEF::vector< UInt32 > TUInt32Vector;

const Float32 NotNamed = -1.0f;

/** Whether the node, or one above it, has the name */
bool
IsAtOrBelow( const CAssetScene& scene, Int32 node, const CModelPartImportance::CPart& part )
{GUCEF_TRACE;

    for ( size_t depth=0; depth<=scene.nodes.size() && node >= 0 && (size_t) node < scene.nodes.size(); ++depth )
    {
        if ( part.Matches( scene.nodes[ node ].name ) )
            return true;
        node = scene.nodes[ node ].parent;
    }
    return false;
}

/*-------------------------------------------------------------------------*/

const CAssetSubMesh*
GetSubMeshOfNode( const CAssetScene& scene, UInt32 node, UInt32 subMesh )
{GUCEF_TRACE;

    if ( node >= scene.nodes.size() || scene.nodes[ node ].mesh < 0 || (size_t) scene.nodes[ node ].mesh >= scene.meshes.size() )
        return GUCEF_NULL;
    const ASSETCONVERTER::CAssetMesh& mesh = scene.meshes[ scene.nodes[ node ].mesh ];
    return subMesh < mesh.subMeshes.size() ? &mesh.subMeshes[ subMesh ] : GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

/** The joints that move the submesh at the node; GUCEF_NULL when none do */
const TUInt32Vector*
GetJoints( const CAssetScene& scene, UInt32 node, const CAssetSubMesh& subMesh )
{GUCEF_TRACE;

    const Int32 skin = scene.nodes[ node ].skin;
    if ( !subMesh.IsSkinned() || skin < 0 || (size_t) skin >= scene.skins.size() || scene.skins[ skin ].joints.empty() )
        return GUCEF_NULL;
    return &scene.skins[ skin ].joints;
}

/*-------------------------------------------------------------------------*/

/** The place in the joints of the skin of the joint that moves the vertex most */
UInt32
GetStrongestJoint( const CAssetSubMesh& subMesh, UInt32 vertex )
{GUCEF_TRACE;

    const UInt32 count = subMesh.influencesPerVertex;
    UInt32 strongest = 0;
    for ( UInt32 i=1; i<count; ++i )
        if ( subMesh.weights[ (size_t) vertex * count + i ] > subMesh.weights[ (size_t) vertex * count + strongest ] )
            strongest = i;
    return subMesh.joints[ (size_t) vertex * count + strongest ];
}

/*-------------------------------------------------------------------------*/

CORE::CString
GetSubMeshName( const ASSETCONVERTER::CAssetMesh& mesh, UInt32 subMesh )
{GUCEF_TRACE;

    return mesh.name + "/" + CORE::UInt32ToString( subMesh );
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
GetMaterialName( const CAssetScene& scene, const CAssetSubMesh& subMesh )
{GUCEF_TRACE;

    return subMesh.materialIndex >= 0 && (size_t) subMesh.materialIndex < scene.materials.size() ? scene.materials[ subMesh.materialIndex ].name : CORE::CString::Empty;
}

/*-------------------------------------------------------------------------*/

/** Whether the joint, or a joint of the skin above it, is in the part; a head or a hand without a part */
bool
IsJointInPart( const CAssetScene& scene, const TUInt32Vector& joints, UInt32 joint, const CModelPartImportance::CPart* part )
{GUCEF_TRACE;

    Int32 node = (Int32) joint;
    for ( size_t depth=0; depth<=scene.nodes.size() && node >= 0 && (size_t) node < scene.nodes.size(); ++depth )
    {
        const CORE::CString& name = scene.nodes[ node ].name;
        if ( ( GUCEF_NULL == part ? ASSETCONVERTER::CSurfaceImportance::IsImportantByName( name ) : part->Matches( name ) ) &&
             std::find( joints.begin(), joints.end(), (UInt32) node ) != joints.end() )
            return true;
        node = scene.nodes[ node ].parent;
    }
    return false;
}

/*-------------------------------------------------------------------------*/

/** Whether the submesh as a whole is in a part that is no joint */
bool
IsSubMeshInPart( const CAssetScene& scene, UInt32 node, UInt32 subMesh, const CModelPartImportance::CPart& part )
{GUCEF_TRACE;

    const Int32 shown = scene.nodes[ node ].mesh;
    const ASSETCONVERTER::CAssetMesh& mesh = scene.meshes[ shown ];
    if ( CModelPartImportance::CPart::KIND_NODE == part.kind )
    {
        // all places of a mesh have the same texture
        for ( size_t n=0; n<scene.nodes.size(); ++n )
            if ( scene.nodes[ n ].mesh == shown && IsAtOrBelow( scene, (Int32) n, part ) )
                return true;
        return false;
    }
    if ( CModelPartImportance::CPart::KIND_SUBMESH == part.kind )
        return part.Matches( CORE::UInt32ToString( subMesh ) ) || part.Matches( GetSubMeshName( mesh, subMesh ) );
    return CModelPartImportance::CPart::KIND_MATERIAL == part.kind && part.Matches( GetMaterialName( scene, mesh.subMeshes[ subMesh ] ) );
}

/*-------------------------------------------------------------------------*/

bool
MarkJoints( const CAssetScene& scene, const TUInt32Vector& joints, const CModelPartImportance::CPart* part, GUCEF::vector< bool >& isMarked )
{GUCEF_TRACE;

    bool hasAny = false;
    isMarked.assign( joints.size(), false );
    for ( size_t j=0; j<joints.size(); ++j )
        if ( IsJointInPart( scene, joints, joints[ j ], part ) )
        {
            isMarked[ j ] = true;
            hasAny = true;
        }
    return hasAny;
}

/*-------------------------------------------------------------------------*/

void
AddFound( TPartVector& found, CModelPartImportance::TPartKind kind, const CORE::CString& name, Float32 importance )
{GUCEF_TRACE;

    if ( !name.IsNULLOrEmpty() && CModelPartImportance::Find( found, kind, name ) < 0 )
        found.push_back( CModelPartImportance::CPart( kind, name, importance ) );
}

/*-------------------------------------------------------------------------*/

} // namespace

/*-------------------------------------------------------------------------*/

Int32
CModelPartImportance::Find( const TPartVector& parts, TPartKind kind, const CORE::CString& name )
{GUCEF_TRACE;

    for ( size_t p=0; p<parts.size(); ++p )
        if ( parts[ p ].kind == kind && parts[ p ].name == name )
            return (Int32) p;
    return -1;
}

/*-------------------------------------------------------------------------*/

bool
CModelPartImportance::Set( TPartVector& parts, TPartKind kind, const CORE::CString& name, Float32 importance, CORE::CString& problem )
{GUCEF_TRACE;

    if ( name.IsNULLOrEmpty() )
    {
        problem = "No part of the model is named";
        return false;
    }
    if ( !( importance >= 0.0f && importance <= CPart::MaxImportance ) )
    {
        problem = "The importance has to be from 0 to 4";
        return false;
    }
    const Int32 part = Find( parts, kind, name );
    if ( part >= 0 )
        parts[ part ].importance = importance;
    else
        parts.push_back( CPart( kind, name, importance ) );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CModelPartImportance::Remove( TPartVector& parts, TPartKind kind, const CORE::CString& name )
{GUCEF_TRACE;

    const Int32 part = Find( parts, kind, name );
    if ( part < 0 )
        return false;
    parts.erase( parts.begin() + part );
    return true;
}

/*-------------------------------------------------------------------------*/

void
CModelPartImportance::AddChange( const ASSETCONVERTER::CPackProjectItem& item, const TPartVector& parts, CORE::CDataNode& operations )
{GUCEF_TRACE;

    CORE::CDataNode* change = operations.AddChild( CORE::CString::Empty, GUCEF_DATATYPE_OBJECT );
    change->SetAttribute( "action", CORE::CString( "change" ) );
    change->SetAttribute( "id", item.GetId() );
    CORE::CDataNode* members = change->AddChild( "item", GUCEF_DATATYPE_OBJECT );
    if ( parts.empty() )
    {
        // null removes the member
        members->AddChild( MemberName, GUCEF_DATATYPE_NULL );
        return;
    }
    CPart::Serialize( parts, *members->AddChild( MemberName, GUCEF_DATATYPE_ARRAY ) );
}

/*-------------------------------------------------------------------------*/

void
CModelPartImportance::MakeRule( const TPartVector& parts, CORE::CDataNode& rule )
{GUCEF_TRACE;

    rule = CORE::CDataNode( ASSETCONVERTER::CSurfaceImportance::SettingsName, GUCEF_DATATYPE_OBJECT );
    if ( !parts.empty() )
        CPart::Serialize( parts, *rule.AddChild( ASSETCONVERTER::CSurfaceImportance::SettingParts, GUCEF_DATATYPE_ARRAY ) );
}

/*-------------------------------------------------------------------------*/

void
CModelPartImportance::GetPartsOfModel( const CAssetScene& scene, const TPartVector& parts, TPartVector& found )
{GUCEF_TRACE;

    found.clear();
    // the nodes with geometry in or below them, and the joints that move some
    GUCEF::vector< bool > hasGeometry( scene.nodes.size(), false );
    GUCEF::vector< bool > isJoint( scene.nodes.size(), false );
    for ( size_t n=0; n<scene.nodes.size(); ++n )
    {
        const Int32 mesh = scene.nodes[ n ].mesh;
        if ( mesh < 0 || (size_t) mesh >= scene.meshes.size() || 0 == scene.meshes[ mesh ].GetTriangleCount() )
            continue;
        Int32 above = (Int32) n;
        for ( size_t depth=0; depth<=scene.nodes.size() && above >= 0 && (size_t) above < scene.nodes.size(); ++depth )
        {
            hasGeometry[ above ] = true;
            above = scene.nodes[ above ].parent;
        }
        for ( UInt32 s=0; s<(UInt32) scene.meshes[ mesh ].subMeshes.size(); ++s )
        {
            const CAssetSubMesh& subMesh = scene.meshes[ mesh ].subMeshes[ s ];
            const TUInt32Vector* joints = GetJoints( scene, (UInt32) n, subMesh );
            for ( UInt32 v=0; GUCEF_NULL != joints && v<subMesh.GetVertexCount(); ++v )
            {
                const UInt32 joint = GetStrongestJoint( subMesh, v );
                if ( joint < joints->size() && (*joints)[ joint ] < isJoint.size() )
                    isJoint[ (*joints)[ joint ] ] = true;
            }
        }
    }
    for ( size_t n=0; n<scene.nodes.size(); ++n )
    {
        Float32 importance = DefaultImportance;
        for ( size_t p=0; p<parts.size(); ++p )
            if ( CPart::KIND_NODE == parts[ p ].kind && IsAtOrBelow( scene, (Int32) n, parts[ p ] ) )
                importance = parts[ p ].importance;
        if ( hasGeometry[ n ] )
            AddFound( found, CPart::KIND_NODE, scene.nodes[ n ].name, importance );
    }
    const TPartKind kinds[ 2 ] = { CPart::KIND_SUBMESH, CPart::KIND_MATERIAL };
    for ( UInt32 k=0; k<2; ++k )
        for ( size_t n=0; n<scene.nodes.size(); ++n )
        {
            const Int32 shown = scene.nodes[ n ].mesh;
            if ( !hasGeometry[ n ] || shown < 0 || (size_t) shown >= scene.meshes.size() )
                continue;
            const ASSETCONVERTER::CAssetMesh& mesh = scene.meshes[ shown ];
            for ( UInt32 s=0; s<(UInt32) mesh.subMeshes.size(); ++s )
            {
                Float32 importance = DefaultImportance;
                for ( size_t p=0; p<parts.size(); ++p )
                    if ( kinds[ k ] == parts[ p ].kind && IsSubMeshInPart( scene, (UInt32) n, s, parts[ p ] ) )
                        importance = parts[ p ].importance;
                AddFound( found, kinds[ k ], CPart::KIND_SUBMESH == kinds[ k ] ? GetSubMeshName( mesh, s ) : GetMaterialName( scene, mesh.subMeshes[ s ] ), importance );
            }
        }
    for ( size_t k=0; k<scene.skins.size(); ++k )
    {
        const TUInt32Vector& joints = scene.skins[ k ].joints;
        for ( size_t j=0; j<joints.size(); ++j )
        {
            if ( joints[ j ] >= isJoint.size() || !isJoint[ joints[ j ] ] )
                continue;
            Float32 importance = parts.empty() && IsJointInPart( scene, joints, joints[ j ], GUCEF_NULL ) ? ASSETCONVERTER::CSurfaceImportance::DefaultImportance : DefaultImportance;
            for ( size_t p=0; p<parts.size(); ++p )
                if ( CPart::KIND_JOINT == parts[ p ].kind && IsJointInPart( scene, joints, joints[ j ], &parts[ p ] ) )
                    importance = parts[ p ].importance;
            AddFound( found, CPart::KIND_JOINT, scene.nodes[ joints[ j ] ].name, importance );
        }
    }
    for ( size_t p=0; p<parts.size(); ++p )
        AddFound( found, parts[ p ].kind, parts[ p ].name, parts[ p ].importance );
}

/*-------------------------------------------------------------------------*/

void
CModelPartImportance::GetVertexImportance( const CAssetScene& scene, UInt32 node, UInt32 subMesh, const TPartVector& parts, TFloatVector& importance )
{GUCEF_TRACE;

    importance.clear();
    const CAssetSubMesh* geometry = GetSubMeshOfNode( scene, node, subMesh );
    if ( GUCEF_NULL != geometry )
        ASSETCONVERTER::CSurfaceImportance( scene, (UInt32) scene.nodes[ node ].mesh, parts, parts.empty() ).GetVertexValues( subMesh, *geometry, importance );
}

/*-------------------------------------------------------------------------*/

void
CModelPartImportance::GetVerticesOfPart( const CAssetScene& scene, UInt32 node, UInt32 subMesh, TPartKind kind, const CORE::CString& name, GUCEF::vector< bool >& isInPart )
{GUCEF_TRACE;

    isInPart.clear();
    const CAssetSubMesh* geometry = GetSubMeshOfNode( scene, node, subMesh );
    if ( GUCEF_NULL == geometry )
        return;
    const CPart part( kind, name, DefaultImportance );
    isInPart.assign( geometry->GetVertexCount(), IsSubMeshInPart( scene, node, subMesh, part ) );
    const TUInt32Vector* joints = GetJoints( scene, node, *geometry );
    GUCEF::vector< bool > isMarked;
    if ( CPart::KIND_JOINT != kind || GUCEF_NULL == joints || !MarkJoints( scene, *joints, &part, isMarked ) )
        return;
    for ( UInt32 v=0; v<(UInt32) isInPart.size(); ++v )
    {
        const UInt32 joint = GetStrongestJoint( *geometry, v );
        isInPart[ v ] = joint < isMarked.size() && isMarked[ joint ];
    }
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETWORKBENCH */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
