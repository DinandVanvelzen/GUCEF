/*
 *  AssetConverterLib: the rig edit document of an asset: the rig operations a user authored on the intermediate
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

#ifndef GUCEF_CORE_CSHA256_H
#include "gucefCORE_CSha256.h"
#define GUCEF_CORE_CSHA256_H
#endif /* GUCEF_CORE_CSHA256_H ? */

#ifndef GUCEF_VFS_CVFSGLOBAL_H
#include "gucefVFS_CVfsGlobal.h"
#define GUCEF_VFS_CVFSGLOBAL_H
#endif /* GUCEF_VFS_CVFSGLOBAL_H ? */

#ifndef GUCEF_VFS_CVFS_H
#include "gucefVFS_CVFS.h"
#define GUCEF_VFS_CVFS_H
#endif /* GUCEF_VFS_CVFS_H ? */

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

#ifndef ASSETCONVERTERLIB_CCANONICALJSON_H
#include "AssetConverterLib_CCanonicalJson.h"
#define ASSETCONVERTERLIB_CCANONICALJSON_H
#endif /* ASSETCONVERTERLIB_CCANONICALJSON_H ? */

#include "AssetConverterLib_CRigEditDocument.h"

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

const CORE::CString CRigEditDocument::FormatName = "gucef.rigedit";
const CORE::CString CRigEditDocument::FileSuffix = ".rigedit.json";

const CORE::CString CRigEditDocument::OpAddBone = "addBone";
const CORE::CString CRigEditDocument::OpAddChain = "addChain";
const CORE::CString CRigEditDocument::OpInsertBone = "insertBone";
const CORE::CString CRigEditDocument::OpDeleteBone = "deleteBone";
const CORE::CString CRigEditDocument::OpRenameBone = "renameBone";
const CORE::CString CRigEditDocument::OpReparentBone = "reparentBone";
const CORE::CString CRigEditDocument::OpSetBind = "setBind";
const CORE::CString CRigEditDocument::OpSetRole = "setRole";
const CORE::CString CRigEditDocument::OpAutoWeights = "autoWeights";
const CORE::CString CRigEditDocument::OpPaintWeights = "paintWeights";
const CORE::CString CRigEditDocument::OpSetWeights = "setWeights";
const CORE::CString CRigEditDocument::OpMirrorBones = "mirrorBones";

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

/** The values of an array member as floats; false when the member is there with another count than 'count' */
bool
ReadFloats( const CORE::CDataNode& node, const char* name, Float32* values, UInt32 count, bool& present )
{
    present = false;
    const CORE::CDataNode* array = node.FindChild( name );
    if ( GUCEF_NULL == array )
        return true;
    present = true;
    UInt32 n = 0;
    for ( const CORE::CDataNode* entry = array->GetFirstChild(); GUCEF_NULL != entry; entry = entry->GetNext() )
    {
        if ( n >= count )
            return false;
        values[ n ] = entry->GetValue().AsFloat32( 0.0f );
        ++n;
    }
    return n == count;
}

void
WriteFloats( CORE::CDataNode& node, const char* name, const Float32* values, UInt32 count )
{
    node.DelChild( name );
    CORE::CDataNode* array = node.AddChild( name, GUCEF_DATATYPE_ARRAY );
    for ( UInt32 i=0; i<count; ++i )
        array->AddValueAsChild( CORE::CVariant( values[ i ] ) );
}

Int32
ReadVersion( const CORE::CDataNode& tree )
{
    const CORE::CVariant& version = tree.GetAttributeValueOrChildValueByName( "version" );
    if ( version.IsNULLOrEmpty() )
        return 0;
    return version.AsInt32( -1 );
}

CORE::CString
DigestToHex( const UInt8* digest, UInt32 size )
{
    static const char digits[] = "0123456789abcdef";
    char text[ 2 * CORE::CSha256::DigestSize + 1 ];
    for ( UInt32 i=0; i<size; ++i )
    {
        text[ i*2 ] = digits[ ( digest[ i ] >> 4 ) & 0x0F ];
        text[ i*2+1 ] = digits[ digest[ i ] & 0x0F ];
    }
    text[ size*2 ] = '\0';
    return CORE::CString( text );
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CRigEditDocument::CRigEditDocument( void )
    : m_tree( GUCEF_DATATYPE_OBJECT )
{GUCEF_TRACE;

    Clear();
}

/*-------------------------------------------------------------------------*/

void
CRigEditDocument::Clear( void )
{GUCEF_TRACE;

    m_tree = CORE::CDataNode( GUCEF_DATATYPE_OBJECT );
    m_tree.SetAttribute( "format", FormatName );
    m_tree.SetAttribute( "version", CurrentVersion );
    CORE::CDataNode* space = m_tree.AddChild( "space", GUCEF_DATATYPE_OBJECT );
    space->SetAttribute( "units", "metre" );
    space->SetAttribute( "up", "+Y" );
    space->SetAttribute( "basis", "intermediate" );
    m_tree.AddChild( "operations", GUCEF_DATATYPE_ARRAY );
    m_tree.AddChild( "weightSets", GUCEF_DATATYPE_OBJECT );
}

/*-------------------------------------------------------------------------*/

const CORE::CDataNode&
CRigEditDocument::GetTree( void ) const
{GUCEF_TRACE;

    return m_tree;
}

/*-------------------------------------------------------------------------*/

bool
CRigEditDocument::IsKnownOperation( const CORE::CString& op )
{GUCEF_TRACE;

    return op == OpAddBone || op == OpAddChain || op == OpInsertBone || op == OpDeleteBone || op == OpRenameBone ||
           op == OpReparentBone || op == OpSetBind || op == OpSetRole || op == OpAutoWeights || op == OpPaintWeights ||
           op == OpSetWeights || op == OpMirrorBones;
}

/*-------------------------------------------------------------------------*/

bool
CRigEditDocument::Upgrade( CORE::CDataNode& tree, CORE::CString& problem )
{GUCEF_TRACE;

    const Int32 version = ReadVersion( tree );
    if ( version < 0 )
    {
        problem = "the version is not a whole number";
        return false;
    }
    if ( version > (Int32) CurrentVersion )
    {
        problem = "version " + CORE::Int32ToString( version ) + " is newer than this reader (" + CORE::UInt32ToString( CurrentVersion ) + ")";
        return false;
    }
    const CORE::CString format = tree.GetAttributeValueOrChildValueByName( "format" ).AsString();
    if ( !format.IsNULLOrEmpty() && format != FormatName )
    {
        problem = "the format is \"" + format + "\", not \"" + FormatName + "\"";
        return false;
    }

    if ( 0 == version )
    {
        // version 0: format, space and operation ids could be left out
        tree.SetAttribute( "format", FormatName );
        if ( GUCEF_NULL == tree.FindChild( "space" ) )
        {
            CORE::CDataNode* space = tree.AddChild( "space", GUCEF_DATATYPE_OBJECT );
            space->SetAttribute( "units", "metre" );
            space->SetAttribute( "up", "+Y" );
            space->SetAttribute( "basis", "intermediate" );
        }
        CORE::CDataNode* operations = tree.FindChild( "operations" );
        if ( GUCEF_NULL != operations )
        {
            UInt32 nextId = 1;
            for ( CORE::CDataNode* op = operations->GetFirstChild(); GUCEF_NULL != op; op = op->GetNext() )
            {
                const UInt32 id = op->GetAttributeValueOrChildValueByName( "id" ).AsUInt32( 0 );
                if ( id >= nextId )
                    nextId = id + 1;
            }
            for ( CORE::CDataNode* op = operations->GetFirstChild(); GUCEF_NULL != op; op = op->GetNext() )
            {
                if ( 0 == op->GetAttributeValueOrChildValueByName( "id" ).AsUInt32( 0 ) )
                {
                    op->SetAttribute( "id", nextId );
                    ++nextId;
                }
            }
        }
    }
    tree.SetAttribute( "version", CurrentVersion );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CRigEditDocument::Check( const CORE::CDataNode& tree, CORE::CString& problem )
{GUCEF_TRACE;

    const CORE::CDataNode* operations = tree.FindChild( "operations" );
    if ( GUCEF_NULL != operations && GUCEF_DATATYPE_ARRAY != operations->GetNodeType() )
    {
        problem = "\"operations\" is not an array";
        return false;
    }
    if ( GUCEF_NULL != operations )
    {
        UInt32 index = 0;
        for ( const CORE::CDataNode* op = operations->GetFirstChild(); GUCEF_NULL != op; op = op->GetNext() )
        {
            const CORE::CString kind = op->GetAttributeValueOrChildValueByName( "op" ).AsString();
            if ( !IsKnownOperation( kind ) )
            {
                problem = "operation " + CORE::UInt32ToString( index ) + " has the unknown kind \"" + kind + "\"";
                return false;
            }
            ++index;
        }
    }
    const CORE::CDataNode* sets = tree.FindChild( "weightSets" );
    if ( GUCEF_NULL != sets && GUCEF_DATATYPE_OBJECT != sets->GetNodeType() )
    {
        problem = "\"weightSets\" is not an object";
        return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CRigEditDocument::SetTree( const CORE::CDataNode& tree, CORE::CString& problem )
{GUCEF_TRACE;

    CORE::CDataNode copy( tree );
    if ( !Upgrade( copy, problem ) || !Check( copy, problem ) )
        return false;
    if ( GUCEF_NULL == copy.FindChild( "operations" ) )
        copy.AddChild( "operations", GUCEF_DATATYPE_ARRAY );
    if ( GUCEF_NULL == copy.FindChild( "weightSets" ) )
        copy.AddChild( "weightSets", GUCEF_DATATYPE_OBJECT );
    m_tree = copy;
    problem.Clear();
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CRigEditDocument::Load( const CORE::CString& vfsPath, CORE::CString& problem )
{GUCEF_TRACE;

    CORE::CDataNode tree;
    if ( !CCanonicalJson::Load( vfsPath, tree ) )
    {
        problem = "cannot read " + vfsPath + " as JSON";
        return false;
    }
    if ( !SetTree( tree, problem ) )
    {
        GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "RigEditDocument: " << vfsPath << ": " << problem );
        return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CRigEditDocument::Save( const CORE::CString& vfsPath ) const
{GUCEF_TRACE;

    CORE::CDynamicBuffer buffer( 4096, true );
    CCanonicalJson::ToJson( m_tree, buffer );
    VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
    const CORE::CString folder = CORE::StripFilename( vfsPath );
    if ( !folder.IsNULLOrEmpty() )
        vfs.CreateDir( folder );
    if ( !vfs.StoreAsFileAtomically( vfsPath, buffer, true ) )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "RigEditDocument: Cannot write " << vfsPath );
        return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CRigEditDocument::GetDocumentPath( const CORE::CString& intermediateAssetPath )
{GUCEF_TRACE;

    return CORE::StripFileExtention( intermediateAssetPath ) + FileSuffix;
}

/*-------------------------------------------------------------------------*/

UInt32
CRigEditDocument::GetVersion( void ) const
{GUCEF_TRACE;

    return (UInt32) ReadVersion( m_tree );
}

/*-------------------------------------------------------------------------*/

CORE::CString
CRigEditDocument::GetAsset( void ) const
{GUCEF_TRACE;

    return m_tree.GetAttributeValueOrChildValueByName( "asset" ).AsString();
}

/*-------------------------------------------------------------------------*/

void
CRigEditDocument::SetAsset( const CORE::CString& assetPath )
{GUCEF_TRACE;

    m_tree.SetAttribute( "asset", assetPath );
}

/*-------------------------------------------------------------------------*/

const CORE::CDataNode*
CRigEditDocument::GetBase( void ) const
{GUCEF_TRACE;

    return m_tree.FindChild( "base" );
}

/*-------------------------------------------------------------------------*/

void
CRigEditDocument::SetBase( const CAssetScene& scene, const CORE::CString& sourceSha256, Int32 skinIndex )
{GUCEF_TRACE;

    m_tree.DelChild( "base" );
    CORE::CDataNode* base = m_tree.AddChild( "base", GUCEF_DATATYPE_OBJECT );
    base->SetAttribute( "sourceSha256", sourceSha256 );
    const bool hasSkin = skinIndex >= 0 && (size_t) skinIndex < scene.skins.size();
    base->SetAttribute( "skin", hasSkin ? scene.skins[ skinIndex ].name : CORE::CString::Empty );
    base->SetAttribute( "jointCount", hasSkin ? (UInt32) scene.skins[ skinIndex ].joints.size() : (UInt32) 0 );
    CORE::CDataNode* subMeshes = base->AddChild( "subMeshes", GUCEF_DATATYPE_ARRAY );
    for ( size_t m=0; m<scene.meshes.size(); ++m )
    {
        for ( size_t s=0; s<scene.meshes[ m ].subMeshes.size(); ++s )
        {
            const CAssetSubMesh& subMesh = scene.meshes[ m ].subMeshes[ s ];
            CORE::CDataNode* entry = subMeshes->AddChild( CORE::CString::Empty, GUCEF_DATATYPE_OBJECT );
            entry->SetAttribute( "mesh", (UInt32) m );
            entry->SetAttribute( "subMesh", (UInt32) s );
            entry->SetAttribute( "vertexCount", subMesh.GetVertexCount() );
            entry->SetAttribute( "positionHash", ComputePositionHash( subMesh ) );
        }
    }
}

/*-------------------------------------------------------------------------*/

UInt32
CRigEditDocument::GetOperationCount( void ) const
{GUCEF_TRACE;

    const CORE::CDataNode* operations = m_tree.FindChild( "operations" );
    return GUCEF_NULL == operations ? 0 : (UInt32) operations->GetNrOfDirectChildNodes();
}

/*-------------------------------------------------------------------------*/

const CORE::CDataNode*
CRigEditDocument::GetOperation( UInt32 index ) const
{GUCEF_TRACE;

    const CORE::CDataNode* operations = m_tree.FindChild( "operations" );
    if ( GUCEF_NULL == operations )
        return GUCEF_NULL;
    UInt32 i = 0;
    for ( const CORE::CDataNode* op = operations->GetFirstChild(); GUCEF_NULL != op; op = op->GetNext() )
    {
        if ( i == index )
            return op;
        ++i;
    }
    return GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

CORE::CDataNode*
CRigEditDocument::AddOperation( const CORE::CString& op )
{GUCEF_TRACE;

    CORE::CDataNode* operations = m_tree.FindOrAddChild( "operations", GUCEF_DATATYPE_ARRAY );
    UInt32 nextId = 1;
    for ( const CORE::CDataNode* existing = operations->GetFirstChild(); GUCEF_NULL != existing; existing = existing->GetNext() )
    {
        const UInt32 id = existing->GetAttributeValueOrChildValueByName( "id" ).AsUInt32( 0 );
        if ( id >= nextId )
            nextId = id + 1;
    }
    CORE::CDataNode* node = operations->AddChild( CORE::CString::Empty, GUCEF_DATATYPE_OBJECT );
    node->SetAttribute( "id", nextId );
    node->SetAttribute( "op", op );
    return node;
}

/*-------------------------------------------------------------------------*/

bool
CRigEditDocument::GetWeightSet( const CORE::CString& key, CRigEditWeightSet& set, CORE::CString& problem ) const
{GUCEF_TRACE;

    const CORE::CDataNode* sets = m_tree.FindChild( "weightSets" );
    const CORE::CDataNode* node = GUCEF_NULL == sets ? GUCEF_NULL : sets->FindChild( key );
    if ( GUCEF_NULL == node )
    {
        problem = "there is no weight set \"" + key + "\"";
        return false;
    }
    if ( !set.Deserialize( *node, problem ) )
    {
        problem = "weight set \"" + key + "\": " + problem;
        return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

void
CRigEditDocument::SetWeightSet( const CORE::CString& key, const CRigEditWeightSet& set )
{GUCEF_TRACE;

    CORE::CDataNode* sets = m_tree.FindOrAddChild( "weightSets", GUCEF_DATATYPE_OBJECT );
    CORE::CDataNode* node = sets->FindChild( key );
    if ( GUCEF_NULL == node )
        node = sets->AddChild( key, GUCEF_DATATYPE_OBJECT );
    set.Serialize( *node );
}

/*-------------------------------------------------------------------------*/

CORE::CString
CRigEditDocument::ComputePositionHash( const CAssetSubMesh& subMesh )
{GUCEF_TRACE;

    CORE::CSha256 sha;
    UInt8 piece[ 4096 ];
    UInt32 used = 0;
    for ( size_t i=0; i<subMesh.positions.size(); ++i )
    {
        const Float64 scaled = floor( (Float64) subMesh.positions[ i ] * 100000.0 + 0.5 );
        const Int32 quantised = scaled > 2147483647.0 ? (Int32) 2147483647 : ( scaled < -2147483648.0 ? (Int32) ( -2147483647 - 1 ) : (Int32) scaled );
        const UInt32 bits = (UInt32) quantised;
        piece[ used ] = (UInt8) ( bits & 0xFF );
        piece[ used+1 ] = (UInt8) ( ( bits >> 8 ) & 0xFF );
        piece[ used+2 ] = (UInt8) ( ( bits >> 16 ) & 0xFF );
        piece[ used+3 ] = (UInt8) ( ( bits >> 24 ) & 0xFF );
        used += 4;
        if ( used == sizeof( piece ) )
        {
            sha.Update( piece, used );
            used = 0;
        }
    }
    if ( used > 0 )
        sha.Update( piece, used );
    UInt8 digest[ CORE::CSha256::DigestSize ];
    sha.Final( digest );
    return DigestToHex( digest, CORE::CSha256::DigestSize );
}

/*-------------------------------------------------------------------------*/

bool
CRigEditDocument::ReadTransform( const CORE::CDataNode& node, MATH::TFloat32Transform3D& transform )
{GUCEF_TRACE;

    Float32 t[ 3 ] = { 0.0f, 0.0f, 0.0f };
    Float32 r[ 4 ] = { 0.0f, 0.0f, 0.0f, 1.0f };
    Float32 s[ 3 ] = { 1.0f, 1.0f, 1.0f };
    bool present = false;
    if ( !ReadFloats( node, "t", t, 3, present ) || !ReadFloats( node, "r", r, 4, present ) || !ReadFloats( node, "s", s, 3, present ) )
        return false;
    transform.position = MATH::TFloat32Transform3D::TPositionVector( t[ 0 ], t[ 1 ], t[ 2 ] );
    transform.rotation = MATH::TFloat32Quaternion::FromXYZW( r[ 0 ], r[ 1 ], r[ 2 ], r[ 3 ] );
    transform.scale = MATH::TFloat32Transform3D::TVector( s[ 0 ], s[ 1 ], s[ 2 ] );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CRigEditDocument::MatrixToTransform( const MATH::TFloat32Matrix4D& m, MATH::TFloat32Transform3D& out )
{GUCEF_TRACE;

    if ( MATH::TFloat32Transform3D::FromMatrix( m, out ) )
        return true;
    Float64 c[ 3 ][ 3 ];
    Float64 s[ 3 ];
    for ( UInt32 j=0; j<3; ++j )
    {
        for ( UInt32 i=0; i<3; ++i )
            c[ j ][ i ] = m( i, j );
        s[ j ] = sqrt( c[ j ][ 0 ]*c[ j ][ 0 ] + c[ j ][ 1 ]*c[ j ][ 1 ] + c[ j ][ 2 ]*c[ j ][ 2 ] );
        if ( !( s[ j ] > 0.0 ) || s[ j ] != s[ j ] )
            return false;
    }
    const Float64 determinant = c[ 0 ][ 0 ] * ( c[ 1 ][ 1 ] * c[ 2 ][ 2 ] - c[ 1 ][ 2 ] * c[ 2 ][ 1 ] )
                              - c[ 1 ][ 0 ] * ( c[ 0 ][ 1 ] * c[ 2 ][ 2 ] - c[ 0 ][ 2 ] * c[ 2 ][ 1 ] )
                              + c[ 2 ][ 0 ] * ( c[ 0 ][ 1 ] * c[ 1 ][ 2 ] - c[ 0 ][ 2 ] * c[ 1 ][ 1 ] );
    if ( determinant < 0.0 )
    {
        s[ 0 ] = -s[ 0 ];
        for ( UInt32 i=0; i<3; ++i )
            c[ 0 ][ i ] = -c[ 0 ][ i ];
    }
    Float64 u0[ 3 ], u1[ 3 ], u2[ 3 ];
    const Float64 l0 = sqrt( c[ 0 ][ 0 ]*c[ 0 ][ 0 ] + c[ 0 ][ 1 ]*c[ 0 ][ 1 ] + c[ 0 ][ 2 ]*c[ 0 ][ 2 ] );
    for ( UInt32 i=0; i<3; ++i )
        u0[ i ] = c[ 0 ][ i ] / l0;
    const Float64 d01 = u0[ 0 ]*c[ 1 ][ 0 ] + u0[ 1 ]*c[ 1 ][ 1 ] + u0[ 2 ]*c[ 1 ][ 2 ];
    for ( UInt32 i=0; i<3; ++i )
        u1[ i ] = c[ 1 ][ i ] - d01 * u0[ i ];
    const Float64 l1 = sqrt( u1[ 0 ]*u1[ 0 ] + u1[ 1 ]*u1[ 1 ] + u1[ 2 ]*u1[ 2 ] );
    if ( !( l1 > 0.0 ) )
        return false;
    for ( UInt32 i=0; i<3; ++i )
        u1[ i ] /= l1;
    u2[ 0 ] = u0[ 1 ]*u1[ 2 ] - u0[ 2 ]*u1[ 1 ];
    u2[ 1 ] = u0[ 2 ]*u1[ 0 ] - u0[ 0 ]*u1[ 2 ];
    u2[ 2 ] = u0[ 0 ]*u1[ 1 ] - u0[ 1 ]*u1[ 0 ];
    typedef MATH::TFloat32Transform3D::TVector TVector;
    const MATH::CTMatrix3D< Float32 > rotation = MATH::CTMatrix3D< Float32 >::FromColumns( TVector( (Float32) u0[ 0 ], (Float32) u0[ 1 ], (Float32) u0[ 2 ] ),
                                                                                           TVector( (Float32) u1[ 0 ], (Float32) u1[ 1 ], (Float32) u1[ 2 ] ),
                                                                                           TVector( (Float32) u2[ 0 ], (Float32) u2[ 1 ], (Float32) u2[ 2 ] ) );
    const MATH::TFloat32Vector3D t = m.GetTranslation();
    out.position = MATH::TFloat32Transform3D::TPositionVector( t.x, t.y, t.z );
    out.rotation = rotation.ToQuaternion();
    out.scale = TVector( (Float32) s[ 0 ], (Float32) s[ 1 ], (Float32) s[ 2 ] );
    return true;
}

/*-------------------------------------------------------------------------*/

void
CRigEditDocument::WriteTransform( const MATH::TFloat32Transform3D& transform, CORE::CDataNode& node )
{GUCEF_TRACE;

    const Float32 t[ 3 ] = { transform.position.x, transform.position.y, transform.position.z };
    const Float32 r[ 4 ] = { transform.rotation.x, transform.rotation.y, transform.rotation.z, transform.rotation.w };
    const Float32 s[ 3 ] = { transform.scale.x, transform.scale.y, transform.scale.z };
    node.SetNodeType( GUCEF_DATATYPE_OBJECT );
    WriteFloats( node, "t", t, 3 );
    WriteFloats( node, "r", r, 4 );
    WriteFloats( node, "s", s, 3 );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETCONVERTER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
