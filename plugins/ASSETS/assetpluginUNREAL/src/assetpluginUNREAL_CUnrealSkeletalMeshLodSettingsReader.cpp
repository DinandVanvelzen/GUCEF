/*
 *  assetpluginUNREAL: Reads a SkeletalMeshLODSettings export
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

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALSKELETALMESHLODSETTINGSREADER_H
#include "assetpluginUNREAL_CUnrealSkeletalMeshLodSettingsReader.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALSKELETALMESHLODSETTINGSREADER_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALSKELETALMESHLODSETTINGSREADER_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETPLUGIN {
namespace UNREAL {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CUnrealSkeletalMeshLodSettingsReader::CUnrealSkeletalMeshLodSettingsReader( void )
    : m_error()
    , m_notes()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

bool
CUnrealSkeletalMeshLodSettingsReader::Read( CUnrealPackage& package, UInt32 exportIndex, CORE::CDataNode& out )
{GUCEF_TRACE;

    (void) package;
    (void) exportIndex;
    (void) out;
    m_notes.clear();
    m_error = "Reading the LOD settings is not implemented yet";
    return false;
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CUnrealSkeletalMeshLodSettingsReader::GetError( void ) const
{GUCEF_TRACE;

    return m_error;
}

/*-------------------------------------------------------------------------*/

const CORE::CString::StringVector&
CUnrealSkeletalMeshLodSettingsReader::GetNotes( void ) const
{GUCEF_TRACE;

    return m_notes;
}

/*-------------------------------------------------------------------------*/

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace UNREAL */
}; /* namespace ASSETPLUGIN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
