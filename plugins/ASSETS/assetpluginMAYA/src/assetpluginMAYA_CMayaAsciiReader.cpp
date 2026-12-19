/*
 *  assetpluginMAYA: CMayaAsciiReader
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

#ifndef GUCEF_ASSETPLUGIN_MAYA_CMAYASTATEMENT_H
#include "assetpluginMAYA_CMayaStatement.h"
#define GUCEF_ASSETPLUGIN_MAYA_CMAYASTATEMENT_H
#endif /* GUCEF_ASSETPLUGIN_MAYA_CMAYASTATEMENT_H ? */

#ifndef GUCEF_ASSETPLUGIN_MAYA_CMAYASTATEMENTREADER_H
#include "assetpluginMAYA_CMayaStatementReader.h"
#define GUCEF_ASSETPLUGIN_MAYA_CMAYASTATEMENTREADER_H
#endif /* GUCEF_ASSETPLUGIN_MAYA_CMAYASTATEMENTREADER_H ? */

#ifndef GUCEF_ASSETPLUGIN_MAYA_CMAYACOMMANDEXECUTOR_H
#include "assetpluginMAYA_CMayaCommandExecutor.h"
#define GUCEF_ASSETPLUGIN_MAYA_CMAYACOMMANDEXECUTOR_H
#endif /* GUCEF_ASSETPLUGIN_MAYA_CMAYACOMMANDEXECUTOR_H ? */

#include <string.h>

#include "assetpluginMAYA_CMayaAsciiReader.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETPLUGIN {
namespace MAYA {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CMayaAsciiReader::CMayaAsciiReader( CMayaScene& scene, ASSETCONVERTER::CConversionReport& report, const CORE::CString& sourcePath )
    : m_scene( scene )
    , m_report( report )
    , m_sourcePath( sourcePath )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CMayaAsciiReader::~CMayaAsciiReader()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CMayaAsciiReader::ReadVersion( const CORE::CString& comment )
{GUCEF_TRACE;

    // "Maya ASCII 2020 scene": the version is the word after "ASCII"
    const char* chars = comment.C_String();
    const char* marker = GUCEF_NULL != chars ? strstr( chars, "Maya ASCII" ) : GUCEF_NULL;
    if ( GUCEF_NULL == marker )
        return;
    marker += 10;
    while ( ' ' == *marker )
        ++marker;
    const char* end = marker;
    while ( '\0' != *end && ' ' != *end && '\r' != *end && '\n' != *end )
        ++end;
    if ( end > marker )
        m_scene.SetVersion( CORE::CString( marker, (UInt32) ( end - marker ) ) );
}

/*-------------------------------------------------------------------------*/

bool
CMayaAsciiReader::Read( const char* data, UInt64 size )
{GUCEF_TRACE;

    CMayaCommandExecutor executor( m_scene, m_report, m_sourcePath );
    CMayaStatementReader reader( data, size );
    CMayaStatement statement;
    bool versionRead = false;
    bool cutOff = false;
    while ( reader.Next( statement ) )
    {
        if ( !versionRead )
        {
            ReadVersion( reader.GetFirstComment() );
            versionRead = true;
        }
        if ( !reader.IsTerminated() )
        {
            cutOff = true;
            break;
        }
        executor.Execute( statement );
    }
    if ( !versionRead )
        ReadVersion( reader.GetFirstComment() );
    if ( cutOff )
        m_report.AddWarning( "maya", m_sourcePath, "the file ends in the middle of a command: that command is not executed" );
    executor.Finish();
    return executor.GetExecutedCount() > 0;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace MAYA */
}; /* namespace ASSETPLUGIN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
