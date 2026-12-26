/*
 *  assetpluginUNREAL: Reads the sockets of a Skeleton or SkeletalMesh export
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

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALSOCKETREADER_H
#include "assetpluginUNREAL_CUnrealSocketReader.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALSOCKETREADER_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALSOCKETREADER_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALEXPORTPROPERTYCACHE_H
#include "assetpluginUNREAL_CUnrealExportPropertyCache.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALEXPORTPROPERTYCACHE_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALEXPORTPROPERTYCACHE_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALOBJECTPROPERTIES_H
#include "assetpluginUNREAL_CUnrealObjectProperties.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALOBJECTPROPERTIES_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALOBJECTPROPERTIES_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALTRANSFORMMATH_H
#include "assetpluginUNREAL_CUnrealTransformMath.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALTRANSFORMMATH_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALTRANSFORMMATH_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALPACKAGEINDEX_H
#include "assetpluginUNREAL_CUnrealPackageIndex.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALPACKAGEINDEX_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALPACKAGEINDEX_H ? */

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

UInt32
CUnrealSocketReader::ReadSockets( CUnrealPackage& package, UInt32 ownerExport, ASSETCONVERTER::CAssetSocket::TSocketVector& sockets, CORE::CString::StringVector& notes )
{GUCEF_TRACE;

    CORE::CString::StringVector boneNames;
    return ReadSockets( package, ownerExport, sockets, boneNames, notes );
}

/*-------------------------------------------------------------------------*/

UInt32
CUnrealSocketReader::ReadSockets( CUnrealPackage& package, UInt32 ownerExport, ASSETCONVERTER::CAssetSocket::TSocketVector& sockets, CORE::CString::StringVector& boneNames, CORE::CString::StringVector& notes )
{GUCEF_TRACE;

    if ( ownerExport >= package.GetExports().size() )
        return 0;
    CUnrealExportPropertyCache cache;
    const CORE::CDataNode* owner = cache.Get( package, (Int32) ownerExport );
    if ( GUCEF_NULL == owner )
    {
        notes.push_back( "The sockets of " + package.GetExports()[ ownerExport ].objectName + " cannot be read: " + cache.GetError() );
        return 0;
    }
    const CORE::CDataNode* list = owner->FindChild( "Sockets" );
    if ( GUCEF_NULL == list )
        return 0;

    UInt32 added = 0;
    for ( const CORE::CDataNode* entry = list->GetFirstChild(); GUCEF_NULL != entry; entry = entry->GetNext() )
    {
        const CUnrealPackageIndex index( entry->GetValue().AsInt32( 0 ) );
        if ( !index.IsExport() || index.ToExportIndex() >= package.GetExports().size() )
            continue;
        const CORE::CDataNode* properties = cache.Get( package, (Int32) index.ToExportIndex() );
        if ( GUCEF_NULL == properties )
        {
            notes.push_back( "A socket of " + package.GetExports()[ ownerExport ].objectName + " cannot be read: " + cache.GetError() );
            continue;
        }
        const CUnrealObjectProperties values( *properties );
        ASSETCONVERTER::CAssetSocket socket;
        socket.name = values.GetString( "SocketName", package.GetExports()[ index.ToExportIndex() ].objectName );
        const CORE::CString bone = values.GetString( "BoneName" );

        Float64 translation[ 3 ];
        Float64 scale[ 3 ];
        Float64 rotation[ 4 ];
        static const Float64 zero[ 3 ] = { 0.0, 0.0, 0.0 };
        static const Float64 one[ 3 ] = { 1.0, 1.0, 1.0 };
        CUnrealTransformMath::ReadVector( values, "RelativeLocation", translation, zero );
        CUnrealTransformMath::ReadVector( values, "RelativeScale", scale, one );
        CUnrealTransformMath::ReadRotatorAsQuat( values, "RelativeRotation", rotation );
        for ( UInt32 c=0; c<3; ++c )
        {
            socket.translation[ c ] = (Float32) translation[ c ];
            socket.scale[ c ] = (Float32) scale[ c ];
        }
        for ( UInt32 c=0; c<4; ++c )
            socket.rotation[ c ] = (Float32) rotation[ c ];
        sockets.push_back( socket );
        boneNames.push_back( bone );
        ++added;
    }
    return added;
}

/*-------------------------------------------------------------------------*/


/** The node of the bone with this name below 'rootNode' (the root itself included), -1 when there is none */
static Int32
FindBoneNode( const ASSETCONVERTER::CAssetScene& scene, UInt32 rootNode, const CORE::CString& boneName )
{GUCEF_TRACE;

    GUCEF::vector< UInt32 > pending;
    pending.push_back( rootNode );
    while ( !pending.empty() )
    {
        const UInt32 node = pending.back();
        pending.pop_back();
        if ( node >= scene.m_nodes.size() )
            continue;
        if ( scene.m_nodes[ node ].name == boneName )
            return (Int32) node;
        for ( size_t c=0; c<scene.m_nodes[ node ].children.size(); ++c )
            pending.push_back( scene.m_nodes[ node ].children[ c ] );
    }
    return -1;
}

/*-------------------------------------------------------------------------*/

UInt32
CUnrealSocketReader::AddToScene( CUnrealPackage& meshPackage, UInt32 meshExport, const CUnrealPackageIndex& skeletonAsset, const CUnrealObjectPathResolver& resolver, UInt32 rootNode, ASSETCONVERTER::CAssetScene& scene, ASSETCONVERTER::CConversionReport& report )
{GUCEF_TRACE;

    if ( meshExport >= meshPackage.GetExports().size() )
        return 0;
    const CORE::CString subject = meshPackage.GetExports()[ meshExport ].objectName;
    ASSETCONVERTER::CAssetSocket::TSocketVector sockets;
    CORE::CString::StringVector bones;
    CORE::CString::StringVector notes;

    // the sockets of the Skeleton asset first
    if ( skeletonAsset.IsImport() && skeletonAsset.ToImportIndex() < meshPackage.GetImports().size() )
    {
        const CORE::CString skeletonPath = meshPackage.GetImportPath( skeletonAsset.ToImportIndex() );
        CORE::CString skeletonVfsPath;
        if ( resolver.ResolveReference( skeletonPath, ASSETCONVERTER::CAssetReference::KindDependsOn, skeletonVfsPath, true ) )
        {
            CUnrealPackage skeletonPackage;
            if ( skeletonPackage.Open( skeletonVfsPath ) )
            {
                const CUnrealPackage::TExportVector& exports = skeletonPackage.GetExports();
                for ( size_t e=0; e<exports.size(); ++e )
                {
                    if ( exports[ e ].outerIndex.IsNull() && "Skeleton" == skeletonPackage.GetClassName( exports[ e ] ) )
                    {
                        ReadSockets( skeletonPackage, (UInt32) e, sockets, bones, notes );
                        break;
                    }
                }
            }
            else
                notes.push_back( "The skeleton package " + skeletonVfsPath + " cannot be read: " + skeletonPackage.GetError() );
        }
    }
    const size_t fromSkeleton = sockets.size();

    // the sockets of the mesh replace those of the skeleton with the same name
    ASSETCONVERTER::CAssetSocket::TSocketVector meshSockets;
    CORE::CString::StringVector meshBones;
    ReadSockets( meshPackage, meshExport, meshSockets, meshBones, notes );
    UInt32 fromMesh = 0;
    for ( size_t m=0; m<meshSockets.size(); ++m )
    {
        bool replaced = false;
        for ( size_t s=0; s<fromSkeleton && !replaced; ++s )
        {
            if ( sockets[ s ].name == meshSockets[ m ].name )
            {
                sockets[ s ] = meshSockets[ m ];
                bones[ s ] = meshBones[ m ];
                replaced = true;
            }
        }
        if ( !replaced )
        {
            sockets.push_back( meshSockets[ m ] );
            bones.push_back( meshBones[ m ] );
        }
        ++fromMesh;
    }

    UInt32 added = 0;
    for ( size_t s=0; s<sockets.size(); ++s )
    {
        const Int32 node = FindBoneNode( scene, rootNode, bones[ s ] );
        if ( node < 0 )
        {
            report.AddWarning( "unreal", subject, "The socket " + sockets[ s ].name + " hangs below the bone " + bones[ s ] + ", which the skeleton of the mesh does not have: left out" );
            continue;
        }
        sockets[ s ].node = (UInt32) node;
        scene.m_sockets.push_back( sockets[ s ] );
        ++added;
    }
    for ( size_t n=0; n<notes.size(); ++n )
        report.AddInfo( "unreal", subject, notes[ n ] );
    if ( added > 0 || !sockets.empty() )
        report.AddInfo( "unreal", subject, CORE::UInt32ToString( added ) + " sockets (" + CORE::UInt32ToString( fromMesh ) + " from the mesh)" );
    return added;
}

/*-------------------------------------------------------------------------*/

UInt32
CUnrealSocketReader::AddStaticMeshSockets( CUnrealPackage& package, UInt32 meshExport, UInt32 meshNode, ASSETCONVERTER::CAssetScene& scene, ASSETCONVERTER::CConversionReport& report )
{GUCEF_TRACE;

    if ( meshExport >= package.GetExports().size() || meshNode >= scene.m_nodes.size() )
        return 0;
    const CORE::CString subject = package.GetExports()[ meshExport ].objectName;
    ASSETCONVERTER::CAssetSocket::TSocketVector sockets;
    CORE::CString::StringVector notes;
    ReadSockets( package, meshExport, sockets, notes );
    for ( size_t n=0; n<notes.size(); ++n )
        report.AddInfo( "unreal", subject, notes[ n ] );

    UInt32 added = 0;
    for ( size_t s=0; s<sockets.size(); ++s )
    {
        bool taken = false;
        for ( size_t e=0; e<scene.m_sockets.size() && !taken; ++e )
            taken = scene.m_sockets[ e ].node == meshNode && scene.m_sockets[ e ].name == sockets[ s ].name;
        if ( taken )
        {
            report.AddWarning( "unreal", subject, "The socket " + sockets[ s ].name + " is there already: the second one is left out" );
            continue;
        }
        sockets[ s ].node = meshNode;
        scene.m_sockets.push_back( sockets[ s ] );
        ++added;
    }
    if ( !sockets.empty() )
        report.AddInfo( "unreal", subject, CORE::UInt32ToString( added ) + " static mesh sockets" );
    return added;
}

/*-------------------------------------------------------------------------*/

bool
CUnrealSocketReader::ReadStaticMeshSockets( const CUnrealObjectPathResolver& resolver, const CORE::CString& meshObjectPath, ASSETCONVERTER::CAssetSocket::TSocketVector& sockets )
{GUCEF_TRACE;

    sockets.clear();
    CORE::CString vfsPath;
    if ( !resolver.Resolve( meshObjectPath, vfsPath ) )
        return false;
    CUnrealPackage package;
    if ( !package.Open( vfsPath ) )
        return false;

    // the object path names the mesh behind its first dot, else the first static mesh of the package
    const Int32 dot = meshObjectPath.HasChar( '.' );
    const CORE::CString objectName = dot >= 0 ? meshObjectPath.SubstrFromRange( (UInt32) dot + 1, meshObjectPath.Length() ) : meshObjectPath;
    const CUnrealPackage::TExportVector& exports = package.GetExports();
    Int32 meshExport = -1;
    for ( size_t e=0; e<exports.size(); ++e )
    {
        if ( "StaticMesh" != package.GetClassName( exports[ e ] ) )
            continue;
        if ( exports[ e ].objectName == objectName )
        {
            meshExport = (Int32) e;
            break;
        }
        if ( meshExport < 0 )
            meshExport = (Int32) e;
    }
    if ( meshExport < 0 )
        return false;
    CORE::CString::StringVector notes;
    ReadSockets( package, (UInt32) meshExport, sockets, notes );
    return true;
}

/*-------------------------------------------------------------------------*/

const ASSETCONVERTER::CAssetSocket*
CUnrealSocketReader::FindSceneSocket( const ASSETCONVERTER::CAssetScene& scene, UInt32 belowNode, const CORE::CString& socketName )
{GUCEF_TRACE;

    for ( size_t s=0; s<scene.m_sockets.size(); ++s )
    {
        if ( scene.m_sockets[ s ].name != socketName )
            continue;
        // the node of the socket is below the node, or the node itself
        Int32 node = (Int32) scene.m_sockets[ s ].node;
        for ( UInt32 depth=0; node >= 0 && (size_t) node < scene.m_nodes.size() && depth < 4096; ++depth )
        {
            if ( (UInt32) node == belowNode )
                return &scene.m_sockets[ s ];
            node = scene.m_nodes[ (size_t) node ].parent;
        }
    }
    return GUCEF_NULL;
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
