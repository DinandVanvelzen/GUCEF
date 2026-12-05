/*
 *  AssetWorkbenchLib: the folder of the files an MCP host leaves for its clients, through the VFS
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

#ifndef GUCEF_VFS_CVFSGLOBAL_H
#include "gucefVFS_CVfsGlobal.h"
#define GUCEF_VFS_CVFSGLOBAL_H
#endif /* GUCEF_VFS_CVFSGLOBAL_H ? */

#ifndef GUCEF_VFS_CVFS_H
#include "gucefVFS_CVFS.h"
#define GUCEF_VFS_CVFS_H
#endif /* GUCEF_VFS_CVFS_H ? */

#ifndef ASSETWORKBENCHLIB_CPHOTOBOOTHFILES_H
#include "AssetWorkbenchLib_CPhotoboothFiles.h"
#define ASSETWORKBENCHLIB_CPHOTOBOOTHFILES_H
#endif /* ASSETWORKBENCHLIB_CPHOTOBOOTHFILES_H ? */

#include "AssetWorkbenchLib_CWorkbenchStateFolder.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETWORKBENCH {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CWorkbenchStateFolder::CWorkbenchStateFolder( void )
    : m_folder()
    , m_open( false )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CWorkbenchStateFolder::~CWorkbenchStateFolder()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

bool
CWorkbenchStateFolder::Open( const CORE::CString& diskFolder, CORE::CString& problem )
{GUCEF_TRACE;

    m_open = m_folder.Open( CPhotoboothFiles::GetFullDiskPath( diskFolder ), problem );
    return m_open;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CWorkbenchStateFolder::GetPath( const CORE::CString& fileName ) const
{GUCEF_TRACE;

    return m_folder.GetVfsFolder() + "/" + fileName;
}

/*-------------------------------------------------------------------------*/

bool
CWorkbenchStateFolder::Exists( const CORE::CString& fileName ) const
{GUCEF_TRACE;

    return m_open && VFS::CVfsGlobal::Instance()->GetVfs().FileExists( GetPath( fileName ) );
}

/*-------------------------------------------------------------------------*/

bool
CWorkbenchStateFolder::Write( const CORE::CString& fileName, const CORE::CString& text )
{GUCEF_TRACE;

    if ( !m_open )
        return false;
    CORE::CDynamicBuffer content;
    if ( !text.IsNULLOrEmpty() )
        content.CopyFrom( text.ByteSize() - 1, text.C_String() );
    return VFS::CVfsGlobal::Instance()->GetVfs().StoreAsFileAtomically( GetPath( fileName ), content, true );
}

/*-------------------------------------------------------------------------*/

bool
CWorkbenchStateFolder::Replace( const CORE::CString& fileName, const CORE::CString& targetName )
{GUCEF_TRACE;

    return m_open && VFS::CVfsGlobal::Instance()->GetVfs().MoveFileAtomically( GetPath( fileName ), GetPath( targetName ), true );
}

/*-------------------------------------------------------------------------*/

bool
CWorkbenchStateFolder::Remove( const CORE::CString& fileName )
{GUCEF_TRACE;

    return m_open && VFS::CVfsGlobal::Instance()->GetVfs().DeleteFile( GetPath( fileName ), true );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETWORKBENCH */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
