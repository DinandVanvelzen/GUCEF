/*
 *  gucefCORE: GUCEF module providing O/S abstraction and generic solutions
 *  Copyright (C) 2002 - 2007.  Dinand Vanvelzen
 *
 *  This library is free software; you can redistribute it and/or
 *  modify it under the terms of the GNU Lesser General Public
 *  License as published by the Free Software Foundation; either
 *  version 2.1 of the License, or (at your option) any later version.
 *
 *  This library is distributed in the hope that it will be useful,
 *  but WITHOUT ANY WARRANTY; without even the implied warranty of
 *  MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the GNU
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

#include <string.h>

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_CORE_CGENERICPLUGINMANAGER_H
#include "CGenericPluginManager.h"
#define GUCEF_CORE_CGENERICPLUGINMANAGER_H
#endif /* GUCEF_CORE_CGENERICPLUGINMANAGER_H ? */

#ifndef GUCEF_CORE_CGUCEFAPPLICATION_H
#include "CGUCEFApplication.h"
#define GUCEF_CORE_CGUCEFAPPLICATION_H
#endif /* GUCEF_CORE_CGUCEFAPPLICATION_H ? */

#ifndef GUCEF_CORE_CPLUGINCONTROL_H
#include "CPluginControl.h"
#define GUCEF_CORE_CPLUGINCONTROL_H
#endif /* GUCEF_CORE_CPLUGINCONTROL_H ? */

#ifndef GUCEF_CORE_CONFIGSTORE_H
#include "CConfigStore.h"
#define GUCEF_CORE_CONFIGSTORE_H
#endif /* GUCEF_CORE_CONFIGSTORE_H ? */

#ifndef GUCEF_CORE_CCOREGLOBAL_H
#include "gucefCORE_CCoreGlobal.h"
#define GUCEF_CORE_CCOREGLOBAL_H
#endif /* GUCEF_CORE_CCOREGLOBAL_H ? */

#ifndef GUCEF_CORE_CUTF8STRING_H
#include "gucefCORE_CUtf8String.h"
#define GUCEF_CORE_CUTF8STRING_H
#endif /* GUCEF_CORE_CUTF8STRING_H ? */

#ifndef GUCEF_CORE_CJSONSYNTAXVALIDATOR_H
#include "gucefCORE_CJsonSyntaxValidator.h"
#define GUCEF_CORE_CJSONSYNTAXVALIDATOR_H
#endif /* GUCEF_CORE_CJSONSYNTAXVALIDATOR_H ? */

#include "gucefCORE_c_api_impl.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

using namespace ::GUCEF::CORE;

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

int
GUCEF_CORE_GucefMain( int argc       ,
                      char** argv    ,
                      int runAppBool )
{GUCEF_TRACE;

    GUCEF_SYSTEM_LOG( LOGLEVEL_NORMAL, "Invoking Main via C interface" );
    return CCoreGlobal::Instance()->GetApplication().main( argc, argv, runAppBool > 0 );
}

/*-------------------------------------------------------------------------*/

int
GUCEF_CORE_GucefLoadConfig( const char* configPath ,
                            const char* dataCodec  )
{GUCEF_TRACE;

    GUCEF_SYSTEM_LOG( LOGLEVEL_NORMAL, "Invoking LoadConfig via C interface" );

    CConfigStore& configStore = CCoreGlobal::Instance()->GetConfigStore();
    configStore.SetConfigFile( configPath );
    
    if ( 0 != dataCodec )
    {
        configStore.SetCodec( dataCodec );
    }

    if ( configStore.LoadConfig() )
    {
        return 1;
    }
    
    return 0;
}

/*-------------------------------------------------------------------------*/

int
GUCEF_CORE_GucefLoadPlugin( const char* pluginPath ,
                            const char* pluginType ,
                            const char* groupName  ,
                            int argc               ,
                            char** argv            )
{GUCEF_TRACE;

    GUCEF_SYSTEM_LOG( LOGLEVEL_NORMAL, "Invoking LoadPlugin via C interface" );

    CPluginMetaData pluginMetaData;
    pluginMetaData.SetLoaderLogicTypeName( "gucefLOADER" );
    pluginMetaData.SetPluginType( pluginType );

    CString path( pluginPath );
    pluginMetaData.SetModuleFilename( ExtractFilename( path ) );
    pluginMetaData.SetFullModulePath( path.CutChars( pluginMetaData.GetModuleFilename().Length(), false ) );

    CValueList pluginParams;
    pluginParams.SetMultiple( argc, argv );
    pluginMetaData.SetParams( pluginParams );

    if ( CCoreGlobal::Instance()->GetPluginControl().AddPluginMetaData( pluginMetaData ,
                                                                        groupName      ,
                                                                        true           ) )
    {
        GUCEF_SYSTEM_LOG( LOGLEVEL_NORMAL, "Successfully loaded plugin via C interface" );
        return 1;
    }
    GUCEF_ERROR_LOG( LOGLEVEL_NORMAL, "Failed to load plugin via C interface" );
    return 0;
}

/*-------------------------------------------------------------------------*/

void
GUCEF_CORE_GucefAddPluginDir( const char* pluginDir )
{GUCEF_TRACE;

    GUCEF_SYSTEM_LOG( LOGLEVEL_NORMAL, "Invoking AddPluginDir via C interface" );

    CString pluginDirStr( pluginDir );
    CCoreGlobal::Instance()->GetPluginControl().AddPluginDir( pluginDirStr );
}

/*-------------------------------------------------------------------------*/

void
GUCEF_CORE_GucefSetDefaultPluginLoaderLogicType( const char* defaultLoaderLogicType )
{GUCEF_TRACE;

    GUCEF_SYSTEM_LOG( LOGLEVEL_NORMAL, "Invoking SetDefaultPluginLoaderLogicType via C interface" );

    CString defaultLoaderLogicTypeStr( defaultLoaderLogicType );
    CCoreGlobal::Instance()->GetPluginControl().SetDefaultPluginLoadLogicType( defaultLoaderLogicTypeStr );
}

/*-------------------------------------------------------------------------*/

void
GUCEF_CORE_GucefLog( int logType     , 
                     int logLevel    , 
                     const char* msg )
{GUCEF_TRACE;

    TLogMsgType msgType = (TLogMsgType) logType;
    CCoreGlobal::Instance()->GetLogManager().Log( msgType, logLevel, msg );
}

/*-------------------------------------------------------------------------*/

int
GUCEF_CORE_GucefIsValidJson( const char* text       ,
                             UInt32 byteCount       ,
                             UInt32 maxNestingDepth ,
                             char* errorText        ,
                             UInt32 errorTextSize   )
{GUCEF_TRACE;

    CString error;
    const bool isValid = CJsonSyntaxValidator::IsValid( text, byteCount, maxNestingDepth, &error );
    if ( GUCEF_NULL != errorText && errorTextSize > 0 )
    {
        UInt32 length = error.ByteSize() > 0 ? error.ByteSize()-1 : 0;
        if ( length >= errorTextSize )
            length = errorTextSize-1;
        memcpy( errorText, error.C_String(), length );
        errorText[ length ] = '\0';
    }
    return isValid ? 1 : 0;
}

/*-------------------------------------------------------------------------*/

UInt32
GUCEF_CORE_GucefDecodeUtf8( const char* bytes ,
                            UInt32 byteCount  ,
                            UInt32* codePoint )
{GUCEF_TRACE;

    UInt32 decoded = 0;
    UInt32 size = 0;
    const bool isValid = CUtf8String::TryDecodeCodepoint( bytes, byteCount, decoded, size );
    if ( GUCEF_NULL != codePoint )
        *codePoint = decoded;
    return isValid ? size : 0;
}

/*-------------------------------------------------------------------------*/

void
GUCEF_CORE_LinkCApi( TGucefCoreCApi* cApi )
{GUCEF_TRACE;

    if ( GUCEF_NULL == cApi )
        return;

    cApi->Log = &GUCEF_CORE_GucefLog;
    cApi->SetDefaultPluginLoaderLogicType = &GUCEF_CORE_GucefSetDefaultPluginLoaderLogicType;
    cApi->AddPluginDir = &GUCEF_CORE_GucefAddPluginDir;
    cApi->LoadPlugin = &GUCEF_CORE_GucefLoadPlugin;
    cApi->LoadConfig = &GUCEF_CORE_GucefLoadConfig;
    cApi->IsValidJson = &GUCEF_CORE_GucefIsValidJson;
    cApi->DecodeUtf8 = &GUCEF_CORE_GucefDecodeUtf8;
}

/*-------------------------------------------------------------------------*/
