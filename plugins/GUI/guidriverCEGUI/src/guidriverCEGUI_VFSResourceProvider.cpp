/*
 *  guidriverCEGUI: glue module for the CEGUI GUI backend
 *  Copyright (C) 2002 - 2008.  Dinand Vanvelzen
 *
 *  This library is free software; you can redistribute it and/or
 *  modify it under the terms of the GNU Lesser General Public
 *  License as published by the Free Software Foundation; either
 *  version 2.1 of the License, or (at your option) any later version.
 *
 *  This library is distributed in the hope that it will be useful,
 *  but WITHOUT ANY WARRANTY; without even the implied warranty of
 *  MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE. See the GNU
 *  Lesser General Public License for more details.
 *
 *  You should have received a copy of the GNU Lesser General Public
 *  License along with this library; if not, write to the Free Software
 *  Foundation, Inc., 59 Temple Place, Suite 330, Boston, MA 02111-1307 USA
 */

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_VFS_CVFSGLOBAL_H
#include "gucefVFS_CVfsGlobal.h"
#define GUCEF_VFS_CVFSGLOBAL_H
#endif /* GUCEF_VFS_CVFSGLOBAL_H ? */

#ifndef _CEGUIExceptions_h_
#include "CEGUI/Exceptions.h"
#define _CEGUIExceptions_h_
#endif /* _CEGUIExceptions_h_ ? */

#ifndef GUCEF_GUIDRIVERCEGUI_MACROS_H
#include "guidriverCEGUI_macros.h" 
#define GUCEF_GUIDRIVERCEGUI_MACROS_H
#endif /* GUCEF_GUIDRIVERCEGUI_MACROS_H ? */

#include "guidriverCEGUI_VFSResourceProvider.h" 

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace GUIDRIVERCEGUI {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

VfsResourceProvider::VfsResourceProvider()
    : m_containerMap() ,
      m_groupMap() ,
      m_defaultResourceGroup()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

VfsResourceProvider::~VfsResourceProvider()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
VfsResourceProvider::setDefaultResourceGroup( const CEGUI::String& resourceGroup )
{GUCEF_TRACE;

    m_defaultResourceGroup = resourceGroup;
}
/*-------------------------------------------------------------------------*/

void
VfsResourceProvider::setResourceGroupDirectory( const CEGUI::String& resourceGroup , 
                                                const CEGUI::String& directory     )
{GUCEF_TRACE;

    m_groupMap[ resourceGroup ] = directory;
}

/*-------------------------------------------------------------------------*/

const CEGUI::String&
VfsResourceProvider::getResourceGroupDirectory( const CEGUI::String& resourceGroup )
{GUCEF_TRACE;
    
    return m_groupMap[ resourceGroup ];
}

/*-------------------------------------------------------------------------*/

void 
VfsResourceProvider::clearResourceGroupDirectory( const CEGUI::String& resourceGroup )
{GUCEF_TRACE;
    
    m_groupMap.erase( resourceGroup );
}

/*-------------------------------------------------------------------------*/

void
VfsResourceProvider::loadRawDataContainer( const CEGUI::String& filename      , 
                                           CEGUI::RawDataContainer& output    , 
                                           const CEGUI::String& resourceGroup )
{GUCEF_TRACE;
    
    // everything in CEGUI works based on resource groups
    // make sure we dont use an empty one
    const CEGUI::String* rscGroup = &resourceGroup;
    if ( resourceGroup.empty() )
    {
        rscGroup = &m_defaultResourceGroup;
    }

    CORE::CString filePath;
    CORE::CString fileName = filename;
    TCEStringMap::iterator i = m_groupMap.find( *rscGroup );
    if ( i != m_groupMap.end() )
    {
        filePath = (*i).second;
    }

    filePath = CORE::CombinePath( filePath, fileName );

    VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();

    VFS::TBasicVfsResourcePtr file = vfs.GetFile( filePath, "rb", false );
    CORE::IOAccessPtr fileAccess;
    if ( !file.IsNULL() )
        fileAccess = file->GetAccess();
    if ( fileAccess.IsNULL() )
    {
        // CEGUI expects an exception for a resource that is not there
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "VfsResourceProvider:loadRawDataContainer: Unable to load resource from path: " << filePath );
        CEGUI_THROW( CEGUI::FileIOException( "VfsResourceProvider: Unable to load resource from path: " + filePath.STL_String() ) );
    }

    // the container releases its memory with the matching CEGUI macro
    const UInt32 dataSize = (UInt32) fileAccess->GetSize();
    CEGUI::uint8* buffer = CEGUI_NEW_ARRAY_PT( CEGUI::uint8, dataSize + 1, CEGUI::RawDataContainer );
    const UInt32 bytesRead = dataSize > 0 ? fileAccess->Read( buffer, 1, dataSize ) : 0;
    buffer[ bytesRead ] = 0;
    output.setData( buffer );
    output.setSize( bytesRead );
    if ( bytesRead != dataSize )
    {
        output.release();
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "VfsResourceProvider:loadRawDataContainer: Read " << bytesRead << " of " << dataSize << " bytes from path: " << filePath );
        CEGUI_THROW( CEGUI::FileIOException( "VfsResourceProvider: Unable to read resource from path: " + filePath.STL_String() ) );
    }

    DataContainerInfoPtr info = DataContainerInfoPtr( GUCEF_NEW TDataContainerInfo );
    info->fileHandle = file;
    info->requestFilename = fileName;
    info->requestresourceGroup = resourceGroup;
    m_containerMap[ buffer ] = info;
}

/*-------------------------------------------------------------------------*/

void
VfsResourceProvider::unloadRawDataContainer( CEGUI::RawDataContainer& data )
{GUCEF_TRACE;
    
    TContainerMap::iterator i = m_containerMap.find( (void*) data.getDataPtr() );
    if ( i != m_containerMap.end() )
    {
        m_containerMap.erase( i );
    }
    data.release();
}

/*-------------------------------------------------------------------------*/

VfsResourceProvider::DataContainerInfoPtr 
VfsResourceProvider::GetInfoOnLoadedContainer( const CEGUI::RawDataContainer& container )
{GUCEF_TRACE;

    TContainerMap::iterator i = m_containerMap.find( (void*) container.getDataPtr() );
    if ( i != m_containerMap.end() )
    {
        return (*i).second;
    }
    return DataContainerInfoPtr();
}

/*-------------------------------------------------------------------------*/

size_t
VfsResourceProvider::getResourceGroupFileNames( std::vector<CEGUI::String>& out_vec ,
                                                const CEGUI::String& file_pattern   ,
                                                const CEGUI::String& resourceGroup  )
{GUCEF_TRACE;
    
    CORE::CString filePath;
    TCEStringMap::iterator i = m_groupMap.find( resourceGroup );
    if ( i != m_groupMap.end() )
    {
        filePath = (*i).second;
    }

    VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();

    VFS::CVFS::TStringVector fileList;
    vfs.GetFileList( fileList, filePath, false, false, file_pattern );
    VFS::CVFS::TStringVector::iterator n = fileList.begin();
    while ( n != fileList.end() )
    {   
        out_vec.push_back( (*n) );
        ++n;
    }

    return out_vec.size();
}
/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace GUIDRIVERCEGUI */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
