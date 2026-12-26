/*
 *  gucefDRN: GUCEF module providing RAD networking trough data replication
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

#include "gucefDRN_CDRNLeadershipBlock.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace DRN {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CDRNLeadershipBlock::CDRNLeadershipBlock( void )
    : m_userName()
    , m_block()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CDRNLeadershipBlock::Write( CDRNWireWriter& writer ) const
{GUCEF_TRACE;

    writer.WriteString( m_userName );
    writer.WriteSizedBytes( m_block.GetConstBufferPtr(), m_block.GetDataSize() );
}

/*-------------------------------------------------------------------------*/

bool
CDRNLeadershipBlock::Read( CDRNWireReader& reader )
{GUCEF_TRACE;

    if ( !CDRNLeadershipProtocol::ReadBoundedString( reader, m_userName, DRN_MAX_LEADERSHIP_NAME ) ||
         !CDRNLeadershipProtocol::ReadBoundedBytes( reader, m_block, DRN_MAX_CONTRIBUTION_BYTES ) )
        return false;
    return true;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace DRN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
