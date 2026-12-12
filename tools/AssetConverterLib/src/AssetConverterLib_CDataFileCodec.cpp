/*
 *  AssetConverterLib: library with the asset conversion pipeline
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

#ifndef GUCEF_CORE_CDYNAMICBUFFERACCESS_H
#include "CDynamicBufferAccess.h"
#define GUCEF_CORE_CDYNAMICBUFFERACCESS_H
#endif /* GUCEF_CORE_CDYNAMICBUFFERACCESS_H ? */

#ifndef GUCEF_CORE_CDSTORECODECREGISTRY_H
#include "CDStoreCodecRegistry.h"
#define GUCEF_CORE_CDSTORECODECREGISTRY_H
#endif /* GUCEF_CORE_CDSTORECODECREGISTRY_H ? */

#ifndef GUCEF_CORE_CCOREGLOBAL_H
#include "gucefCORE_CCoreGlobal.h"
#define GUCEF_CORE_CCOREGLOBAL_H
#endif /* GUCEF_CORE_CCOREGLOBAL_H ? */

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_VFS_CVFSGLOBAL_H
#include "gucefVFS_CVfsGlobal.h"
#define GUCEF_VFS_CVFSGLOBAL_H
#endif /* GUCEF_VFS_CVFSGLOBAL_H ? */

#ifndef GUCEF_VFS_CVFS_H
#include "gucefVFS_CVFS.h"
#define GUCEF_VFS_CVFS_H
#endif /* GUCEF_VFS_CVFS_H ? */

#ifndef ASSETCONVERTERLIB_CCANONICALJSON_H
#include "AssetConverterLib_CCanonicalJson.h"
#define ASSETCONVERTERLIB_CCANONICALJSON_H
#endif /* ASSETCONVERTERLIB_CCANONICALJSON_H ? */

#include "AssetConverterLib_CDataFileCodec.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETCONVERTER {

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

bool
IsContainer( const CORE::CDataNode& node )
{
    return GUCEF_DATATYPE_OBJECT == node.GetNodeType() || GUCEF_DATATYPE_ARRAY == node.GetNodeType();
}

/** The codecs give the top object as the node itself or as its only child: the members end up in 'tree' either way */
void
HoistTopObject( const CORE::CDataNode& loaded, CORE::CDataNode& tree )
{
    if ( 0 == loaded.GetAttCount() && 1 == loaded.GetNrOfDirectChildNodes() )
    {
        const CORE::CDataNode* top = loaded.GetFirstChild();
        if ( GUCEF_NULL != top && top->GetName().IsNULLOrEmpty() && IsContainer( *top ) )
        {
            tree = *top;
            return;
        }
    }
    tree = loaded;
}

bool
FindCodec( const CORE::CString& fileName, CORE::CDStoreCodecRegistry::TDStoreCodecPtr& codec )
{
    const CORE::CString name = CDataFileCodec::GetCodecName( fileName );
    if ( name.IsNULLOrEmpty() )
        return false;
    return CORE::CCoreGlobal::Instance()->GetDStoreCodecRegistry().TryLookup( name, codec, false ) && !codec.IsNULL();
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CORE::CString
CDataFileCodec::GetCodecName( const CORE::CString& fileName )
{GUCEF_TRACE;

    const Int32 slash = fileName.HasChar( '/', false );
    const CORE::CString name = slash < 0 ? fileName : fileName.SubstrFromRange( (UInt32) slash+1, fileName.Length() );
    const Int32 dot = name.HasChar( '.', false );
    if ( dot < 0 || dot+1 >= (Int32) name.Length() )
        return CORE::CString::Empty;
    return name.SubstrFromRange( (UInt32) dot+1, name.Length() ).Lowercase();
}

/*-------------------------------------------------------------------------*/

bool
CDataFileCodec::IsCodecAvailable( const CORE::CString& fileName )
{GUCEF_TRACE;

    CORE::CDStoreCodecRegistry::TDStoreCodecPtr codec;
    return FindCodec( fileName, codec );
}

/*-------------------------------------------------------------------------*/

CORE::CString
CDataFileCodec::MakeFileName( const CORE::CString& name, const CORE::CString& kindExtension, const CORE::CString& codecName )
{GUCEF_TRACE;

    return name + '.' + kindExtension + '.' + codecName;
}

/*-------------------------------------------------------------------------*/

bool
CDataFileCodec::ToBuffer( const CORE::CDataNode& tree, const CORE::CString& fileName, CORE::CDynamicBuffer& bytes )
{GUCEF_TRACE;

    if ( GetCodecName( fileName ) == "json" )
    {
        CCanonicalJson::ToJson( tree, bytes );
        return true;
    }

    CORE::CDStoreCodecRegistry::TDStoreCodecPtr codec;
    if ( !FindCodec( fileName, codec ) )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "DataFileCodec: no data store codec is registered for the extension of \"" << fileName << "\"" );
        return false;
    }
    CORE::CDynamicBuffer written( 4096, true );
    CORE::CDynamicBufferAccess access( written );
    if ( !codec->StoreDataTree( &tree, &access ) )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "DataFileCodec: the codec of \"" << fileName << "\" cannot write the tree" );
        return false;
    }
    bytes.Append( written.GetConstBufferPtr(), written.GetDataSize() );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CDataFileCodec::FromBuffer( const CORE::CDynamicBuffer& bytes, const CORE::CString& fileName, CORE::CDataNode& tree )
{GUCEF_TRACE;

    CORE::CDStoreCodecRegistry::TDStoreCodecPtr codec;
    if ( !FindCodec( fileName, codec ) )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "DataFileCodec: no data store codec is registered for the extension of \"" << fileName << "\"" );
        return false;
    }
    CORE::CDynamicBufferAccess access( bytes );
    CORE::CDataNode loaded;
    if ( !codec->BuildDataTree( &loaded, &access ) )
        return false;
    HoistTopObject( loaded, tree );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CDataFileCodec::Store( const CORE::CString& vfsPath, const CORE::CDataNode& tree )
{GUCEF_TRACE;

    CORE::CDynamicBuffer bytes( 4096, true );
    if ( !ToBuffer( tree, vfsPath, bytes ) )
        return false;
    VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
    const CORE::CString folder = CORE::StripFilename( vfsPath );
    if ( !folder.IsNULLOrEmpty() )
        vfs.CreateDir( folder );
    if ( !vfs.StoreAsFile( vfsPath, bytes, 0, true ) )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "DataFileCodec: cannot write " << vfsPath );
        return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CDataFileCodec::Load( const CORE::CString& vfsPath, CORE::CDataNode& tree )
{GUCEF_TRACE;

    CORE::CDynamicBuffer bytes;
    if ( !VFS::CVfsGlobal::Instance()->GetVfs().LoadFile( bytes, vfsPath ) )
        return false;
    return FromBuffer( bytes, vfsPath, tree );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETCONVERTER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
