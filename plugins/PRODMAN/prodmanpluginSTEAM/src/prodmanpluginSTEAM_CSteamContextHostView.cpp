/*
 *  prodmanpluginSTEAM: gucefPRODMAN plugin: the store integration of Steam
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

#include "prodmanpluginSTEAM_CSteamContextHostView.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace PRODMANPLUGIN {
namespace STEAM {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CSteamContextHostView::CSteamContextHostView( const AUTHPLUGIN::STEAM::ISteamHostView& view ,
                                              const PRODMAN::CStoreInstallContext& context  )
    : AUTHPLUGIN::STEAM::ISteamHostView()
    , m_view( view )
    , m_context( context )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CSteamContextHostView::~CSteamContextHostView()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

AUTHPLUGIN::STEAM::TSteamHostPlatform
CSteamContextHostView::GetPlatform( void ) const
{GUCEF_TRACE;

    return m_view.GetPlatform();
}

/*-------------------------------------------------------------------------*/

CORE::CString
CSteamContextHostView::GetHomeDirectory( void ) const
{GUCEF_TRACE;

    return m_view.GetHomeDirectory();
}

/*-------------------------------------------------------------------------*/

CORE::CString
CSteamContextHostView::GetEnvironmentValue( const CORE::CString& name ) const
{GUCEF_TRACE;

    CORE::CString value;
    if ( m_context.GetEnvironmentValue( name, value ) && !value.IsNULLOrEmpty() )
        return value;
    return m_view.GetEnvironmentValue( name );
}

/*-------------------------------------------------------------------------*/

bool
CSteamContextHostView::DirectoryExists( const CORE::CString& path ) const
{GUCEF_TRACE;

    return m_view.DirectoryExists( path );
}

/*-------------------------------------------------------------------------*/

bool
CSteamContextHostView::FileExists( const CORE::CString& path ) const
{GUCEF_TRACE;

    return m_view.FileExists( path );
}

/*-------------------------------------------------------------------------*/

bool
CSteamContextHostView::ReadTextFile( const CORE::CString& path, UInt32 maxBytes, CORE::CString& content ) const
{GUCEF_TRACE;

    return m_view.ReadTextFile( path, maxBytes, content );
}

/*-------------------------------------------------------------------------*/

bool
CSteamContextHostView::IsProcessRunning( UInt32 processId, const CORE::CString& nameHint ) const
{GUCEF_TRACE;

    return m_view.IsProcessRunning( processId, nameHint );
}

/*-------------------------------------------------------------------------*/

bool
CSteamContextHostView::ReadRegistryString( const CORE::CString& key, const CORE::CString& valueName, CORE::CString& value ) const
{GUCEF_TRACE;

    return m_view.ReadRegistryString( key, valueName, value );
}

/*-------------------------------------------------------------------------*/

bool
CSteamContextHostView::ReadRegistryDword( const CORE::CString& key, const CORE::CString& valueName, UInt32& value ) const
{GUCEF_TRACE;

    return m_view.ReadRegistryDword( key, valueName, value );
}

/*-------------------------------------------------------------------------*/

bool
CSteamContextHostView::ReadMachineRegistryString( const CORE::CString& key, const CORE::CString& valueName, CORE::CString& value ) const
{GUCEF_TRACE;

    return m_view.ReadMachineRegistryString( key, valueName, value );
}

/*-------------------------------------------------------------------------*/

bool
CSteamContextHostView::ListDirectory( const CORE::CString& path, CORE::CString::StringVector& names ) const
{GUCEF_TRACE;

    return m_view.ListDirectory( path, names );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace STEAM */
}; /* namespace PRODMANPLUGIN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
