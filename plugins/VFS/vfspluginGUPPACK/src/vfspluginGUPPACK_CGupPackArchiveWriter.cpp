/*
 *  vfspluginGUPPACK: GUCEF VFS plugin for the guppack asset package format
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

#ifndef GUCEF_CORE_CORECODECTYPES_H
#include "gucefCORE_CoreCodecTypes.h"
#define GUCEF_CORE_CORECODECTYPES_H
#endif /* GUCEF_CORE_CORECODECTYPES_H ? */

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_VFSPLUGIN_GUPPACK_CGUPPACKARCHIVEWRITER_H
#include "vfspluginGUPPACK_CGupPackArchiveWriter.h"
#define GUCEF_VFSPLUGIN_GUPPACK_CGUPPACKARCHIVEWRITER_H
#endif /* GUCEF_VFSPLUGIN_GUPPACK_CGUPPACKARCHIVEWRITER_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace VFSPLUGIN {
namespace GUPPACK {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CGupPackArchiveWriter::CGupPackArchiveWriter( void )
    : VFS::CIArchiveWriter()
    , m_builderSettings()
    , m_builder( GUCEF_NULL )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CGupPackArchiveWriter::~CGupPackArchiveWriter()
{GUCEF_TRACE;

    GUCEF_DELETE m_builder;
    m_builder = GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

void
CGupPackArchiveWriter::SetBuilderSettings( const SGupPackBuilderSettings& settings )
{GUCEF_TRACE;

    m_builderSettings = settings;
}

/*-------------------------------------------------------------------------*/

bool
CGupPackArchiveWriter::Open( CORE::CIOAccess& output )
{GUCEF_TRACE;

    if ( GUCEF_NULL != m_builder )
        return false;
    m_builder = GUCEF_NEW CGupPackBuilder( output, m_builderSettings );
    return m_builder->GetError().IsNULLOrEmpty();
}

/*-------------------------------------------------------------------------*/

bool
CGupPackArchiveWriter::AddFile( const CORE::CString& nameInArchive                ,
                                CORE::CIOAccess& source                           ,
                                const VFS::CArchiveWriterEntrySettings& settings  )
{GUCEF_TRACE;

    if ( GUCEF_NULL == m_builder )
        return false;

    SGupPackEntrySettings entry;
    entry.scope = GUPPACK_SCOPE_NONE;

    if ( settings.compression == VFS::CArchiveWriterEntrySettings::COMPRESSION_DEFLATE )
    {
        entry.scope = GUPPACK_SCOPE_BLOCK;
        if ( settings.compressionLevel >= 0 )
            entry.codecParams[ "level" ] = CORE::ToString( settings.compressionLevel );
    }
    if ( !settings.compressionCodecName.IsNULLOrEmpty() )
    {
        const Int32 slash = settings.compressionCodecName.HasChar( '/', true );
        if ( slash <= 0 )
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "GupPackArchiveWriter: The codec name must be family/type: " + settings.compressionCodecName );
            return false;
        }
        entry.codecFamily = settings.compressionCodecName.SubstrToIndex( (UInt32) slash, true );
        entry.codecType = settings.compressionCodecName.CutChars( (UInt32) slash + 1, true );
        entry.scope = GUPPACK_SCOPE_BLOCK;
    }

    for ( CORE::CString::StringMap::const_iterator i = settings.compressionCodecParameters.begin(); i != settings.compressionCodecParameters.end(); ++i )
    {
        const CORE::CString& key = (*i).first;
        if ( key == "guppack.scope" )
        {
            const CORE::CString value = (*i).second.Lowercase();
            if ( value == "stream" )
                entry.scope = GUPPACK_SCOPE_STREAM;
            else if ( value == "none" )
                entry.scope = GUPPACK_SCOPE_NONE;
            else
                entry.scope = GUPPACK_SCOPE_BLOCK;
        }
        else if ( key == "guppack.passthrough" )
            entry.passthrough = ( (*i).second.Lowercase() == "true" );
        else if ( key == "guppack.archiveType" )
        {
            entry.isArchive = true;
            entry.archiveType = (*i).second;
        }
        else if ( key.StartsWith( "guppack." ) )
            continue;
        else
            entry.codecParams[ key ] = (*i).second;
    }

    if ( entry.passthrough )
        entry.scope = GUPPACK_SCOPE_NONE;
    entry.modificationTimeMs = settings.modificationTime.ToUnixEpochBasedTicksInMillisecs();
    return m_builder->AddEntry( nameInArchive, source, entry );
}

/*-------------------------------------------------------------------------*/

bool
CGupPackArchiveWriter::AddDirectory( const CORE::CString& nameInArchive      ,
                                     const CORE::CDateTime& modificationTime )
{GUCEF_TRACE;

    // directories that hold entries are implied by the names of the entries: this is for the empty ones
    if ( GUCEF_NULL == m_builder )
        return false;
    return m_builder->AddDirectory( nameInArchive );
}

/*-------------------------------------------------------------------------*/

bool
CGupPackArchiveWriter::Close( void )
{GUCEF_TRACE;

    if ( GUCEF_NULL == m_builder )
        return false;
    const bool ok = m_builder->Finish();
    if ( !ok )
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "GupPackArchiveWriter: " + m_builder->GetError() );
    return ok;
}

/*-------------------------------------------------------------------------*/

bool
CGupPackArchiveWriter::IsOpen( void ) const
{GUCEF_TRACE;

    return GUCEF_NULL != m_builder && !m_builder->IsFinished();
}

/*-------------------------------------------------------------------------*/

CORE::CString
CGupPackArchiveWriter::GetArchiveType( void ) const
{GUCEF_TRACE;

    return "guppack";
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace GUPPACK */
}; /* namespace VFSPLUGIN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
