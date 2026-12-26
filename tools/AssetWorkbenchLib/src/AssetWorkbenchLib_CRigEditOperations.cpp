/*
 *  AssetWorkbenchLib: the operations of a rig edit document that the bone tools commit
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

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#include "AssetConverterLib_CRigEditDocument.h"
#include "AssetWorkbenchLib_CRigEditOperations.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETWORKBENCH {

/*-------------------------------------------------------------------------//
//                                                                         //
//      GLOBAL VARS                                                        //
//                                                                         //
//-------------------------------------------------------------------------*/

const CORE::CString CRigEditOperations::ChainRole = "serpent.chain";

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

void
WriteBind( CORE::CDataNode& node, const CRigEditOperations::TMatrix& bind )
{
    MATH::TFloat32Transform3D transform;
    if ( !ASSETCONVERTER::CRigEditDocument::MatrixToTransform( bind, transform ) )
    {
        // no rotation that can be read: the position alone
        transform = MATH::TFloat32Transform3D();
        transform.position = MATH::TFloat32Transform3D::TPositionVector( bind( 0, 3 ), bind( 1, 3 ), bind( 2, 3 ) );
    }
    ASSETCONVERTER::CRigEditDocument::WriteTransform( transform, *node.FindOrAddChild( "bindWorld", GUCEF_DATATYPE_OBJECT ) );
}

CORE::CDataNode
MakeOperation( const CORE::CString& kind )
{
    CORE::CDataNode op( CORE::CString::Empty, GUCEF_DATATYPE_OBJECT );
    op.SetAttribute( "op", kind );
    return op;
}

void
AddStrings( CORE::CDataNode& op, const char* name, const CORE::CString::StringVector& values )
{
    CORE::CDataNode* list = op.AddChild( name, GUCEF_DATATYPE_ARRAY );
    for ( size_t i=0; i<values.size(); ++i )
        list->AddValueAsChild( CORE::CVariant( values[ i ] ) );
}

Int32
JointIndex( const ASSETCONVERTER::CAssetScene& scene, Int32 skin, UInt32 node )
{
    if ( skin < 0 )
        return -1;
    const ASSETCONVERTER::CAssetSkin& assetSkin = scene.m_skins[ skin ];
    for ( size_t j=0; j<assetSkin.joints.size(); ++j )
        if ( assetSkin.joints[ j ] == node )
            return (Int32) j;
    return -1;
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CORE::CDataNode
CRigEditOperations::MakeAddBone( const CORE::CString& name, const CORE::CString& parent, const TMatrix& bindWorld, const CORE::CString& role )
{GUCEF_TRACE;

    CORE::CDataNode op = MakeOperation( ASSETCONVERTER::CRigEditDocument::OpAddBone );
    op.SetAttribute( "name", name );
    if ( !parent.IsNULLOrEmpty() )
        op.SetAttribute( "parent", parent );
    WriteBind( op, bindWorld );
    if ( !role.IsNULLOrEmpty() )
        op.SetAttribute( "role", role );
    return op;
}

/*-------------------------------------------------------------------------*/

CORE::CDataNode
CRigEditOperations::MakeAddChain( const CORE::CString& attach, const CORE::CString::StringVector& names, const TMatrixVector& binds,
                                  const CORE::CString& role, const Float64* tip, UInt32 count, const CORE::CString& spacing )
{GUCEF_TRACE;

    CORE::CDataNode op = MakeOperation( ASSETCONVERTER::CRigEditDocument::OpAddChain );
    if ( !attach.IsNULLOrEmpty() )
        op.SetAttribute( "attach", attach );
    if ( !role.IsNULLOrEmpty() )
        op.SetAttribute( "role", role );
    CORE::CDataNode* joints = op.AddChild( "joints", GUCEF_DATATYPE_ARRAY );
    for ( size_t i=0; i<names.size() && i<binds.size(); ++i )
    {
        CORE::CDataNode* joint = joints->AddChild( CORE::CString::Empty, GUCEF_DATATYPE_OBJECT );
        joint->SetAttribute( "name", names[ i ] );
        WriteBind( *joint, binds[ i ] );
    }
    // the fit: kept for display and a re-fit, never applied by the applier
    if ( GUCEF_NULL != tip )
    {
        CORE::CDataNode* tipNode = op.AddChild( "tip", GUCEF_DATATYPE_ARRAY );
        for ( UInt32 i=0; i<3; ++i )
            tipNode->AddValueAsChild( CORE::CVariant( tip[ i ] ) );
    }
    if ( count > 0 )
        op.SetAttribute( "count", count );
    if ( !spacing.IsNULLOrEmpty() )
        op.SetAttribute( "spacing", spacing );
    return op;
}

/*-------------------------------------------------------------------------*/

CORE::CDataNode
CRigEditOperations::MakeInsertBone( const CORE::CString& bone, Float32 at, const CORE::CString& name, const CORE::CString& child )
{GUCEF_TRACE;

    CORE::CDataNode op = MakeOperation( ASSETCONVERTER::CRigEditDocument::OpInsertBone );
    op.SetAttribute( "bone", bone );
    op.SetAttribute( "at", at );
    op.SetAttribute( "name", name );
    if ( !child.IsNULLOrEmpty() )
        op.SetAttribute( "child", child );
    return op;
}

/*-------------------------------------------------------------------------*/

CORE::CDataNode
CRigEditOperations::MakeDeleteBone( const CORE::CString& bone, const CORE::CString& weightsTo, const CORE::CString& target )
{GUCEF_TRACE;

    CORE::CDataNode op = MakeOperation( ASSETCONVERTER::CRigEditDocument::OpDeleteBone );
    op.SetAttribute( "bone", bone );
    op.SetAttribute( "weightsTo", weightsTo.IsNULLOrEmpty() ? CORE::CString( "parent" ) : weightsTo );
    if ( !target.IsNULLOrEmpty() )
        op.SetAttribute( "target", target );
    return op;
}

/*-------------------------------------------------------------------------*/

CORE::CDataNode
CRigEditOperations::MakeRenameBone( const CORE::CString& from, const CORE::CString& to )
{GUCEF_TRACE;

    CORE::CDataNode op = MakeOperation( ASSETCONVERTER::CRigEditDocument::OpRenameBone );
    op.SetAttribute( "from", from );
    op.SetAttribute( "to", to );
    return op;
}

/*-------------------------------------------------------------------------*/

CORE::CDataNode
CRigEditOperations::MakeReparentBone( const CORE::CString& name, const CORE::CString& parent )
{GUCEF_TRACE;

    CORE::CDataNode op = MakeOperation( ASSETCONVERTER::CRigEditDocument::OpReparentBone );
    op.SetAttribute( "name", name );
    op.SetAttribute( "parent", parent );
    return op;
}

/*-------------------------------------------------------------------------*/

CORE::CDataNode
CRigEditOperations::MakeMirrorBones( const CORE::CString::StringVector& bones, bool weights )
{GUCEF_TRACE;

    CORE::CDataNode op = MakeOperation( ASSETCONVERTER::CRigEditDocument::OpMirrorBones );
    AddStrings( op, "bones", bones );
    op.SetAttribute( "plane", "x=0" );
    op.SetAttribute( "nameRule", "auto" );
    op.SetAttribute( "weights", weights );
    return op;
}

/*-------------------------------------------------------------------------*/

CORE::CDataNode
CRigEditOperations::MakeAutoWeights( UInt32 mesh, UInt32 subMesh, const CORE::CString::StringVector& targets, const CORE::CString& attach,
                                     const ASSETCONVERTER::SSkinWeightProblem::SParameters& parameters )
{GUCEF_TRACE;

    CORE::CDataNode op = MakeOperation( ASSETCONVERTER::CRigEditDocument::OpAutoWeights );
    op.SetAttribute( "mesh", mesh );
    op.SetAttribute( "subMesh", subMesh );
    AddStrings( op, "targets", targets );
    if ( !attach.IsNULLOrEmpty() )
        op.SetAttribute( "attach", attach );
    op.SetAttribute( "method", parameters.method );
    op.SetAttribute( "power", (Float32) parameters.power );
    op.SetAttribute( "smoothPasses", parameters.smoothPasses );
    op.SetAttribute( "maxInfluences", parameters.maxInfluences );
    op.SetAttribute( "minWeight", (Float32) parameters.minWeight );
    op.SetAttribute( "blendBand", (Float32) parameters.blendBand );
    op.SetAttribute( "visibility", parameters.visibility );
    return op;
}

/*-------------------------------------------------------------------------*/

CRigEditOperations::TMatrix
CRigEditOperations::MakeBind( const CRigSurfaceProbe::TPoint& position, const CRigSurfaceProbe::TVector& primary, const CRigSurfaceProbe::TVector& up )
{GUCEF_TRACE;

    // Y along the bone, Z as near to 'up' as it can be, X completes a right-handed frame
    CRigSurfaceProbe::TVector y, z, x;
    if ( !primary.TryNormalize( y, 0.0 ) )
        y = CRigSurfaceProbe::TVector( 0.0, 1.0, 0.0 );
    CRigSurfaceProbe::TVector u = up - y * up.Dot( y );
    if ( !u.TryNormalize( z, 1e-9 ) )
    {
        // 'up' along the bone: any perpendicular
        u = fabs( y.x ) < 0.9 ? CRigSurfaceProbe::TVector( 1.0, 0.0, 0.0 ) : CRigSurfaceProbe::TVector( 0.0, 0.0, 1.0 );
        u = u - y * u.Dot( y );
        u.TryNormalize( z, 0.0 );
    }
    x = y.Cross( z );
    TMatrix bind = TMatrix::Identity();
    bind( 0, 0 ) = (Float32) x.x; bind( 1, 0 ) = (Float32) x.y; bind( 2, 0 ) = (Float32) x.z;
    bind( 0, 1 ) = (Float32) y.x; bind( 1, 1 ) = (Float32) y.y; bind( 2, 1 ) = (Float32) y.z;
    bind( 0, 2 ) = (Float32) z.x; bind( 1, 2 ) = (Float32) z.y; bind( 2, 2 ) = (Float32) z.z;
    bind( 0, 3 ) = (Float32) position.x; bind( 1, 3 ) = (Float32) position.y; bind( 2, 3 ) = (Float32) position.z;
    return bind;
}

/*-------------------------------------------------------------------------*/

void
CRigEditOperations::GetChainBinds( const CRigSurfaceProbe::TFitter::SResult& fit, TMatrixVector& binds )
{GUCEF_TRACE;

    binds.clear();
    for ( size_t i=1; i<fit.joints.size(); ++i )
    {
        const CRigSurfaceProbe::TVector primary = i < fit.primaryAxes.size() ? fit.primaryAxes[ i ] : CRigSurfaceProbe::TVector( 0.0, 1.0, 0.0 );
        const CRigSurfaceProbe::TVector up = i < fit.upAxes.size() ? fit.upAxes[ i ] : CRigSurfaceProbe::TVector( 0.0, 0.0, 1.0 );
        binds.push_back( MakeBind( fit.joints[ i ], primary, up ) );
    }
}

/*-------------------------------------------------------------------------*/

CORE::CString
CRigEditOperations::MakeUniqueName( const ASSETCONVERTER::CAssetScene& scene, const CORE::CString& base )
{GUCEF_TRACE;

    if ( scene.FindNode( base ) < 0 )
        return base;
    for ( UInt32 n=2; n<100000; ++n )
    {
        const CORE::CString name = base + "_" + CORE::UInt32ToString( n );
        if ( scene.FindNode( name ) < 0 )
            return name;
    }
    return base;
}

/*-------------------------------------------------------------------------*/

void
CRigEditOperations::MakeChainNames( const ASSETCONVERTER::CAssetScene& scene, const CORE::CString& chain, UInt32 count, CORE::CString::StringVector& names )
{GUCEF_TRACE;

    names.clear();
    const CORE::CString base = chain.IsNULLOrEmpty() ? CORE::CString( "Chain" ) : chain;
    for ( UInt32 attempt=1; attempt<100000; ++attempt )
    {
        const CORE::CString prefix = 1 == attempt ? base : base + CORE::UInt32ToString( attempt );
        names.clear();
        bool free = true;
        for ( UInt32 i=1; i<=count && free; ++i )
        {
            const CORE::CString name = prefix + ( i < 10 ? "_0" : "_" ) + CORE::UInt32ToString( i );
            free = scene.FindNode( name ) < 0;
            names.push_back( name );
        }
        if ( free )
            return;
    }
}

/*-------------------------------------------------------------------------*/

Int32
CRigEditOperations::FindSkinOf( const ASSETCONVERTER::CAssetScene& scene, Int32 node )
{GUCEF_TRACE;

    if ( node < 0 )
        return -1;
    for ( size_t s=0; s<scene.m_skins.size(); ++s )
        if ( JointIndex( scene, (Int32) s, (UInt32) node ) >= 0 )
            return (Int32) s;
    return -1;
}

/*-------------------------------------------------------------------------*/

void
CRigEditOperations::GetDescendantJoints( const ASSETCONVERTER::CAssetScene& scene, const CORE::CString& joint, CORE::CString::StringVector& names )
{GUCEF_TRACE;

    names.clear();
    const Int32 root = scene.FindNode( joint );
    if ( root < 0 )
        return;
    const Int32 skin = FindSkinOf( scene, root );
    GUCEF::vector< UInt32 > stack;
    const ASSETCONVERTER::CAssetNode::TUInt32Vector& children = scene.m_nodes[ root ].children;
    for ( size_t c=children.size(); c>0; --c )
        stack.push_back( children[ c - 1 ] );
    while ( !stack.empty() )
    {
        const UInt32 node = stack.back();
        stack.pop_back();
        if ( JointIndex( scene, skin, node ) >= 0 )
            names.push_back( scene.m_nodes[ node ].name );
        const ASSETCONVERTER::CAssetNode::TUInt32Vector& below = scene.m_nodes[ node ].children;
        for ( size_t c=below.size(); c>0; --c )
            stack.push_back( below[ c - 1 ] );
    }
}

/*-------------------------------------------------------------------------*/

void
CRigEditOperations::GetChildJoints( const ASSETCONVERTER::CAssetScene& scene, const CORE::CString& joint, CORE::CString::StringVector& names )
{GUCEF_TRACE;

    names.clear();
    const Int32 node = scene.FindNode( joint );
    if ( node < 0 )
        return;
    const Int32 skin = FindSkinOf( scene, node );
    const ASSETCONVERTER::CAssetNode::TUInt32Vector& children = scene.m_nodes[ node ].children;
    for ( size_t c=0; c<children.size(); ++c )
        if ( JointIndex( scene, skin, children[ c ] ) >= 0 )
            names.push_back( scene.m_nodes[ children[ c ] ].name );
}

/*-------------------------------------------------------------------------*/

bool
CRigEditOperations::GetBindWorld( const ASSETCONVERTER::CAssetScene& scene, const CORE::CString& name, TMatrix& bind )
{GUCEF_TRACE;

    const Int32 node = scene.FindNode( name );
    if ( node < 0 )
        return false;
    const Int32 skin = FindSkinOf( scene, node );
    const Int32 joint = JointIndex( scene, skin, (UInt32) node );
    if ( joint >= 0 && (size_t) joint < scene.m_skins[ skin ].inverseBindMatrices.size() )
        bind = scene.m_skins[ skin ].inverseBindMatrices[ joint ].Inverse();
    else
        bind = scene.GetWorldMatrix( (UInt32) node );
    return true;
}

/*-------------------------------------------------------------------------*/

void
CRigEditOperations::GetWeightedSubMeshes( const ASSETCONVERTER::CAssetScene& scene, Int32 skin, GUCEF::vector< UInt32 >& meshes, GUCEF::vector< UInt32 >& subMeshes )
{GUCEF_TRACE;

    meshes.clear();
    subMeshes.clear();
    GUCEF::vector< UInt8 > take( scene.m_meshes.size(), 0 );
    for ( size_t n=0; n<scene.m_nodes.size(); ++n )
    {
        const ASSETCONVERTER::CAssetNode& node = scene.m_nodes[ n ];
        if ( node.mesh < 0 || (size_t) node.mesh >= take.size() )
            continue;
        if ( node.skin == skin || node.skin < 0 )
            take[ node.mesh ] = 1;
    }
    for ( size_t m=0; m<scene.m_meshes.size(); ++m )
    {
        if ( 0 == take[ m ] )
            continue;
        for ( size_t s=0; s<scene.m_meshes[ m ].subMeshes.size(); ++s )
        {
            if ( 0 == scene.m_meshes[ m ].subMeshes[ s ].GetVertexCount() )
                continue;
            meshes.push_back( (UInt32) m );
            subMeshes.push_back( (UInt32) s );
        }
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
