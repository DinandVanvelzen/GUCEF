/*
 *  assetpluginUNREAL: Reads the BSP model of a level and its model components from an editor package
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

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALMODELREADER_H
#include "assetpluginUNREAL_CUnrealModelReader.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALMODELREADER_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALMODELREADER_H ? */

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

CUnrealModelReader::CUnrealModelReader( void )
    : m_error()
    , m_notes()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

Int32
CUnrealModelReader::FindLevelModel( CUnrealPackage& package, UInt32 levelExport )
{GUCEF_TRACE;

    (void) package;
    (void) levelExport;
    return -1;
}

/*-------------------------------------------------------------------------*/

bool
CUnrealModelReader::Read( CUnrealPackage& package, UInt32 modelExport, CUnrealModel& out )
{GUCEF_TRACE;

    (void) package;
    (void) modelExport;
    (void) out;
    m_notes.clear();
    m_error = "Reading the BSP model is not implemented yet";
    return false;
}

/*-------------------------------------------------------------------------*/

bool
CUnrealModelReader::ReadComponent( CUnrealPackage& package, UInt32 modelComponentExport, CUnrealModel::SComponent& out )
{GUCEF_TRACE;

    (void) package;
    (void) modelComponentExport;
    (void) out;
    m_notes.clear();
    m_error = "Reading the BSP model component is not implemented yet";
    return false;
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CUnrealModelReader::GetError( void ) const
{GUCEF_TRACE;

    return m_error;
}

/*-------------------------------------------------------------------------*/

const CORE::CString::StringVector&
CUnrealModelReader::GetNotes( void ) const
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
