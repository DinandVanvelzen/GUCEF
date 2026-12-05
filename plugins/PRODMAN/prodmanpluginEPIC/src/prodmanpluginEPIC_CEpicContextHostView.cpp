/*
 *  prodmanpluginEPIC: gucefPRODMAN plugin: the store integration of the Epic Games launcher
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

#ifndef GUCEF_CORE_SECUREMEMORY_H
#include "gucefCORE_SecureMemory.h"
#define GUCEF_CORE_SECUREMEMORY_H
#endif /* GUCEF_CORE_SECUREMEMORY_H ? */

#ifndef GUCEF_PLUGINGLUE_EPIC_TEXTUTILS_H
#include "pluginglueEPIC_TextUtils.h"
#define GUCEF_PLUGINGLUE_EPIC_TEXTUTILS_H
#endif /* GUCEF_PLUGINGLUE_EPIC_TEXTUTILS_H ? */

#include "prodmanpluginEPIC_CEpicContextHostView.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace PRODMANPLUGIN {
namespace EPIC {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CEpicContextHostView::CEpicContextHostView( const PLUGINGLUE::EPIC::IEpicHostView& view ,
                                            const PRODMAN::CStoreInstallContext& context )
    : PLUGINGLUE::EPIC::IEpicHostView()
    , m_view( view )
    , m_context( context )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CEpicContextHostView::~CEpicContextHostView()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

PLUGINGLUE::EPIC::TEpicHostPlatform
CEpicContextHostView::GetPlatform( void ) const
{GUCEF_TRACE;

    return m_view.GetPlatform();
}

/*-------------------------------------------------------------------------*/

CORE::CString
CEpicContextHostView::GetHomeDirectory( void ) const
{GUCEF_TRACE;

    return m_view.GetHomeDirectory();
}

/*-------------------------------------------------------------------------*/

CORE::CString
CEpicContextHostView::GetEnvironmentValue( const CORE::CString& name ) const
{GUCEF_TRACE;

    CORE::CString value;
    if ( m_context.GetEnvironmentValue( name, value ) && !value.IsNULLOrEmpty() )
        return value;
    return m_view.GetEnvironmentValue( name );
}

/*-------------------------------------------------------------------------*/

bool
CEpicContextHostView::DirectoryExists( const CORE::CString& path ) const
{GUCEF_TRACE;

    return m_view.DirectoryExists( path );
}

/*-------------------------------------------------------------------------*/

bool
CEpicContextHostView::FileExists( const CORE::CString& path ) const
{GUCEF_TRACE;

    return m_view.FileExists( path );
}

/*-------------------------------------------------------------------------*/

bool
CEpicContextHostView::ReadTextFile( const CORE::CString& path, UInt32 maxBytes, CORE::CString& content ) const
{GUCEF_TRACE;

    return m_view.ReadTextFile( path, maxBytes, content );
}

/*-------------------------------------------------------------------------*/

bool
CEpicContextHostView::ListDirectory( const CORE::CString& path, CORE::CString::StringVector& names ) const
{GUCEF_TRACE;

    return m_view.ListDirectory( path, names );
}

/*-------------------------------------------------------------------------*/

CORE::CString
CEpicContextHostView::GetCommandLineText( void ) const
{GUCEF_TRACE;

    const CORE::CString::StringVector& arguments = m_context.GetArguments();
    if ( arguments.empty() )
        return m_view.GetCommandLineText();

    CORE::CString line;
    for ( size_t i=0; i<arguments.size(); ++i )
    {
        CORE::CString quoted = PLUGINGLUE::EPIC::QuoteArgument( arguments[ i ] );
        if ( i > 0 )
            line += " ";
        line += quoted;
        CORE::SecureWipeString( quoted );
    }
    return line;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace EPIC */
}; /* namespace PRODMANPLUGIN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
