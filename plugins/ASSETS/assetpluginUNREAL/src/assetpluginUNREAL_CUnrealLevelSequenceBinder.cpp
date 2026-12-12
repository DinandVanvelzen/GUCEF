/*
 *  assetpluginUNREAL: Binds the objects of a level sequence to the nodes of the level that is being converted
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

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALLEVELSEQUENCEBINDER_H
#include "assetpluginUNREAL_CUnrealLevelSequenceBinder.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALLEVELSEQUENCEBINDER_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALLEVELSEQUENCEBINDER_H ? */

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

CUnrealLevelSequenceBinder::CUnrealLevelSequenceBinder( void )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CUnrealLevelSequenceBinder::~CUnrealLevelSequenceBinder()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CUnrealLevelSequenceBinder::AddWorld( const CORE::CString& worldPath )
{GUCEF_TRACE;

    (void) worldPath;
}

/*-------------------------------------------------------------------------*/

void
CUnrealLevelSequenceBinder::AddActor( const CORE::CString& worldPath, const CORE::CString& exportName, UInt32 node )
{GUCEF_TRACE;

    (void) worldPath;
    (void) exportName;
    (void) node;
}

/*-------------------------------------------------------------------------*/

void
CUnrealLevelSequenceBinder::AddComponent( UInt32 actorNode, const CORE::CString& componentName, UInt32 node )
{GUCEF_TRACE;

    (void) actorNode;
    (void) componentName;
    (void) node;
}

/*-------------------------------------------------------------------------*/

UInt32
CUnrealLevelSequenceBinder::ReadBindingOverrides( const CORE::CDataNode& actorProperties )
{GUCEF_TRACE;

    (void) actorProperties;
    return 0;
}

/*-------------------------------------------------------------------------*/

bool
CUnrealLevelSequenceBinder::ReadPlaybackSettings( const CORE::CDataNode& actorProperties, ASSETCONVERTER::CAssetSequence& sequence )
{GUCEF_TRACE;

    (void) actorProperties;
    (void) sequence;
    return false;
}

/*-------------------------------------------------------------------------*/

bool
CUnrealLevelSequenceBinder::BindActor( const CORE::CString& objectPath, GUCEF::vector< UInt32 >& nodes )
{GUCEF_TRACE;

    (void) objectPath;
    (void) nodes;
    return false;
}

/*-------------------------------------------------------------------------*/

bool
CUnrealLevelSequenceBinder::BindComponent( UInt32 actorNode, const CORE::CString& componentName, UInt32& node )
{GUCEF_TRACE;

    (void) actorNode;
    (void) componentName;
    (void) node;
    return false;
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
