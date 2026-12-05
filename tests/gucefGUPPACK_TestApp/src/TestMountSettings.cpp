/*
 *  gucefGUPPACK_TestApp: GUCEF tests of the guppack library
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


#ifndef GUCEF_CORE_H
#include "gucefCORE.h"
#define GUCEF_CORE_H
#endif /* GUCEF_CORE_H ? */

#include "TestMountSettings.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/


/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CTestMountSettings::CTestMountSettings( void )
    : m_name()
    , m_path()
    , m_type()
    , m_mountPath()
    , m_writeable( false )
    , m_specific()
{GUCEF_TRACE;

}

void CTestMountSettings::SetArchiveName( const GUCEF::CORE::CString& name ) { m_name = name; }
const GUCEF::CORE::CString& CTestMountSettings::GetArchiveName( void ) const { return m_name; }
void CTestMountSettings::SetArchivePath( const GUCEF::CORE::CString& path ) { m_path = path; }
const GUCEF::CORE::CString& CTestMountSettings::GetArchivePath( void ) const { return m_path; }
void CTestMountSettings::SetArchiveType( const GUCEF::CORE::CString& type ) { m_type = type; }
const GUCEF::CORE::CString& CTestMountSettings::GetArchiveType( void ) const { return m_type; }
void CTestMountSettings::SetMountPath( const GUCEF::CORE::CString& path ) { m_mountPath = path; }
const GUCEF::CORE::CString& CTestMountSettings::GetMountPath( void ) const { return m_mountPath; }
void CTestMountSettings::SetWriteableRequested( bool writeable ) { m_writeable = writeable; }
bool CTestMountSettings::GetWriteableRequested( void ) const { return m_writeable; }
GUCEF::CORE::CValueList& CTestMountSettings::GetArchiveSpecificSettings( void ) { return m_specific; }
const GUCEF::CORE::CValueList& CTestMountSettings::GetArchiveSpecificSettings( void ) const { return m_specific; }

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/


/*-------------------------------------------------------------------------*/
