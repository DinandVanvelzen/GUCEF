/*
 *  gucefAUTH_PluginsTestApp: Application for testing the gucefAUTH plugins and the glue libraries of the stores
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

#ifndef GUCEF_AUTH_PLUGINSTESTAPP_TESTFAKEEPICHOST_H
#define GUCEF_AUTH_PLUGINSTESTAPP_TESTFAKEEPICHOST_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#include <string.h>

#ifndef GUCEF_PLUGINGLUE_EPIC_IEPICHOSTVIEW_H
#include "pluginglueEPIC_IEpicHostView.h"
#define GUCEF_PLUGINGLUE_EPIC_IEPICHOSTVIEW_H
#endif /* GUCEF_PLUGINGLUE_EPIC_IEPICHOSTVIEW_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/** A machine that lives in the test: a platform, a home, an environment, files and folders as text, and the command line of the process */
class CFakeEpicHostView : public GUCEF::PLUGINGLUE::EPIC::IEpicHostView
{
    public:

    GUCEF::PLUGINGLUE::EPIC::TEpicHostPlatform platform;
    GUCEF::CORE::CString home;
    GUCEF::CORE::CString::StringMap env;
    GUCEF::CORE::CString::StringMap files;
    GUCEF::CORE::CString::StringSet dirs;
    GUCEF::CORE::CString commandLine;
    mutable GUCEF::UInt32 reads;

    explicit CFakeEpicHostView( GUCEF::PLUGINGLUE::EPIC::TEpicHostPlatform hostPlatform = GUCEF::PLUGINGLUE::EPIC::EPICHOST_WINDOWS, const GUCEF::CORE::CString& homeDir = "C:/Users/test" )
        : GUCEF::PLUGINGLUE::EPIC::IEpicHostView(), platform( hostPlatform ), home( homeDir ), env(), files(), dirs(), commandLine(), reads( 0 )
    {
        if ( GUCEF::PLUGINGLUE::EPIC::EPICHOST_WINDOWS == hostPlatform )
            env[ "ProgramData" ] = "C:/ProgramData";
    }

    virtual GUCEF::PLUGINGLUE::EPIC::TEpicHostPlatform GetPlatform( void ) const GUCEF_VIRTUAL_OVERRIDE { return platform; }
    virtual GUCEF::CORE::CString GetHomeDirectory( void ) const GUCEF_VIRTUAL_OVERRIDE { return home; }
    virtual GUCEF::CORE::CString GetCommandLineText( void ) const GUCEF_VIRTUAL_OVERRIDE { return commandLine; }

    virtual GUCEF::CORE::CString GetEnvironmentValue( const GUCEF::CORE::CString& name ) const GUCEF_VIRTUAL_OVERRIDE
    {
        GUCEF::CORE::CString::StringMap::const_iterator i = env.find( name );
        return i != env.end() ? (*i).second : GUCEF::CORE::CString::Empty;
    }

    virtual bool DirectoryExists( const GUCEF::CORE::CString& path ) const GUCEF_VIRTUAL_OVERRIDE { return dirs.find( path ) != dirs.end(); }
    virtual bool FileExists( const GUCEF::CORE::CString& path ) const GUCEF_VIRTUAL_OVERRIDE { return files.find( path ) != files.end(); }

    virtual bool ReadTextFile( const GUCEF::CORE::CString& path, GUCEF::UInt32 maxBytes, GUCEF::CORE::CString& content ) const GUCEF_VIRTUAL_OVERRIDE
    {
        content.Clear();
        GUCEF::CORE::CString::StringMap::const_iterator i = files.find( path );
        if ( i == files.end() || strlen( (*i).second.C_String() ) > maxBytes )
            return false;
        ++reads;
        content = (*i).second;
        return true;
    }

    virtual bool ListDirectory( const GUCEF::CORE::CString& path, GUCEF::CORE::CString::StringVector& names ) const GUCEF_VIRTUAL_OVERRIDE
    {
        names.clear();
        if ( dirs.find( path ) == dirs.end() )
            return false;
        const GUCEF::CORE::CString prefix = path + "/";
        const size_t prefixBytes = strlen( prefix.C_String() );
        for ( GUCEF::CORE::CString::StringSet::const_iterator d = dirs.begin(); d != dirs.end(); ++d )
            AddIfDirectChild( prefix, prefixBytes, (*d), names );
        for ( GUCEF::CORE::CString::StringMap::const_iterator f = files.begin(); f != files.end(); ++f )
            AddIfDirectChild( prefix, prefixBytes, (*f).first, names );
        return true;
    }

    /** A folder and the folders above it */
    void AddDir( const GUCEF::CORE::CString& path )
    {
        GUCEF::CORE::CString current = path;
        while ( !current.IsNULLOrEmpty() && dirs.find( current ) == dirs.end() )
        {
            dirs.insert( current );
            GUCEF::Int32 slash = -1;
            for ( GUCEF::Int32 i=(GUCEF::Int32) strlen( current.C_String() ) - 1; i>=0; --i )
            {
                if ( '/' == current.C_String()[ i ] )
                {
                    slash = i;
                    break;
                }
            }
            if ( slash <= 0 )
                break;
            current = GUCEF::CORE::CString( current.C_String(), (GUCEF::UInt32) slash );
        }
    }

    void AddFile( const GUCEF::CORE::CString& path, const GUCEF::CORE::CString& content )
    {
        files[ path ] = content;
        GUCEF::Int32 slash = -1;
        for ( GUCEF::Int32 i=(GUCEF::Int32) strlen( path.C_String() ) - 1; i>=0; --i )
        {
            if ( '/' == path.C_String()[ i ] )
            {
                slash = i;
                break;
            }
        }
        if ( slash > 0 )
            AddDir( GUCEF::CORE::CString( path.C_String(), (GUCEF::UInt32) slash ) );
    }

    private:

    static void AddIfDirectChild( const GUCEF::CORE::CString& prefix, size_t prefixBytes, const GUCEF::CORE::CString& candidate, GUCEF::CORE::CString::StringVector& names )
    {
        const char* chars = candidate.C_String();
        if ( strlen( chars ) > prefixBytes && 0 == strncmp( chars, prefix.C_String(), prefixBytes ) && GUCEF_NULL == strchr( chars + prefixBytes, '/' ) )
            names.push_back( GUCEF::CORE::CString( chars + prefixBytes ) );
    }
};

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_AUTH_PLUGINSTESTAPP_TESTFAKEEPICHOST_H ? */
