/*
 *  assetpluginMAYA: CMayaConnection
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

#include "assetpluginMAYA_CMayaConnection.h"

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

CMayaConnection::CMayaConnection( void )
    : m_sourceNode( -1 )
    , m_sourceKey()
    , m_sourceIndex( -1 )
    , m_destinationNode( -1 )
    , m_destinationKey()
    , m_destinationIndex( -1 )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CMayaConnection::CMayaConnection( Int32 sourceNode, const CORE::CString& sourceKey, Int32 sourceIndex, Int32 destinationNode, const CORE::CString& destinationKey, Int32 destinationIndex )
    : m_sourceNode( sourceNode )
    , m_sourceKey( sourceKey )
    , m_sourceIndex( sourceIndex )
    , m_destinationNode( destinationNode )
    , m_destinationKey( destinationKey )
    , m_destinationIndex( destinationIndex )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CMayaConnection::~CMayaConnection()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

Int32 CMayaConnection::GetSourceNode( void ) const {GUCEF_TRACE; return m_sourceNode; }
const CORE::CString& CMayaConnection::GetSourceKey( void ) const {GUCEF_TRACE; return m_sourceKey; }
Int32 CMayaConnection::GetSourceIndex( void ) const {GUCEF_TRACE; return m_sourceIndex; }
Int32 CMayaConnection::GetDestinationNode( void ) const {GUCEF_TRACE; return m_destinationNode; }
const CORE::CString& CMayaConnection::GetDestinationKey( void ) const {GUCEF_TRACE; return m_destinationKey; }
Int32 CMayaConnection::GetDestinationIndex( void ) const {GUCEF_TRACE; return m_destinationIndex; }

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace MAYA */
}; /* namespace ASSETPLUGIN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
