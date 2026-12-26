/*
 *  AssetConverterLib: writes the sockets of a scene that hang on no joint as a file of the intermediate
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

#ifndef GUCEF_CORE_CDYNAMICBUFFER_H
#include "CDynamicBuffer.h"
#define GUCEF_CORE_CDYNAMICBUFFER_H
#endif /* GUCEF_CORE_CDYNAMICBUFFER_H ? */

#ifndef GUCEF_CORE_CDYNAMICBUFFERACCESS_H
#include "CDynamicBufferAccess.h"
#define GUCEF_CORE_CDYNAMICBUFFERACCESS_H
#endif /* GUCEF_CORE_CDYNAMICBUFFERACCESS_H ? */

#ifndef GUCEF_VFS_CVFSGLOBAL_H
#include "gucefVFS_CVfsGlobal.h"
#define GUCEF_VFS_CVFSGLOBAL_H
#endif /* GUCEF_VFS_CVFSGLOBAL_H ? */

#ifndef GUCEF_VFS_CVFS_H
#include "gucefVFS_CVFS.h"
#define GUCEF_VFS_CVFS_H
#endif /* GUCEF_VFS_CVFS_H ? */

#ifndef GUCEF_ANIMATION_CSOCKETSET_H
#include "gucefANIMATION_CSocketSet.h"
#define GUCEF_ANIMATION_CSOCKETSET_H
#endif /* GUCEF_ANIMATION_CSOCKETSET_H ? */

#ifndef GUCEF_ANIMATION_CANIMATIONJSONCODEC_H
#include "gucefANIMATION_CAnimationJsonCodec.h"
#define GUCEF_ANIMATION_CANIMATIONJSONCODEC_H
#endif /* GUCEF_ANIMATION_CANIMATIONJSONCODEC_H ? */

#ifndef ASSETCONVERTERLIB_CASSETSOCKETEXPORTER_H
#include "AssetConverterLib_CAssetSocketExporter.h"
#define ASSETCONVERTERLIB_CASSETSOCKETEXPORTER_H
#endif /* ASSETCONVERTERLIB_CASSETSOCKETEXPORTER_H ? */

#ifndef ASSETCONVERTERLIB_CCONVERSIONREPORT_H
#include "AssetConverterLib_CConversionReport.h"
#define ASSETCONVERTERLIB_CCONVERSIONREPORT_H
#endif /* ASSETCONVERTERLIB_CCONVERSIONREPORT_H ? */

#ifndef ASSETCONVERTERLIB_CVFSPATHS_H
#include "AssetConverterLib_CVfsPaths.h"
#define ASSETCONVERTERLIB_CVFSPATHS_H
#endif /* ASSETCONVERTERLIB_CVFSPATHS_H ? */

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

static const char* const ExporterSource = "Sockets";

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

/** Whether the node or a node above it is the joint of a skin */
static bool
HangsBelowJoint( const CAssetScene& scene, UInt32 node )
{GUCEF_TRACE;

    Int32 current = node < scene.m_nodes.size() ? (Int32) node : -1;
    for ( size_t guard=0; current >= 0 && guard <= scene.m_nodes.size(); ++guard )
    {
        for ( size_t s=0; s<scene.m_skins.size(); ++s )
            for ( size_t j=0; j<scene.m_skins[ s ].joints.size(); ++j )
                if ( scene.m_skins[ s ].joints[ j ] == (UInt32) current )
                    return true;
        current = scene.m_nodes[ current ].parent;
    }
    return false;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

UInt32
CAssetSocketExporter::CountOriginSockets( const CAssetScene& scene )
{GUCEF_TRACE;

    UInt32 count = 0;
    for ( size_t s=0; s<scene.m_sockets.size(); ++s )
        if ( !HangsBelowJoint( scene, scene.m_sockets[ s ].node ) )
            ++count;
    return count;
}

/*-------------------------------------------------------------------------*/

bool
CAssetSocketExporter::AppliesTo( const CAssetScene& scene )
{GUCEF_TRACE;

    return CountOriginSockets( scene ) > 0;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CAssetSocketExporter::GetSocketsPath( const CORE::CString& intermediateDir, const CORE::CString& assetPath )
{GUCEF_TRACE;

    return CVfsPaths::WithoutExtension( CVfsPaths::Join( intermediateDir, assetPath ) ) + "." + ANIMATION::CAnimationJsonCodec::SocketSetFileExtension;
}

/*-------------------------------------------------------------------------*/

UInt32
CAssetSocketExporter::Export( const CAssetScene& scene, const CORE::CString& intermediateDir, const CORE::CString& assetPath, CConversionReport& report )
{GUCEF_TRACE;

    const CORE::CString path = GetSocketsPath( intermediateDir, assetPath );
    ANIMATION::CSocketSet set;
    set.id = CVfsPaths::StemOf( assetPath );

    // the set the skeleton exporter wrote in this conversion, when it wrote one under this name
    VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
    const CConversionReportEntry& entry = report.SelectAsset( assetPath );
    bool writtenByThisRun = false;
    for ( size_t f=0; f<entry.files.size() && !writtenByThisRun; ++f )
        writtenByThisRun = entry.files[ f ].path == path;
    const ANIMATION::CAnimationJsonCodec codec;
    if ( writtenByThisRun )
    {
        CORE::CDynamicBuffer existing;
        if ( vfs.LoadFile( existing, path ) )
        {
            CORE::CDynamicBufferAccess in( existing );
            ANIMATION::CSocketSet loaded;
            if ( codec.ReadSocketSet( in, loaded ) )
                set = loaded;
        }
    }

    UInt32 added = 0;
    for ( size_t s=0; s<scene.m_sockets.size(); ++s )
    {
        const CAssetSocket& source = scene.m_sockets[ s ];
        if ( HangsBelowJoint( scene, source.node ) )
            continue;
        if ( source.node >= scene.m_nodes.size() )
        {
            report.AddWarning( ExporterSource, source.name, "the socket hangs below a node that the scene does not have: left out" );
            continue;
        }
        // the world transform of the socket: the nodes above it, up to the root
        MATH::TFloat32Transform3D offset = source.GetTransform();
        Int32 node = (Int32) source.node;
        for ( size_t guard=0; node >= 0 && guard <= scene.m_nodes.size(); ++guard )
        {
            offset = MATH::TFloat32Transform3D::Combine( scene.m_nodes[ node ].transform, offset );
            node = scene.m_nodes[ node ].parent;
        }
        ANIMATION::CSocketSet::SSocket socket;
        socket.name = source.name;
        socket.offset = offset;
        set.SetSocket( socket );
        ++added;
    }
    if ( 0 == added )
        return 0;

    CORE::CDynamicBuffer buffer( 1024, true );
    CORE::CDynamicBufferAccess access( buffer );
    vfs.CreateDir( CVfsPaths::FolderOf( path ) );
    if ( !ANIMATION::CAnimationJsonCodec::IsAvailable() )
    {
        report.AddWarning( ExporterSource, assetPath, "the JSON codec plugin is not loaded: the sockets are not written" );
        return 0;
    }
    if ( !codec.WriteSocketSet( set, access ) || !vfs.StoreAsFile( path, buffer, 0, true ) )
    {
        report.AddError( ExporterSource, path, "the socket set cannot be written" );
        return 0;
    }
    report.AddOutputFile( path, CORE::CString::StringVector() );
    report.AddInfo( ExporterSource, assetPath, CORE::UInt32ToString( added ) + " socket(s) on the origin of the model written to " + path );
    return added;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETCONVERTER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
