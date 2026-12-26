/*
 *  AssetConverterLib: applies the operations of a rig edit document to a scene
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

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#ifndef GUCEF_MATH_VECTORS_H
#include "gucefMATH_vectors.h"
#define GUCEF_MATH_VECTORS_H
#endif /* GUCEF_MATH_VECTORS_H ? */

#ifndef GUCEF_MATH_QUATERNIONS_H
#include "gucefMATH_quaternions.h"
#define GUCEF_MATH_QUATERNIONS_H
#endif /* GUCEF_MATH_QUATERNIONS_H ? */

#ifndef ASSETCONVERTERLIB_CASSETSCENE_H
#include "AssetConverterLib_CAssetScene.h"
#define ASSETCONVERTERLIB_CASSETSCENE_H
#endif /* ASSETCONVERTERLIB_CASSETSCENE_H ? */

#ifndef ASSETCONVERTERLIB_CCONVERSIONREPORT_H
#include "AssetConverterLib_CConversionReport.h"
#define ASSETCONVERTERLIB_CCONVERSIONREPORT_H
#endif /* ASSETCONVERTERLIB_CCONVERSIONREPORT_H ? */

#ifndef ASSETCONVERTERLIB_CSKINWEIGHTTRANSFER_H
#include "AssetConverterLib_CSkinWeightTransfer.h"
#define ASSETCONVERTERLIB_CSKINWEIGHTTRANSFER_H
#endif /* ASSETCONVERTERLIB_CSKINWEIGHTTRANSFER_H ? */

#ifndef ASSETCONVERTERLIB_CBONENAMEMIRROR_H
#include "AssetConverterLib_CBoneNameMirror.h"
#define ASSETCONVERTERLIB_CBONENAMEMIRROR_H
#endif /* ASSETCONVERTERLIB_CBONENAMEMIRROR_H ? */

#ifndef ASSETCONVERTERLIB_CRIGMIRRORPLANE_H
#include "AssetConverterLib_CRigMirrorPlane.h"
#define ASSETCONVERTERLIB_CRIGMIRRORPLANE_H
#endif /* ASSETCONVERTERLIB_CRIGMIRRORPLANE_H ? */

#ifndef ASSETCONVERTERLIB_CSKINWEIGHTMIRROR_H
#include "AssetConverterLib_CSkinWeightMirror.h"
#define ASSETCONVERTERLIB_CSKINWEIGHTMIRROR_H
#endif /* ASSETCONVERTERLIB_CSKINWEIGHTMIRROR_H ? */

#include "AssetConverterLib_CRigEditApplier.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETCONVERTER {

/*-------------------------------------------------------------------------//
//                                                                         //
//      GLOBAL VARS                                                        //
//                                                                         //
//-------------------------------------------------------------------------*/

const CORE::CString CRigEditApplier::TypeName = "RigEdit";

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

typedef GUCEF::vector< UInt32 > TUInt32List;

CORE::CString
SubMeshKey( UInt32 mesh, UInt32 subMesh )
{
    return CORE::UInt32ToString( mesh ) + ":" + CORE::UInt32ToString( subMesh );
}

CORE::CString
Text( const CORE::CDataNode& op, const char* name, const CORE::CString& defaultValue = CORE::CString::Empty )
{
    return op.GetAttributeValueOrChildValueByName( name ).AsString( defaultValue );
}

void
DepthFirstFrom( const CAssetScene& scene, UInt32 node, TUInt32List& order, UInt32 depth )
{
    if ( depth > scene.m_nodes.size() )
        return;
    order.push_back( node );
    const CAssetNode::TUInt32Vector& children = scene.m_nodes[ node ].children;
    for ( size_t c=0; c<children.size(); ++c )
        if ( children[ c ] < scene.m_nodes.size() )
            DepthFirstFrom( scene, children[ c ], order, depth+1 );
}

/** Squared distance of the point p to the segment a-b (a point when a == b) */
Float32
SquaredSegmentDistance( const Float32* p, const MATH::TFloat32Vector3D& a, const MATH::TFloat32Vector3D& b )
{
    const Float32 abx = b.x - a.x, aby = b.y - a.y, abz = b.z - a.z;
    const Float32 apx = p[ 0 ] - a.x, apy = p[ 1 ] - a.y, apz = p[ 2 ] - a.z;
    const Float32 length2 = abx*abx + aby*aby + abz*abz;
    Float32 t = 0.0f;
    if ( length2 > 0.0f )
    {
        t = ( apx*abx + apy*aby + apz*abz ) / length2;
        if ( t < 0.0f ) t = 0.0f;
        if ( t > 1.0f ) t = 1.0f;
    }
    const Float32 dx = apx - t*abx, dy = apy - t*aby, dz = apz - t*abz;
    return dx*dx + dy*dy + dz*dz;
}

/** Splits a matrix into the transform (shear is dropped); false (translation only) for a matrix without three axes */
bool
ToTransform( const MATH::TFloat32Matrix4D& m, MATH::TFloat32Transform3D& transform )
{
    MATH::TFloat32Vector3D t;
    MATH::TFloat32Quaternion r;
    MATH::TFloat32Vector3D s;
    if ( m.Decompose( t, r, s ) )
    {
        transform = MATH::TFloat32Transform3D( t, r, s );
        return true;
    }
    if ( CRigEditDocument::MatrixToTransform( m, transform ) )
        return true;
    transform = MATH::TFloat32Transform3D( m.GetTranslation(), MATH::TFloat32Quaternion(), MATH::TFloat32Vector3D::One() );
    return false;
}

void
RemoveValue( CAssetNode::TUInt32Vector& list, UInt32 value )
{
    CAssetNode::TUInt32Vector kept;
    kept.reserve( list.size() );
    for ( size_t i=0; i<list.size(); ++i )
        if ( list[ i ] != value )
            kept.push_back( list[ i ] );
    list = kept;
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CRigEditApplier::CRigEditApplier( void )
    : m_document( GUCEF_NULL )
    , m_scene( GUCEF_NULL )
    , m_report( GUCEF_NULL )
    , m_skin( -1 )
    , m_skinName()
    , m_drifted()
    , m_newBones()
    , m_pendingMesh()
    , m_pendingSubMesh()
    , m_pendingVertex()
    , m_pendingWeight()
    , m_pendingFallback()
    , m_outcomes( GUCEF_DATATYPE_ARRAY )
    , m_roles( GUCEF_DATATYPE_OBJECT )
    , m_applied( 0 )
    , m_skipped( 0 )
    , m_degraded( 0 )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

Int32
CRigEditApplier::GetSkinIndex( void ) const
{GUCEF_TRACE;

    return m_skin;
}

/*-------------------------------------------------------------------------*/

const CORE::CDataNode&
CRigEditApplier::GetOutcomes( void ) const
{GUCEF_TRACE;

    return m_outcomes;
}

/*-------------------------------------------------------------------------*/

const CORE::CDataNode&
CRigEditApplier::GetRoles( void ) const
{GUCEF_TRACE;

    return m_roles;
}

/*-------------------------------------------------------------------------*/

UInt32
CRigEditApplier::GetAppliedCount( void ) const
{GUCEF_TRACE;

    return m_applied;
}

/*-------------------------------------------------------------------------*/

UInt32
CRigEditApplier::GetSkippedCount( void ) const
{GUCEF_TRACE;

    return m_skipped;
}

/*-------------------------------------------------------------------------*/

UInt32
CRigEditApplier::GetDegradedCount( void ) const
{GUCEF_TRACE;

    return m_degraded;
}

/*-------------------------------------------------------------------------*/

bool
CRigEditApplier::IsSubMeshDrifted( UInt32 mesh, UInt32 subMesh ) const
{GUCEF_TRACE;

    return m_drifted.find( SubMeshKey( mesh, subMesh ) ) != m_drifted.end();
}

/*-------------------------------------------------------------------------*/

bool
CRigEditApplier::Apply( const CRigEditDocument& document, CAssetScene& scene, CConversionReport& report, const CORE::CString& currentSourceSha256 )
{GUCEF_TRACE;

    if ( !Begin( document, scene, report, currentSourceSha256 ) )
        return false;
    const UInt32 count = document.GetOperationCount();
    for ( UInt32 i=0; i<count; ++i )
    {
        const CORE::CDataNode* op = document.GetOperation( i );
        if ( GUCEF_NULL != op )
            ApplyOperation( *op );
    }
    Finish();
    GUCEF_DEBUG_LOG( CORE::LOGLEVEL_NORMAL, "RigEditApplier: " << m_applied << " operation(s) applied, " << m_degraded << " degraded, " << m_skipped << " skipped" );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CRigEditApplier::Begin( const CRigEditDocument& document, CAssetScene& scene, CConversionReport& report, const CORE::CString& currentSourceSha256 )
{GUCEF_TRACE;

    m_document = &document;
    m_scene = &scene;
    m_report = &report;
    m_skin = -1;
    m_skinName.Clear();
    m_drifted.clear();
    m_newBones.clear();
    m_pendingMesh.clear();
    m_pendingSubMesh.clear();
    m_pendingVertex.clear();
    m_pendingWeight.clear();
    m_pendingFallback.clear();
    m_outcomes = CORE::CDataNode( GUCEF_DATATYPE_ARRAY );
    m_roles = CORE::CDataNode( GUCEF_DATATYPE_OBJECT );
    m_applied = 0;
    m_skipped = 0;
    m_degraded = 0;

    if ( document.GetVersion() > CRigEditDocument::CurrentVersion )
    {
        report.AddError( TypeName, scene.m_name, "the rig edit document has a newer version than this converter reads; cooked without rig edits" );
        return false;
    }

    const CORE::CDataNode* base = document.GetBase();
    CORE::CDataNode emptyBase;
    if ( GUCEF_NULL == base )
        base = &emptyBase;

    // the skin the operations work on
    m_skinName = Text( *base, "skin" );
    for ( size_t s=0; s<scene.m_skins.size() && m_skin < 0; ++s )
        if ( !m_skinName.IsNULLOrEmpty() && scene.m_skins[ s ].name == m_skinName )
            m_skin = (Int32) s;
    if ( m_skin < 0 && !scene.m_skins.empty() )
    {
        m_skin = 0;
        if ( !m_skinName.IsNULLOrEmpty() )
            report.AddWarning( TypeName, scene.m_name, "the scene has no skin \"" + m_skinName + "\"; the edits apply to skin \"" + scene.m_skins[ 0 ].name + "\"" );
    }

    if ( m_skin >= 0 )
    {
        const CAssetSkin& skin = scene.m_skins[ m_skin ];
        const UInt32 baseJoints = base->GetAttributeValueOrChildValueByName( "jointCount" ).AsUInt32( 0 );
        if ( baseJoints > 0 && baseJoints != (UInt32) skin.joints.size() )
            report.AddWarning( TypeName, scene.m_name, "the skin has " + CORE::UInt32ToString( (UInt32) skin.joints.size() ) + " joints, the document was made for " +
                               CORE::UInt32ToString( baseJoints ) + "; operations on bones that are not there are skipped" );

        // the applier needs unique names: duplicates are only reachable as name#n
        CORE::CString::StringSet seen;
        CORE::CString::StringSet reported;
        for ( size_t j=0; j<skin.joints.size(); ++j )
        {
            if ( skin.joints[ j ] >= scene.m_nodes.size() )
                continue;
            const CORE::CString& name = scene.m_nodes[ skin.joints[ j ] ].name;
            if ( seen.find( name ) != seen.end() && reported.find( name ) == reported.end() )
            {
                report.AddWarning( TypeName, name, "more than one joint has this name: address them as " + name + "#n" );
                reported.insert( name );
            }
            seen.insert( name );
        }
    }

    // source drift: the fingerprints of the submeshes
    const CORE::CDataNode* subMeshes = base->FindChild( "subMeshes" );
    if ( GUCEF_NULL != subMeshes )
    {
        for ( const CORE::CDataNode* entry = subMeshes->GetFirstChild(); GUCEF_NULL != entry; entry = entry->GetNext() )
        {
            const UInt32 mesh = entry->GetAttributeValueOrChildValueByName( "mesh" ).AsUInt32( 0 );
            const UInt32 subMesh = entry->GetAttributeValueOrChildValueByName( "subMesh" ).AsUInt32( 0 );
            const UInt32 vertexCount = entry->GetAttributeValueOrChildValueByName( "vertexCount" ).AsUInt32( 0 );
            const CORE::CString hash = Text( *entry, "positionHash" );
            bool same = mesh < scene.m_meshes.size() && subMesh < scene.m_meshes[ mesh ].subMeshes.size();
            if ( same )
            {
                const CAssetSubMesh& current = scene.m_meshes[ mesh ].subMeshes[ subMesh ];
                same = current.GetVertexCount() == vertexCount && ( hash.IsNULLOrEmpty() || hash == CRigEditDocument::ComputePositionHash( current ) );
            }
            if ( !same )
            {
                m_drifted.insert( SubMeshKey( mesh, subMesh ) );
                report.AddWarning( TypeName, "mesh " + SubMeshKey( mesh, subMesh ), "the submesh differs from the one the rig edits were made on; its weight sets are transferred by closest point when they carry positions, else skipped" );
            }
        }
    }
    const CORE::CString baseSha = Text( *base, "sourceSha256" );
    if ( !baseSha.IsNULLOrEmpty() && !currentSourceSha256.IsNULLOrEmpty() && baseSha != currentSourceSha256 && m_drifted.empty() )
        report.AddInfo( TypeName, scene.m_name, "source changed, topology equal" );
    return true;
}

/*-------------------------------------------------------------------------*/

void
CRigEditApplier::RecordOutcome( const CORE::CDataNode& op, const char* outcome, const CORE::CString& message )
{GUCEF_TRACE;

    CORE::CDataNode* entry = m_outcomes.AddChild( CORE::CString::Empty, GUCEF_DATATYPE_OBJECT );
    entry->SetAttribute( "id", op.GetAttributeValueOrChildValueByName( "id" ).AsUInt32( 0 ) );
    entry->SetAttribute( "op", Text( op, "op" ) );
    entry->SetAttribute( "outcome", outcome );
    if ( !message.IsNULLOrEmpty() )
        entry->SetAttribute( "message", message );
}

/*-------------------------------------------------------------------------*/

bool
CRigEditApplier::ApplyOperation( const CORE::CDataNode& op )
{GUCEF_TRACE;

    if ( GUCEF_NULL == m_scene || GUCEF_NULL == m_report || GUCEF_NULL == m_document )
        return false;

    const CORE::CString kind = Text( op, "op" );
    const CORE::CString subject = "operation " + Text( op, "id" ) + " (" + kind + ")";
    CORE::CString message;
    bool degraded = false;
    bool ok = false;
    if ( kind == CRigEditDocument::OpAddBone )
        ok = AddBone( op, message );
    else if ( kind == CRigEditDocument::OpAddChain )
        ok = AddChain( op, message );
    else if ( kind == CRigEditDocument::OpInsertBone )
        ok = InsertBone( op, message );
    else if ( kind == CRigEditDocument::OpDeleteBone )
        ok = DeleteBone( op, message, degraded );
    else if ( kind == CRigEditDocument::OpRenameBone )
        ok = RenameBone( op, message );
    else if ( kind == CRigEditDocument::OpReparentBone )
        ok = ReparentBone( op, message );
    else if ( kind == CRigEditDocument::OpSetBind )
        ok = SetBind( op, message );
    else if ( kind == CRigEditDocument::OpSetRole )
        ok = SetRole( op, message );
    else if ( kind == CRigEditDocument::OpAutoWeights || kind == CRigEditDocument::OpPaintWeights || kind == CRigEditDocument::OpSetWeights )
        ok = ApplyWeights( op, message, degraded );
    else if ( kind == CRigEditDocument::OpMirrorBones )
        ok = MirrorBones( op, message, degraded );
    else
        message = "unknown operation";

    if ( !ok )
    {
        ++m_skipped;
        RecordOutcome( op, "skipped", message );
        m_report->AddSkipped( TypeName, subject, message );
        return false;
    }
    if ( degraded )
    {
        ++m_degraded;
        RecordOutcome( op, "degraded", message );
        m_report->AddApproximation( TypeName, subject, message );
        return true;
    }
    ++m_applied;
    RecordOutcome( op, "applied", message );
    if ( !message.IsNULLOrEmpty() )
        m_report->AddInfo( TypeName, subject, message );
    return true;
}

/*-------------------------------------------------------------------------*/

void
CRigEditApplier::DepthFirst( TUInt32Vector& order ) const
{GUCEF_TRACE;

    order.clear();
    for ( size_t r=0; r<m_scene->m_rootNodes.size(); ++r )
        if ( m_scene->m_rootNodes[ r ] < m_scene->m_nodes.size() )
            DepthFirstFrom( *m_scene, m_scene->m_rootNodes[ r ], order, 0 );
}

/*-------------------------------------------------------------------------*/

bool
CRigEditApplier::NameExists( const CORE::CString& name ) const
{GUCEF_TRACE;

    return m_scene->FindNode( name ) >= 0;
}

/*-------------------------------------------------------------------------*/

Int32
CRigEditApplier::ResolveNode( const CORE::CString& name, CORE::CString& message ) const
{GUCEF_TRACE;

    if ( name.IsNULLOrEmpty() )
    {
        message = "no bone is named";
        return -1;
    }
    Int32 found = -1;
    UInt32 matches = 0;
    for ( size_t n=0; n<m_scene->m_nodes.size(); ++n )
    {
        if ( m_scene->m_nodes[ n ].name == name )
        {
            if ( 0 == matches )
                found = (Int32) n;
            ++matches;
        }
    }
    if ( 1 == matches )
        return found;
    if ( matches > 1 )
    {
        message = "\"" + name + "\" names more than one node: address it as " + name + "#n";
        return -1;
    }

    // name#n: the n-th node of that name in depth-first order
    const Int32 hash = name.HasChar( '#', false );
    if ( hash > 0 && (UInt32) hash + 1 < name.Length() )
    {
        const CORE::CString baseName = name.SubstrFromRange( 0, (UInt32) hash );
        const CORE::CString number = name.SubstrFromRange( (UInt32) hash + 1, name.Length() );
        const Int32 occurrence = CORE::StringToInt32( number, -1 );
        if ( occurrence >= 0 && CORE::Int32ToString( occurrence ) == number )
        {
            TUInt32Vector order;
            DepthFirst( order );
            Int32 seen = 0;
            for ( size_t i=0; i<order.size(); ++i )
            {
                if ( m_scene->m_nodes[ order[ i ] ].name != baseName )
                    continue;
                if ( seen == occurrence )
                    return (Int32) order[ i ];
                ++seen;
            }
        }
    }
    message = "there is no bone \"" + name + "\"";
    return -1;
}

/*-------------------------------------------------------------------------*/

Int32
CRigEditApplier::JointIndexOf( UInt32 node ) const
{GUCEF_TRACE;

    if ( m_skin < 0 )
        return -1;
    const CAssetSkin& skin = m_scene->m_skins[ m_skin ];
    for ( size_t j=0; j<skin.joints.size(); ++j )
        if ( skin.joints[ j ] == node )
            return (Int32) j;
    return -1;
}

/*-------------------------------------------------------------------------*/

CRigEditApplier::TMatrix
CRigEditApplier::GetBindWorld( UInt32 node ) const
{GUCEF_TRACE;

    const Int32 joint = JointIndexOf( node );
    if ( joint >= 0 && (size_t) joint < m_scene->m_skins[ m_skin ].inverseBindMatrices.size() )
        return m_scene->m_skins[ m_skin ].inverseBindMatrices[ joint ].Inverse();
    return m_scene->GetWorldMatrix( node );
}

/*-------------------------------------------------------------------------*/

bool
CRigEditApplier::SetLocalFromBind( UInt32 node, const TMatrix& bindWorld )
{GUCEF_TRACE;

    const Int32 parent = m_scene->m_nodes[ node ].parent;
    const TMatrix parentBind = parent >= 0 ? GetBindWorld( (UInt32) parent ) : TMatrix::Identity();
    return ToTransform( parentBind.Inverse() * bindWorld, m_scene->m_nodes[ node ].transform );
}

/*-------------------------------------------------------------------------*/

void
CRigEditApplier::SetParentKeepWorld( UInt32 node, Int32 newParent )
{GUCEF_TRACE;

    CAssetScene& scene = *m_scene;
    const TMatrix world = scene.GetWorldMatrix( node );
    const Int32 oldParent = scene.m_nodes[ node ].parent;
    if ( oldParent >= 0 )
        RemoveValue( scene.m_nodes[ oldParent ].children, node );
    else
        RemoveValue( scene.m_rootNodes, node );
    scene.m_nodes[ node ].parent = newParent;
    if ( newParent >= 0 )
        scene.m_nodes[ newParent ].children.push_back( node );
    else
        scene.m_rootNodes.push_back( node );
    const TMatrix parentWorld = newParent >= 0 ? scene.GetWorldMatrix( (UInt32) newParent ) : TMatrix::Identity();
    ToTransform( parentWorld.Inverse() * world, scene.m_nodes[ node ].transform );
}

/*-------------------------------------------------------------------------*/

bool
CRigEditApplier::EnsureSkin( void )
{GUCEF_TRACE;

    if ( m_skin >= 0 )
        return true;
    CAssetScene& scene = *m_scene;
    const CORE::CString skinName = m_skinName.IsNULLOrEmpty() ? CORE::CString( "Armature" ) : m_skinName;
    const CORE::CString rootJointName = NameExists( "Root" ) ? CORE::CString( "RigEditRoot" ) : CORE::CString( "Root" );
    const UInt32 root = scene.AddNode( skinName, -1 );
    const UInt32 joint = scene.AddNode( rootJointName, (Int32) root );
    CAssetSkin skin;
    skin.name = skinName;
    skin.skeletonRoot = (Int32) root;
    skin.joints.push_back( joint );
    skin.inverseBindMatrices.push_back( TMatrix::Identity() );
    scene.m_skins.push_back( skin );
    m_skin = (Int32) scene.m_skins.size() - 1;
    m_report->AddInfo( TypeName, skinName, "the scene had no skin: added skin \"" + skinName + "\" with root joint \"" + rootJointName + "\"" );
    return true;
}

/*-------------------------------------------------------------------------*/

UInt32
CRigEditApplier::AddJoint( const CORE::CString& name, Int32 parent, const TMatrix& bindWorld )
{GUCEF_TRACE;

    const UInt32 node = m_scene->AddNode( name, parent );
    SetLocalFromBind( node, bindWorld );
    CAssetSkin& skin = m_scene->m_skins[ m_skin ];
    skin.joints.push_back( node );
    skin.inverseBindMatrices.push_back( bindWorld.Inverse() );
    m_newBones.push_back( name );
    return node;
}

/*-------------------------------------------------------------------------*/

Int32
CRigEditApplier::NearestJoint( const Float32* position, const TUInt32Vector& candidates ) const
{GUCEF_TRACE;

    Int32 best = -1;
    Float32 bestDistance = 0.0f;
    for ( size_t c=0; c<candidates.size(); ++c )
    {
        const UInt32 node = candidates[ c ];
        const MATH::TFloat32Vector3D a = GetBindWorld( node ).GetTranslation();
        Float32 distance = SquaredSegmentDistance( position, a, a );
        const CAssetNode::TUInt32Vector& children = m_scene->m_nodes[ node ].children;
        for ( size_t k=0; k<children.size(); ++k )
        {
            if ( JointIndexOf( children[ k ] ) < 0 )
                continue;
            const Float32 d = SquaredSegmentDistance( position, a, GetBindWorld( children[ k ] ).GetTranslation() );
            if ( d < distance )
                distance = d;
        }
        if ( best < 0 || distance < bestDistance )
        {
            best = (Int32) node;
            bestDistance = distance;
        }
    }
    return best;
}

/*-------------------------------------------------------------------------*/

void
CRigEditApplier::WidenInfluences( CAssetSubMesh& subMesh, UInt32 influences )
{GUCEF_TRACE;

    const UInt32 old = subMesh.m_influencesPerVertex;
    if ( influences <= old )
        return;
    const UInt32 vertexCount = subMesh.GetVertexCount();
    CAssetSubMesh::TUInt32Vector joints( (size_t) vertexCount * influences, 0 );
    CAssetSubMesh::TFloatVector weights( (size_t) vertexCount * influences, 0.0f );
    if ( old > 0 && subMesh.m_joints.size() == (size_t) vertexCount * old && subMesh.m_weights.size() == (size_t) vertexCount * old )
    {
        for ( UInt32 v=0; v<vertexCount; ++v )
        {
            for ( UInt32 k=0; k<old; ++k )
            {
                joints[ (size_t) v * influences + k ] = subMesh.m_joints[ (size_t) v * old + k ];
                weights[ (size_t) v * influences + k ] = subMesh.m_weights[ (size_t) v * old + k ];
            }
        }
    }
    subMesh.m_joints = joints;
    subMesh.m_weights = weights;
    subMesh.m_influencesPerVertex = influences;
}

/*-------------------------------------------------------------------------*/

void
CRigEditApplier::AddInfluence( CAssetSubMesh& subMesh, UInt32 vertex, UInt32 joint, Float32 weight )
{GUCEF_TRACE;

    UInt32 influences = subMesh.m_influencesPerVertex;
    for ( UInt32 k=0; k<influences; ++k )
    {
        const size_t at = (size_t) vertex * influences + k;
        if ( subMesh.m_joints[ at ] == joint && subMesh.m_weights[ at ] > 0.0f )
        {
            subMesh.m_weights[ at ] += weight;
            return;
        }
    }
    for ( UInt32 k=0; k<influences; ++k )
    {
        const size_t at = (size_t) vertex * influences + k;
        if ( subMesh.m_weights[ at ] <= 0.0f )
        {
            subMesh.m_joints[ at ] = joint;
            subMesh.m_weights[ at ] = weight;
            return;
        }
    }
    WidenInfluences( subMesh, influences + 1 );
    influences = subMesh.m_influencesPerVertex;
    subMesh.m_joints[ (size_t) vertex * influences + influences - 1 ] = joint;
    subMesh.m_weights[ (size_t) vertex * influences + influences - 1 ] = weight;
}

/*-------------------------------------------------------------------------*/

void
CRigEditApplier::NormaliseVertex( CAssetSubMesh& subMesh, UInt32 vertex )
{GUCEF_TRACE;

    const UInt32 influences = subMesh.m_influencesPerVertex;
    Float32 sum = 0.0f;
    for ( UInt32 k=0; k<influences; ++k )
        sum += subMesh.m_weights[ (size_t) vertex * influences + k ];
    if ( sum <= 0.0f )
        return;
    for ( UInt32 k=0; k<influences; ++k )
        subMesh.m_weights[ (size_t) vertex * influences + k ] /= sum;
}

/*-------------------------------------------------------------------------*/

bool
CRigEditApplier::AddBone( const CORE::CDataNode& op, CORE::CString& message )
{GUCEF_TRACE;

    const CORE::CString name = Text( op, "name" );
    if ( name.IsNULLOrEmpty() )
    {
        message = "the bone has no name";
        return false;
    }
    if ( NameExists( name ) )
    {
        message = "a bone \"" + name + "\" already exists: the existing bone is kept";
        return false;
    }
    const CORE::CDataNode* bind = op.FindChild( "bindWorld" );
    MATH::TFloat32Transform3D transform;
    if ( GUCEF_NULL == bind || !CRigEditDocument::ReadTransform( *bind, transform ) )
    {
        message = "the bone has no valid bindWorld";
        return false;
    }
    const CORE::CString parentName = Text( op, "parent" );
    Int32 parent = -1;
    if ( !parentName.IsNULLOrEmpty() )
    {
        parent = ResolveNode( parentName, message );
        if ( parent < 0 )
            return false;
    }
    EnsureSkin();
    if ( parent < 0 )
        parent = (Int32) m_scene->m_skins[ m_skin ].joints[ 0 ];
    AddJoint( name, parent, transform.ToMatrix() );
    const CORE::CString role = Text( op, "role" );
    if ( !role.IsNULLOrEmpty() )
        m_roles.SetAttribute( name, role );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CRigEditApplier::AddChain( const CORE::CDataNode& op, CORE::CString& message )
{GUCEF_TRACE;

    const CORE::CDataNode* joints = op.FindChild( "joints" );
    if ( GUCEF_NULL == joints || !joints->HasChildren() )
    {
        message = "the chain has no joints";
        return false;
    }

    // check everything first: the chain goes in whole or not at all
    CORE::CString::StringVector names;
    GUCEF::vector< TMatrix > binds;
    CORE::CString::StringSet unique;
    for ( const CORE::CDataNode* joint = joints->GetFirstChild(); GUCEF_NULL != joint; joint = joint->GetNext() )
    {
        const CORE::CString name = Text( *joint, "name" );
        if ( name.IsNULLOrEmpty() || unique.find( name ) != unique.end() )
        {
            message = "the chain has a joint without a name or a name twice";
            return false;
        }
        if ( NameExists( name ) )
        {
            message = "a bone \"" + name + "\" already exists: the chain is not added, the existing bone is kept";
            return false;
        }
        const CORE::CDataNode* bind = joint->FindChild( "bindWorld" );
        MATH::TFloat32Transform3D transform;
        if ( GUCEF_NULL == bind || !CRigEditDocument::ReadTransform( *bind, transform ) )
        {
            message = "joint \"" + name + "\" has no valid bindWorld";
            return false;
        }
        unique.insert( name );
        names.push_back( name );
        binds.push_back( transform.ToMatrix() );
    }
    const CORE::CString attachName = Text( op, "attach" );
    Int32 parent = -1;
    if ( !attachName.IsNULLOrEmpty() )
    {
        parent = ResolveNode( attachName, message );
        if ( parent < 0 )
            return false;
    }
    EnsureSkin();
    if ( parent < 0 )
        parent = (Int32) m_scene->m_skins[ m_skin ].joints[ 0 ];
    const CORE::CString role = Text( op, "role" );
    for ( size_t i=0; i<names.size(); ++i )
    {
        parent = (Int32) AddJoint( names[ i ], parent, binds[ i ] );
        if ( !role.IsNULLOrEmpty() )
            m_roles.SetAttribute( names[ i ], role );
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CRigEditApplier::InsertBone( const CORE::CDataNode& op, CORE::CString& message )
{GUCEF_TRACE;

    const Int32 bone = ResolveNode( Text( op, "bone" ), message );
    if ( bone < 0 )
        return false;
    const Int32 boneJoint = JointIndexOf( (UInt32) bone );
    if ( boneJoint < 0 )
    {
        message = "\"" + m_scene->m_nodes[ bone ].name + "\" is not a joint of the skin";
        return false;
    }
    const CORE::CString name = Text( op, "name" );
    if ( name.IsNULLOrEmpty() || NameExists( name ) )
    {
        message = "the new bone has no name or \"" + name + "\" already exists";
        return false;
    }
    const Float32 at = op.GetAttributeValueOrChildValueByName( "at" ).AsFloat32( 0.5f );
    if ( !( at > 0.0f && at < 1.0f ) )
    {
        message = "\"at\" must lie between 0 and 1";
        return false;
    }

    // the child joint the bone points to
    Int32 child = -1;
    const CORE::CString childName = Text( op, "child" );
    if ( !childName.IsNULLOrEmpty() )
    {
        child = ResolveNode( childName, message );
        if ( child < 0 )
            return false;
        if ( m_scene->m_nodes[ child ].parent != bone || JointIndexOf( (UInt32) child ) < 0 )
        {
            message = "\"" + childName + "\" is not a child joint of the bone";
            return false;
        }
    }
    else
    {
        const CAssetNode::TUInt32Vector& children = m_scene->m_nodes[ bone ].children;
        UInt32 count = 0;
        for ( size_t c=0; c<children.size(); ++c )
        {
            if ( JointIndexOf( children[ c ] ) >= 0 )
            {
                child = (Int32) children[ c ];
                ++count;
            }
        }
        if ( 1 != count )
        {
            message = "the bone has " + CORE::UInt32ToString( count ) + " child joints: name the \"child\" to split towards";
            return false;
        }
    }

    const TMatrix boneBind = GetBindWorld( (UInt32) bone );
    const MATH::TFloat32Vector3D a = boneBind.GetTranslation();
    const MATH::TFloat32Vector3D b = GetBindWorld( (UInt32) child ).GetTranslation();
    TMatrix bind = boneBind;
    const CORE::CDataNode* bindNode = op.FindChild( "bindWorld" );
    MATH::TFloat32Transform3D transform;
    if ( GUCEF_NULL != bindNode && CRigEditDocument::ReadTransform( *bindNode, transform ) )
    {
        bind = transform.ToMatrix();
    }
    else
    {
        bind( 0, 3 ) = a.x + ( b.x - a.x ) * at;
        bind( 1, 3 ) = a.y + ( b.y - a.y ) * at;
        bind( 2, 3 ) = a.z + ( b.z - a.z ) * at;
    }

    const UInt32 node = AddJoint( name, bone, bind );
    const UInt32 newJoint = (UInt32) JointIndexOf( node );
    SetParentKeepWorld( (UInt32) child, (Int32) node );

    // the vertices of the bone past the split go to the new bone, weight unchanged
    const Float32 abx = b.x - a.x, aby = b.y - a.y, abz = b.z - a.z;
    const Float32 length2 = abx*abx + aby*aby + abz*abz;
    if ( length2 <= 0.0f )
        return true;
    TUInt32Vector meshes;
    CSkinWeightMirror::GetSkinnedMeshes( *m_scene, m_skin, meshes );
    for ( size_t m=0; m<meshes.size(); ++m )
    {
        CAssetMesh& mesh = m_scene->m_meshes[ meshes[ m ] ];
        for ( size_t s=0; s<mesh.subMeshes.size(); ++s )
        {
            CAssetSubMesh& subMesh = mesh.subMeshes[ s ];
            const UInt32 influences = subMesh.m_influencesPerVertex;
            if ( !subMesh.IsSkinned() )
                continue;
            const UInt32 vertexCount = subMesh.GetVertexCount();
            for ( UInt32 v=0; v<vertexCount; ++v )
            {
                const Float32* p = &subMesh.m_positions[ (size_t) v * 3 ];
                const Float32 t = ( ( p[ 0 ] - a.x ) * abx + ( p[ 1 ] - a.y ) * aby + ( p[ 2 ] - a.z ) * abz ) / length2;
                if ( t <= at )
                    continue;
                for ( UInt32 k=0; k<influences; ++k )
                {
                    const size_t i = (size_t) v * influences + k;
                    if ( subMesh.m_joints[ i ] == (UInt32) boneJoint && subMesh.m_weights[ i ] > 0.0f )
                        subMesh.m_joints[ i ] = newJoint;
                }
            }
        }
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CRigEditApplier::DeleteBone( const CORE::CDataNode& op, CORE::CString& message, bool& degraded )
{GUCEF_TRACE;

    const Int32 node = ResolveNode( Text( op, "bone" ), message );
    if ( node < 0 )
        return false;
    CAssetScene& scene = *m_scene;
    const CORE::CString boneName = scene.m_nodes[ node ].name;
    const CORE::CString mode = Text( op, "weightsTo", "parent" );
    if ( mode != "parent" && mode != "nearest" && mode != "nearestNew" && mode != "explicit" )
    {
        message = "unknown weightsTo \"" + mode + "\"";
        return false;
    }
    Int32 target = -1;
    if ( mode == "explicit" )
    {
        target = ResolveNode( Text( op, "target" ), message );
        if ( target < 0 )
            return false;
        if ( target == node || JointIndexOf( (UInt32) target ) < 0 )
        {
            message = "the explicit target must be another joint of the skin";
            return false;
        }
    }

    const Int32 parent = scene.m_nodes[ node ].parent;
    Int32 parentJoint = parent;
    while ( parentJoint >= 0 && JointIndexOf( (UInt32) parentJoint ) < 0 )
        parentJoint = scene.m_nodes[ parentJoint ].parent;

    // the children go to the parent, with their world transforms
    const CAssetNode::TUInt32Vector children = scene.m_nodes[ node ].children;
    for ( size_t c=0; c<children.size(); ++c )
        SetParentKeepWorld( children[ c ], parent );
    if ( m_skin >= 0 && scene.m_skins[ m_skin ].skeletonRoot == node )
        scene.m_skins[ m_skin ].skeletonRoot = parent >= 0 ? parent : ( children.empty() ? -1 : (Int32) children[ 0 ] );

    // the weights of the bone move
    const Int32 joint = JointIndexOf( (UInt32) node );
    if ( joint >= 0 )
    {
        CORE::CString how = mode;
        if ( mode == "parent" && parentJoint < 0 )
        {
            how = "nearest";
            degraded = true;
            message = "the bone has no parent joint: its weights went to the nearest bone";
        }
        TUInt32Vector candidates;
        const CAssetSkin& skin = scene.m_skins[ m_skin ];
        for ( size_t j=0; j<skin.joints.size(); ++j )
            if ( (Int32) skin.joints[ j ] != node )
                candidates.push_back( skin.joints[ j ] );
        const CORE::CString fallback = parentJoint >= 0 ? scene.m_nodes[ parentJoint ].name : CORE::CString::Empty;

        TUInt32Vector meshes;
        CSkinWeightMirror::GetSkinnedMeshes( scene, m_skin, meshes );
        for ( size_t m=0; m<meshes.size(); ++m )
        {
            CAssetMesh& mesh = scene.m_meshes[ meshes[ m ] ];
            for ( size_t s=0; s<mesh.subMeshes.size(); ++s )
            {
                CAssetSubMesh& subMesh = mesh.subMeshes[ s ];
                if ( !subMesh.IsSkinned() )
                    continue;
                const UInt32 vertexCount = subMesh.GetVertexCount();
                for ( UInt32 v=0; v<vertexCount; ++v )
                {
                    bool moved = false;
                    for ( UInt32 k=0; k<subMesh.m_influencesPerVertex; ++k )
                    {
                        const size_t i = (size_t) v * subMesh.m_influencesPerVertex + k;
                        if ( subMesh.m_joints[ i ] != (UInt32) joint || subMesh.m_weights[ i ] <= 0.0f )
                            continue;
                        const Float32 weight = subMesh.m_weights[ i ];
                        subMesh.m_weights[ i ] = 0.0f;
                        if ( how == "nearestNew" )
                        {
                            m_pendingMesh.push_back( meshes[ m ] );
                            m_pendingSubMesh.push_back( (UInt32) s );
                            m_pendingVertex.push_back( v );
                            m_pendingWeight.push_back( weight );
                            m_pendingFallback.push_back( fallback );
                            continue;
                        }
                        Int32 destination = -1;
                        if ( how == "parent" )
                            destination = parentJoint;
                        else if ( how == "explicit" )
                            destination = target;
                        else
                            destination = NearestJoint( &subMesh.m_positions[ (size_t) v * 3 ], candidates );
                        if ( destination < 0 )
                            continue;
                        AddInfluence( subMesh, v, (UInt32) JointIndexOf( (UInt32) destination ), weight );
                        moved = true;
                    }
                    if ( moved )
                        NormaliseVertex( subMesh, v );
                }
            }
        }
    }

    // the bone goes; the skin joints and the submesh joint indices follow (RemoveNodes)
    CAssetScene::TUInt32Set removed;
    removed.insert( (UInt32) node );
    scene.RemoveNodes( removed );
    m_roles.DelAttribute( boneName );
    CORE::CString::StringVector kept;
    for ( size_t i=0; i<m_newBones.size(); ++i )
        if ( m_newBones[ i ] != boneName )
            kept.push_back( m_newBones[ i ] );
    m_newBones = kept;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CRigEditApplier::RenameBone( const CORE::CDataNode& op, CORE::CString& message )
{GUCEF_TRACE;

    const Int32 node = ResolveNode( Text( op, "from" ), message );
    if ( node < 0 )
        return false;
    const CORE::CString to = Text( op, "to" );
    if ( to.IsNULLOrEmpty() || NameExists( to ) )
    {
        message = "the new name is empty or \"" + to + "\" already exists";
        return false;
    }
    const CORE::CString from = m_scene->m_nodes[ node ].name;
    m_scene->m_nodes[ node ].name = to;
    const CORE::CVariant role = m_roles.GetAttributeValue( from );
    if ( !role.IsNULLOrEmpty() )
    {
        m_roles.SetAttribute( to, role );
        m_roles.DelAttribute( from );
    }
    for ( size_t i=0; i<m_newBones.size(); ++i )
        if ( m_newBones[ i ] == from )
            m_newBones[ i ] = to;
    message = "animation clips elsewhere that name \"" + from + "\" are not changed";
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CRigEditApplier::ReparentBone( const CORE::CDataNode& op, CORE::CString& message )
{GUCEF_TRACE;

    const Int32 node = ResolveNode( Text( op, "name" ), message );
    if ( node < 0 )
        return false;
    const CORE::CString parentName = Text( op, "parent" );
    Int32 parent = -1;
    if ( !parentName.IsNULLOrEmpty() )
    {
        parent = ResolveNode( parentName, message );
        if ( parent < 0 )
            return false;
        if ( m_scene->IsInSubtree( (UInt32) parent, (UInt32) node ) )
        {
            message = "\"" + parentName + "\" is \"" + m_scene->m_nodes[ node ].name + "\" or below it: that would make a cycle";
            return false;
        }
    }
    if ( m_scene->m_nodes[ node ].parent != parent )
        SetParentKeepWorld( (UInt32) node, parent );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CRigEditApplier::SetBind( const CORE::CDataNode& op, CORE::CString& message )
{GUCEF_TRACE;

    const Int32 node = ResolveNode( Text( op, "bone" ), message );
    if ( node < 0 )
        return false;
    const CORE::CDataNode* bindNode = op.FindChild( "bindWorld" );
    MATH::TFloat32Transform3D transform;
    if ( GUCEF_NULL == bindNode || !CRigEditDocument::ReadTransform( *bindNode, transform ) )
    {
        message = "no valid bindWorld";
        return false;
    }
    const CORE::CString children = Text( op, "children", "keep" );
    if ( children != "keep" && children != "follow" )
    {
        message = "unknown children mode \"" + children + "\"";
        return false;
    }
    CAssetScene& scene = *m_scene;
    const TMatrix bind = transform.ToMatrix();
    const TMatrix oldBind = GetBindWorld( (UInt32) node );

    if ( children == "follow" && m_skin >= 0 )
    {
        // the joints below move along: their binds change by the same rigid step, their node transforms stay
        const TMatrix step = bind * oldBind.Inverse();
        CAssetSkin& skin = scene.m_skins[ m_skin ];
        for ( size_t j=0; j<skin.joints.size() && j<skin.inverseBindMatrices.size(); ++j )
        {
            const UInt32 d = skin.joints[ j ];
            if ( (Int32) d == node || !scene.IsInSubtree( d, (UInt32) node ) )
                continue;
            skin.inverseBindMatrices[ j ] = ( step * skin.inverseBindMatrices[ j ].Inverse() ).Inverse();
        }
    }

    SetJointBind( (UInt32) node, bind, bind.Inverse(), children == "keep" );
    return true;
}

/*-------------------------------------------------------------------------*/

void
CRigEditApplier::SetJointBind( UInt32 node, const TMatrix& bindWorld, const TMatrix& inverseBind, bool keepChildren )
{GUCEF_TRACE;

    CAssetScene& scene = *m_scene;
    const CAssetNode::TUInt32Vector childList = scene.m_nodes[ node ].children;
    GUCEF::vector< TMatrix > childWorlds;
    for ( size_t c=0; c<childList.size(); ++c )
        childWorlds.push_back( scene.GetWorldMatrix( childList[ c ] ) );

    SetLocalFromBind( node, bindWorld );
    const Int32 joint = JointIndexOf( node );
    if ( joint >= 0 )
        scene.m_skins[ m_skin ].inverseBindMatrices[ joint ] = inverseBind;

    if ( keepChildren )
    {
        const TMatrix inverseWorld = scene.GetWorldMatrix( node ).Inverse();
        for ( size_t c=0; c<childList.size(); ++c )
            ToTransform( inverseWorld * childWorlds[ c ], scene.m_nodes[ childList[ c ] ].transform );
    }
}

/*-------------------------------------------------------------------------*/

bool
CRigEditApplier::SetRole( const CORE::CDataNode& op, CORE::CString& message )
{GUCEF_TRACE;

    const Int32 node = ResolveNode( Text( op, "bone" ), message );
    if ( node < 0 )
        return false;
    const CORE::CString role = Text( op, "role" );
    if ( role.IsNULLOrEmpty() )
        m_roles.DelAttribute( m_scene->m_nodes[ node ].name );
    else
        m_roles.SetAttribute( m_scene->m_nodes[ node ].name, role );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CRigEditApplier::ApplyWeights( const CORE::CDataNode& op, CORE::CString& message, bool& degraded )
{GUCEF_TRACE;

    CRigEditWeightSet set;
    if ( !m_document->GetWeightSet( Text( op, "result" ), set, message ) )
        return false;
    CAssetScene& scene = *m_scene;
    if ( set.mesh >= scene.m_meshes.size() || set.subMesh >= scene.m_meshes[ set.mesh ].subMeshes.size() )
    {
        message = "the weight set names submesh " + SubMeshKey( set.mesh, set.subMesh ) + ", which the scene does not have";
        return false;
    }
    CAssetSubMesh& subMesh = scene.m_meshes[ set.mesh ].subMeshes[ set.subMesh ];
    CORE::CString transferMessage;
    if ( IsSubMeshDrifted( set.mesh, set.subMesh ) )
    {
        // each vertex of the changed submesh takes the weights of the nearest stored position of the set
        if ( !set.HasPositions() )
        {
            message = "submesh " + SubMeshKey( set.mesh, set.subMesh ) + " no longer matches the fingerprint of the document and the weight set has no positions; re-run the weights";
            return false;
        }
        CSkinWeightTransfer transfer;
        CSkinWeightTransfer::SSettings settings;
        settings.maxInfluences = set.influences;
        settings.minWeight = 0.0;
        CSkinWeightTransfer::SStatistics statistics;
        CRigEditWeightSet transferred;
        CORE::CString problem;
        if ( !transfer.AddSourceWeightSet( set, problem ) || !transfer.Build( problem ) ||
             !transfer.Transfer( subMesh, set.mesh, set.subMesh, CSkinWeightTransfer::TMatrix::Identity(), settings, transferred, statistics, problem ) )
        {
            message = "submesh " + SubMeshKey( set.mesh, set.subMesh ) + " changed and its weight set could not be transferred: " + problem + "; re-run the weights";
            return false;
        }
        if ( 0 == transferred.GetVertexCount() )
        {
            message = "submesh " + SubMeshKey( set.mesh, set.subMesh ) + " changed and none of its vertices lies near a vertex of the weight set; re-run the weights";
            return false;
        }
        transferMessage = "submesh " + SubMeshKey( set.mesh, set.subMesh ) + " changed: the weights of " + CORE::UInt32ToString( set.GetVertexCount() ) +
                          " vertices were transferred by closest point onto " + CORE::UInt32ToString( transferred.GetVertexCount() ) + " vertices; re-run the weights for exact results";
        set = transferred;
        degraded = true;
    }
    const UInt32 vertexCount = subMesh.GetVertexCount();
    for ( size_t i=0; i<set.vertices.size(); ++i )
    {
        if ( set.vertices[ i ] >= vertexCount )
        {
            message = "the weight set lists vertex " + CORE::UInt32ToString( set.vertices[ i ] ) + " of a submesh of " + CORE::UInt32ToString( vertexCount );
            return false;
        }
    }
    EnsureSkin();
    for ( size_t n=0; n<scene.m_nodes.size(); ++n )
    {
        if ( scene.m_nodes[ n ].mesh == (Int32) set.mesh && scene.m_nodes[ n ].skin >= 0 && scene.m_nodes[ n ].skin != m_skin )
        {
            message = "the mesh is skinned by another skin";
            return false;
        }
    }

    // the bone table, by name, to joints of the skin
    GUCEF::vector< Int32 > jointOf( set.boneTable.size(), -1 );
    CORE::CString missing;
    for ( size_t b=0; b<set.boneTable.size(); ++b )
    {
        CORE::CString ignored;
        const Int32 node = ResolveNode( set.boneTable[ b ], ignored );
        jointOf[ b ] = node >= 0 ? JointIndexOf( (UInt32) node ) : -1;
        if ( jointOf[ b ] < 0 )
        {
            if ( !missing.IsNULLOrEmpty() )
                missing += ", ";
            missing += set.boneTable[ b ];
        }
    }
    if ( !missing.IsNULLOrEmpty() )
    {
        degraded = true;
        message = "influences of bones that are not joints of the skin were left out: " + missing;
    }
    if ( !transferMessage.IsNULLOrEmpty() )
        message = message.IsNULLOrEmpty() ? transferMessage : transferMessage + "; " + message;

    // a submesh that was not skinned: every vertex on the root joint until the set says otherwise
    if ( !subMesh.IsSkinned() )
    {
        subMesh.m_influencesPerVertex = 0;
        subMesh.m_joints.clear();
        subMesh.m_weights.clear();
        WidenInfluences( subMesh, set.influences > 0 ? set.influences : 1 );
        for ( UInt32 v=0; v<vertexCount; ++v )
            subMesh.m_weights[ (size_t) v * subMesh.m_influencesPerVertex ] = 1.0f;
    }
    for ( size_t n=0; n<scene.m_nodes.size(); ++n )
        if ( scene.m_nodes[ n ].mesh == (Int32) set.mesh && scene.m_nodes[ n ].skin < 0 )
            scene.m_nodes[ n ].skin = m_skin;
    GUCEF::set< UInt32 > listed;
    WriteWeights( subMesh, set, jointOf, listed );

    // weights held for later placement on these vertices are replaced by the set
    DropPending( set.mesh, set.subMesh, listed );
    return true;
}

/*-------------------------------------------------------------------------*/

void
CRigEditApplier::WriteWeights( CAssetSubMesh& subMesh, const CRigEditWeightSet& set, const GUCEF::vector< Int32 >& jointOf, GUCEF::set< UInt32 >& listed )
{GUCEF_TRACE;

    WidenInfluences( subMesh, set.influences );
    for ( size_t i=0; i<set.vertices.size(); ++i )
    {
        const UInt32 v = set.vertices[ i ];
        listed.insert( v );
        const UInt32 influences = subMesh.m_influencesPerVertex;
        for ( UInt32 k=0; k<influences; ++k )
        {
            subMesh.m_joints[ (size_t) v * influences + k ] = 0;
            subMesh.m_weights[ (size_t) v * influences + k ] = 0.0f;
        }
        for ( UInt32 k=0; k<set.influences; ++k )
        {
            const Float32 weight = set.weights[ i * set.influences + k ];
            const Int32 joint = jointOf[ set.joints[ i * set.influences + k ] ];
            if ( weight <= 0.0f || joint < 0 )
                continue;
            AddInfluence( subMesh, v, (UInt32) joint, weight );
        }
        Float32 sum = 0.0f;
        for ( UInt32 k=0; k<subMesh.m_influencesPerVertex; ++k )
            sum += subMesh.m_weights[ (size_t) v * subMesh.m_influencesPerVertex + k ];
        if ( sum <= 0.0f )
            subMesh.m_weights[ (size_t) v * subMesh.m_influencesPerVertex ] = 1.0f;
        NormaliseVertex( subMesh, v );
    }
}

/*-------------------------------------------------------------------------*/

void
CRigEditApplier::RemovePending( const GUCEF::vector< UInt8 >& remove )
{GUCEF_TRACE;

    size_t kept = 0;
    for ( size_t p=0; p<m_pendingVertex.size(); ++p )
    {
        if ( 0 != remove[ p ] )
            continue;
        if ( kept != p )
        {
            m_pendingMesh[ kept ] = m_pendingMesh[ p ];
            m_pendingSubMesh[ kept ] = m_pendingSubMesh[ p ];
            m_pendingVertex[ kept ] = m_pendingVertex[ p ];
            m_pendingWeight[ kept ] = m_pendingWeight[ p ];
            m_pendingFallback[ kept ] = m_pendingFallback[ p ];
        }
        ++kept;
    }
    m_pendingMesh.resize( kept );
    m_pendingSubMesh.resize( kept );
    m_pendingVertex.resize( kept );
    m_pendingWeight.resize( kept );
    m_pendingFallback.resize( kept );
}

/*-------------------------------------------------------------------------*/

void
CRigEditApplier::DropPending( UInt32 mesh, UInt32 subMesh, const GUCEF::set< UInt32 >& vertices )
{GUCEF_TRACE;

    if ( m_pendingVertex.empty() )
        return;
    GUCEF::vector< UInt8 > remove( m_pendingVertex.size(), 0 );
    for ( size_t p=0; p<m_pendingVertex.size(); ++p )
        if ( m_pendingMesh[ p ] == mesh && m_pendingSubMesh[ p ] == subMesh && vertices.find( m_pendingVertex[ p ] ) != vertices.end() )
            remove[ p ] = 1;
    RemovePending( remove );
}

/*-------------------------------------------------------------------------*/

void
CRigEditApplier::PlacePending( const GUCEF::vector< UInt8 >& place )
{GUCEF_TRACE;

    TUInt32Vector candidates;
    for ( size_t i=0; i<m_newBones.size(); ++i )
    {
        CORE::CString ignored;
        const Int32 node = ResolveNode( m_newBones[ i ], ignored );
        if ( node >= 0 && JointIndexOf( (UInt32) node ) >= 0 )
            candidates.push_back( (UInt32) node );
    }

    UInt32 fellBack = 0;
    for ( size_t p=0; p<m_pendingVertex.size(); ++p )
    {
        if ( 0 == place[ p ] || m_pendingMesh[ p ] >= m_scene->m_meshes.size() || m_pendingSubMesh[ p ] >= m_scene->m_meshes[ m_pendingMesh[ p ] ].subMeshes.size() )
            continue;
        CAssetSubMesh& subMesh = m_scene->m_meshes[ m_pendingMesh[ p ] ].subMeshes[ m_pendingSubMesh[ p ] ];
        const UInt32 v = m_pendingVertex[ p ];
        if ( v >= subMesh.GetVertexCount() )
            continue;
        Int32 destination = -1;
        if ( !candidates.empty() )
        {
            destination = NearestJoint( &subMesh.m_positions[ (size_t) v * 3 ], candidates );
        }
        else
        {
            CORE::CString ignored;
            destination = ResolveNode( m_pendingFallback[ p ], ignored );
            if ( destination >= 0 && JointIndexOf( (UInt32) destination ) < 0 )
                destination = -1;
            ++fellBack;
        }
        if ( destination < 0 )
            continue;
        AddInfluence( subMesh, v, (UInt32) JointIndexOf( (UInt32) destination ), m_pendingWeight[ p ] );
        NormaliseVertex( subMesh, v );
    }
    if ( fellBack > 0 && GUCEF_NULL != m_report )
        m_report->AddApproximation( TypeName, m_scene->m_name, "the document added no bones for the weights of deleted bones (nearestNew): " +
                                    CORE::UInt32ToString( fellBack ) + " influence(s) went to the parent of the deleted bone" );
    RemovePending( place );
}

/*-------------------------------------------------------------------------*/

void
CRigEditApplier::Finish( void )
{GUCEF_TRACE;

    const GUCEF::vector< UInt8 > all( m_pendingVertex.size(), 1 );
    if ( GUCEF_NULL != m_scene && !m_pendingVertex.empty() )
        PlacePending( all );
    else
        RemovePending( all );
}

/*-------------------------------------------------------------------------*/

bool
CRigEditApplier::MirrorBones( const CORE::CDataNode& op, CORE::CString& message, bool& degraded )
{GUCEF_TRACE;

    CAssetScene& scene = *m_scene;
    const CORE::CDataNode* bones = op.FindChild( "bones" );
    if ( GUCEF_NULL == bones || !bones->HasChildren() )
    {
        message = "no bones are named";
        return false;
    }
    if ( m_skin < 0 )
    {
        message = "the scene has no skin: there is nothing to mirror";
        return false;
    }
    CRigMirrorPlane plane;
    if ( !plane.Parse( Text( op, "plane", "x=0" ) ) )
    {
        message = "unknown plane \"" + Text( op, "plane" ) + "\"";
        return false;
    }
    UInt32 flipAxis = plane.axis;
    const CORE::CString flipText = Text( op, "flipAxis" );
    if ( !flipText.IsNULLOrEmpty() && !CRigMirrorPlane::ParseAxis( flipText, flipAxis ) )
    {
        message = "unknown flipAxis \"" + flipText + "\"";
        return false;
    }
    TBoneNameRule rule = BONENAMERULE_AUTO;
    if ( !CBoneNameMirror::ParseRule( Text( op, "nameRule" ), rule ) )
    {
        message = "unknown nameRule \"" + Text( op, "nameRule" ) + "\"";
        return false;
    }
    const CORE::CString existingMode = Text( op, "existing", "keep" );
    if ( existingMode != "keep" && existingMode != "update" )
    {
        message = "unknown existing mode \"" + existingMode + "\"";
        return false;
    }
    const CORE::CString from = Text( op, "from" );
    if ( !from.IsNULLOrEmpty() && from != "+" && from != "-" )
    {
        message = "\"from\" must be \"+\" or \"-\"";
        return false;
    }
    const bool withWeights = op.GetAttributeValueOrChildValueByName( "weights" ).AsBool( true );
    Float64 tolerance = op.GetAttributeValueOrChildValueByName( "tolerance" ).AsFloat64( 0.0 );
    if ( !( tolerance > 0.0 ) )
        tolerance = CSkinWeightMirror::GetDefaultTolerance( scene, m_skin );

    // check everything first: the bones are mirrored all or not at all
    GUCEF::set< UInt32 > listedNodes;
    for ( const CORE::CDataNode* entry = bones->GetFirstChild(); GUCEF_NULL != entry; entry = entry->GetNext() )
    {
        const Int32 node = ResolveNode( entry->GetValue().AsString(), message );
        if ( node < 0 )
            return false;
        if ( JointIndexOf( (UInt32) node ) < 0 )
        {
            message = "\"" + scene.m_nodes[ node ].name + "\" is not a joint of the skin";
            return false;
        }
        listedNodes.insert( (UInt32) node );
    }
    TUInt32Vector order;
    DepthFirst( order );
    TUInt32Vector sourceNodes;      // those that get a mirror image, parents first
    CORE::CString::StringVector mirrorNames;
    GUCEF::vector< Int32 > counterparts;
    CORE::CString::StringSet taken;
    CORE::CString fallbacks;
    UInt32 positiveCount = 0;
    UInt32 negativeCount = 0;
    Float64 sideSum = 0.0;
    UInt32 found = 0;
    for ( size_t i=0; i<order.size(); ++i )
    {
        const UInt32 node = order[ i ];
        if ( listedNodes.find( node ) == listedNodes.end() )
            continue;
        ++found;
        const CORE::CString name = scene.m_nodes[ node ].name;
        const MATH::TFloat32Vector3D position = GetBindWorld( node ).GetTranslation();
        const Float32 p[ 3 ] = { position.x, position.y, position.z };
        const Float64 distance = plane.GetSignedDistance( p );
        CORE::CString mirrored;
        if ( !CBoneNameMirror::Mirror( name, rule, mirrored ) )
        {
            if ( distance <= tolerance && distance >= -tolerance )
                continue;       // a bone of the middle: its own mirror image
            mirrored = CBoneNameMirror::GetFallbackName( name );
            if ( !fallbacks.IsNULLOrEmpty() )
                fallbacks += ", ";
            fallbacks += mirrored;
        }
        if ( !taken.insert( mirrored ).second )
        {
            message = "two of the bones would be mirrored to \"" + mirrored + "\"";
            return false;
        }
        Int32 counterpart = -1;
        if ( NameExists( mirrored ) )
        {
            counterpart = ResolveNode( mirrored, message );
            if ( counterpart < 0 )
                return false;
            if ( listedNodes.find( (UInt32) counterpart ) != listedNodes.end() )
            {
                message = "both \"" + name + "\" and its counterpart \"" + mirrored + "\" are listed: list one side";
                return false;
            }
            if ( JointIndexOf( (UInt32) counterpart ) < 0 )
            {
                message = "\"" + mirrored + "\" exists and is not a joint of the skin: it is kept, nothing is mirrored";
                return false;
            }
        }
        sourceNodes.push_back( node );
        mirrorNames.push_back( mirrored );
        counterparts.push_back( counterpart );
        sideSum += distance;
        if ( distance > tolerance )
            ++positiveCount;
        else
        if ( distance < -tolerance )
            ++negativeCount;
    }
    if ( found != (UInt32) listedNodes.size() )
    {
        message = "a listed bone is not part of the hierarchy";
        return false;
    }
    if ( sourceNodes.empty() )
    {
        message = "nothing to mirror: the bones lie on the plane and name no side";
        return false;
    }
    Int32 sourceSide = 0;
    if ( from == "+" )
        sourceSide = 1;
    else if ( from == "-" )
        sourceSide = -1;
    else if ( positiveCount > 0 && negativeCount > 0 )
    {
        message = "the bones lie on both sides of the plane: mirror one side at a time, or name the side with \"from\"";
        return false;
    }
    else if ( positiveCount > 0 || ( 0 == negativeCount && sideSum > 0.0 ) )
        sourceSide = 1;
    else if ( negativeCount > 0 || sideSum < 0.0 )
        sourceSide = -1;
    if ( withWeights && 0 == sourceSide )
    {
        message = "the side to mirror from cannot be told, the bones lie on the plane: name it with \"from\"";
        return false;
    }

    // the bones
    GUCEF::vector< Int32 > mirrorNodes( sourceNodes.size(), -1 );
    CORE::CString diverged;
    CORE::CString sharedParents;
    UInt32 added = 0;
    UInt32 updated = 0;
    for ( size_t i=0; i<sourceNodes.size(); ++i )
    {
        const UInt32 source = sourceNodes[ i ];
        const Int32 sourceJoint = JointIndexOf( source );
        const TMatrix sourceInverse = (size_t) sourceJoint < scene.m_skins[ m_skin ].inverseBindMatrices.size()
                                        ? scene.m_skins[ m_skin ].inverseBindMatrices[ sourceJoint ] : GetBindWorld( source ).Inverse();
        const TMatrix inverse = plane.MirrorInverseBind( sourceInverse, flipAxis );
        const TMatrix bind = inverse.Inverse();
        Int32 node = counterparts[ i ];
        if ( node < 0 )
        {
            // below the mirror image of the parent of the source, else below that parent
            const Int32 parent = scene.m_nodes[ source ].parent;
            Int32 target = parent;
            if ( parent >= 0 )
            {
                bool mirroredHere = false;
                for ( size_t j=0; j<i && !mirroredHere; ++j )
                {
                    if ( (Int32) sourceNodes[ j ] == parent )
                    {
                        target = mirrorNodes[ j ];
                        mirroredHere = true;
                    }
                }
                CORE::CString parentMirror;
                if ( !mirroredHere && CBoneNameMirror::Mirror( scene.m_nodes[ parent ].name, rule, parentMirror ) )
                {
                    CORE::CString ignored;
                    const Int32 other = ResolveNode( parentMirror, ignored );
                    if ( other >= 0 )
                        target = other;
                    else
                    {
                        if ( !sharedParents.IsNULLOrEmpty() )
                            sharedParents += ", ";
                        sharedParents += mirrorNames[ i ] + " under " + scene.m_nodes[ parent ].name;
                    }
                }
            }
            node = (Int32) AddJoint( mirrorNames[ i ], target, bind );
            scene.m_skins[ m_skin ].inverseBindMatrices.back() = inverse;     // the exact image, free of the inversions
            ++added;
        }
        else
        if ( existingMode == "update" )
        {
            SetJointBind( (UInt32) node, bind, inverse, true );
            ++updated;
        }
        else
        {
            const MATH::TFloat32Vector3D have = GetBindWorld( (UInt32) node ).GetTranslation();
            const MATH::TFloat32Vector3D wanted = bind.GetTranslation();
            const Float64 dx = have.x - wanted.x, dy = have.y - wanted.y, dz = have.z - wanted.z;
            if ( dx*dx + dy*dy + dz*dz > tolerance * tolerance )
            {
                if ( !diverged.IsNULLOrEmpty() )
                    diverged += ", ";
                diverged += mirrorNames[ i ];
            }
        }
        mirrorNodes[ i ] = node;
        const CORE::CString role = m_roles.GetAttributeValue( scene.m_nodes[ source ].name ).AsString();
        if ( !role.IsNULLOrEmpty() && ( counterparts[ i ] < 0 || m_roles.GetAttributeValue( mirrorNames[ i ] ).IsNULLOrEmpty() ) )
        {
            CORE::CString mirroredRole = role;
            CBoneNameMirror::Mirror( role, BONENAMERULE_AUTO, mirroredRole );
            m_roles.SetAttribute( mirrorNames[ i ], mirroredRole );
        }
    }

    message = CORE::UInt32ToString( (UInt32) sourceNodes.size() ) + " bone(s) mirrored: " + CORE::UInt32ToString( added ) + " added, " +
              CORE::UInt32ToString( updated ) + " moved, " + CORE::UInt32ToString( (UInt32) sourceNodes.size() - added - updated ) + " there already";
    if ( !fallbacks.IsNULLOrEmpty() )
        message += "; names without a side got the suffix: " + fallbacks;
    if ( !diverged.IsNULLOrEmpty() )
    {
        degraded = true;
        message += "; existing bones kept their bind although it is not the mirror image: " + diverged;
    }
    if ( !sharedParents.IsNULLOrEmpty() )
    {
        degraded = true;
        message += "; the parent has no counterpart: " + sharedParents;
    }
    if ( !withWeights )
        return true;

    // the pairs of joints: the mirrored ones, then every other bone whose name finds its counterpart
    const UInt32 jointCount = (UInt32) scene.m_skins[ m_skin ].joints.size();
    TUInt32Vector partners( jointCount, 0 );
    CORE::CString::StringVector jointKeys;
    for ( UInt32 j=0; j<jointCount; ++j )
    {
        partners[ j ] = j;
        jointKeys.push_back( CORE::UInt32ToString( j ) );
    }
    TUInt32Vector sources;
    for ( size_t i=0; i<sourceNodes.size(); ++i )
    {
        const UInt32 a = (UInt32) JointIndexOf( sourceNodes[ i ] );
        const UInt32 b = (UInt32) JointIndexOf( (UInt32) mirrorNodes[ i ] );
        partners[ a ] = b;
        partners[ b ] = a;
        sources.push_back( a );
    }
    GUCEF::vector< UInt8 > lonely( jointCount, 0 );
    for ( UInt32 j=0; j<jointCount; ++j )
    {
        const UInt32 node = scene.m_skins[ m_skin ].joints[ j ];
        if ( partners[ j ] != j || node >= scene.m_nodes.size() )
            continue;
        CORE::CString mirrored;
        const bool sided = CBoneNameMirror::Mirror( scene.m_nodes[ node ].name, rule, mirrored );
        if ( sided )
        {
            CORE::CString ignored;
            const Int32 other = ResolveNode( mirrored, ignored );
            const Int32 k = other >= 0 ? JointIndexOf( (UInt32) other ) : -1;
            if ( k >= 0 && partners[ k ] == (UInt32) k )
            {
                partners[ j ] = (UInt32) k;
                partners[ k ] = j;
                continue;
            }
        }
        // a bone of one side without a counterpart: it says so by its name, or lies on the side mirrored from
        const MATH::TFloat32Vector3D position = GetBindWorld( node ).GetTranslation();
        const Float32 p[ 3 ] = { position.x, position.y, position.z };
        if ( sided || plane.GetSignedDistance( p ) * sourceSide > tolerance )
            lonely[ j ] = 1;
    }

    CSkinWeightMirror::SSettings settings;
    settings.tolerance = tolerance;

    // weights of deleted bones held for later: those the mirror reads are placed first
    if ( !m_pendingVertex.empty() )
    {
        const Float64 band = CSkinWeightMirror::GetPlaneBand( settings, tolerance );
        GUCEF::vector< UInt8 > place( m_pendingVertex.size(), 0 );
        for ( size_t p=0; p<m_pendingVertex.size(); ++p )
        {
            const CAssetSubMesh& subMesh = scene.m_meshes[ m_pendingMesh[ p ] ].subMeshes[ m_pendingSubMesh[ p ] ];
            place[ p ] = plane.GetSignedDistance( &subMesh.m_positions[ (size_t) m_pendingVertex[ p ] * 3 ] ) * sourceSide >= -band ? 1 : 0;
        }
        PlacePending( place );
    }

    CSkinWeightMirror mirror;
    CSkinWeightMirror::TWeightSetVector sets;
    CSkinWeightMirror::SStatistics statistics;
    CORE::CString problem;
    if ( !mirror.Mirror( scene, m_skin, plane, sourceSide, sources, partners, jointKeys, settings, sets, statistics, problem ) )
    {
        degraded = true;
        message += "; the weights were not mirrored: " + problem;
        return true;
    }
    GUCEF::vector< UInt8 > unpaired( jointCount, 0 );
    for ( size_t i=0; i<sets.size(); ++i )
    {
        const CRigEditWeightSet& set = sets[ i ];
        GUCEF::vector< Int32 > jointOf;
        for ( size_t b=0; b<set.boneTable.size(); ++b )
        {
            const Int32 joint = CORE::StringToInt32( set.boneTable[ b ], -1 );
            jointOf.push_back( joint );
            if ( joint >= 0 && 0 != lonely[ joint ] )
                unpaired[ joint ] = 1;
        }
        GUCEF::set< UInt32 > listed;
        WriteWeights( scene.m_meshes[ set.mesh ].subMeshes[ set.subMesh ], set, jointOf, listed );
        DropPending( set.mesh, set.subMesh, listed );
    }
    message += "; weights: " + CORE::UInt32ToString( statistics.mirroredCount ) + " vertices mirrored, " +
               CORE::UInt32ToString( statistics.symmetrisedCount ) + " on the plane made symmetric";
    CORE::CString kept;
    for ( UInt32 j=0; j<jointCount; ++j )
    {
        if ( 0 == unpaired[ j ] )
            continue;
        if ( !kept.IsNULLOrEmpty() )
            kept += ", ";
        kept += scene.m_nodes[ scene.m_skins[ m_skin ].joints[ j ] ].name;
    }
    if ( !kept.IsNULLOrEmpty() )
    {
        degraded = true;
        message += "; bones without a counterpart kept their influence: " + kept;
    }
    if ( statistics.unmatchedSourceCount > 0 || statistics.unmatchedTargetCount > 0 )
    {
        degraded = true;
        message += "; unmatched: " + CORE::UInt32ToString( statistics.unmatchedSourceCount ) + " weighted vertices of the source side have no mirror and " +
                   CORE::UInt32ToString( statistics.unmatchedTargetCount ) + " of the other side kept their weights (tolerance " + CORE::ToString( statistics.tolerance ) + ")";
    }
    return true;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETCONVERTER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
