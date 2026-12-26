/*
 *  gucefDRN_FuzzApp: GUCEF fuzz test application for the DRN module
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

#ifndef GUCEF_CORE_DVCPPFILEUTILS_H
#include "dvcppfileutils.h"
#define GUCEF_CORE_DVCPPFILEUTILS_H
#endif /* GUCEF_CORE_DVCPPFILEUTILS_H ? */

#ifndef GUCEF_DRN_FUZZAPP_FUZZDRNFOLDERSEEDWRITER_H
#include "FuzzDRNFolderSeedWriter.h"
#define GUCEF_DRN_FUZZAPP_FUZZDRNFOLDERSEEDWRITER_H
#endif /* GUCEF_DRN_FUZZAPP_FUZZDRNFOLDERSEEDWRITER_H ? */

/*-------------------------------------------------------------------------*/

namespace DRNFUZZ {

using namespace GUCEF;

CFuzzDRNFolderSeedWriter::CFuzzDRNFolderSeedWriter( const CORE::CString& folder )
    : CFuzzDRNSeedWriter()
    , m_folder( folder )
    , m_count( 0 )
{GUCEF_TRACE;

    // the directories of the path of a file in the folder, the folder itself being the last
    CORE::CreatePathDirectories( CORE::CombinePath( m_folder, "input" ) );
}

/*-------------------------------------------------------------------------*/

bool
CFuzzDRNFolderSeedWriter::Add( const CORE::CString& name, const UInt8* data, UInt32 size )
{GUCEF_TRACE;

    CORE::CDynamicBuffer buffer;
    buffer.CopyFrom( size, data );
    if ( !buffer.WriteContentToFile( CORE::CombinePath( m_folder, name ), 0, true ) )
        return false;
    ++m_count;
    return true;
}

/*-------------------------------------------------------------------------*/

UInt32
CFuzzDRNFolderSeedWriter::GetCount( void ) const
{GUCEF_TRACE;

    return m_count;
}

}; /* namespace DRNFUZZ */
