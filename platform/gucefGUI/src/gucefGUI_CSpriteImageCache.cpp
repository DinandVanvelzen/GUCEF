/*
 *  gucefGUI: GUCEF module providing a uniform interface towards GUI backends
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

#ifndef GUCEF_VFS_CVFS_H
#include "gucefVFS_CVFS.h"
#define GUCEF_VFS_CVFS_H
#endif /* GUCEF_VFS_CVFS_H ? */

#ifndef GUCEF_VFS_CVFSGLOBAL_H
#include "gucefVFS_CVfsGlobal.h"
#define GUCEF_VFS_CVFSGLOBAL_H
#endif /* GUCEF_VFS_CVFSGLOBAL_H ? */

#ifndef GUCEF_GUI_CGUICONTEXT_H
#include "gucefGUI_CGUIContext.h"
#define GUCEF_GUI_CGUICONTEXT_H
#endif /* GUCEF_GUI_CGUICONTEXT_H ? */

#include "gucefGUI_CSpriteImageCache.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace GUI {

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

class CVfsSpriteSheetSource : public IMAGE::CISpriteSheetSource
{
    public:

    virtual bool HasFile( const CString& path ) GUCEF_VIRTUAL_OVERRIDE
    {
        return VFS::CVfsGlobal::Instance()->GetVfs().FileExists( path );
    }

    virtual bool GetFile( const CString& path, CORE::CDynamicBuffer& bytes ) GUCEF_VIRTUAL_OVERRIDE
    {
        return VFS::CVfsGlobal::Instance()->GetVfs().LoadFile( bytes, path );
    }

    virtual void GetFileNames( const CString& folder, CString::StringVector& names ) GUCEF_VIRTUAL_OVERRIDE
    {
        names.clear();
        VFS::CVFS::TStringVector found;
        VFS::CVfsGlobal::Instance()->GetVfs().GetFileList( found, folder, false, false, CString::Empty );
        for ( size_t i=0; i<found.size(); ++i )
            names.push_back( found[ i ] );
    }
};

/** It has no state: all caches share it */
IMAGE::CISpriteSheetSource&
GetVfsSource( void )
{
    static CVfsSpriteSheetSource source;
    return source;
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CSpriteImageCache::CSpriteImageCache( CGUIContext& context )
    : IMAGE::CSpriteSheetCache( GetVfsSource() )
    , m_context( context )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CSpriteImageCache::~CSpriteImageCache()
{GUCEF_TRACE;

    // the images that are left go with the context
}

/*-------------------------------------------------------------------------*/

CString
CSpriteImageCache::GetImageAlias( const CString& pagePath )
{GUCEF_TRACE;

    return "#Sprite:" + pagePath;
}

/*-------------------------------------------------------------------------*/

void
CSpriteImageCache::OnPageLoaded( const CString& pagePath, const IMAGE::TPixelMapPtr& pixels )
{GUCEF_TRACE;

    m_context.RegisterImage( GetImageAlias( pagePath ), pixels );
}

/*-------------------------------------------------------------------------*/

void
CSpriteImageCache::OnPageDropped( const CString& pagePath )
{GUCEF_TRACE;

    m_context.UnregisterImage( GetImageAlias( pagePath ) );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace GUI */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
