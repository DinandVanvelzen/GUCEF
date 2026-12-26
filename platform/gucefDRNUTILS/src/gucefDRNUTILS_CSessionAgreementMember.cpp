/*
 *  gucefDRNUTILS: GUCEF module providing remote view and control of job schedulers and the task manager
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

#ifndef GUCEF_DRNUTILS_CSESSIONAGREEMENT_H
#include "gucefDRNUTILS_CSessionAgreement.h"
#define GUCEF_DRNUTILS_CSESSIONAGREEMENT_H
#endif /* GUCEF_DRNUTILS_CSESSIONAGREEMENT_H ? */

#include "gucefDRNUTILS_CSessionAgreementMember.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace DRNUTILS {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CSessionAgreementMember::CSessionAgreementMember( void )
    : peerId( 0 )
    , grid( GUCEF_NULL )
    , updateTick( 0 )
    , isComplete( false )
    , isValid( true )
    , values()
    , digest()
    , state( MEMBERSTATE_WAITING )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CSessionAgreementMember::Clear( void )
{GUCEF_TRACE;

    grid = GUCEF_NULL;
    updateTick = 0;
    isComplete = false;
    isValid = true;
    values.clear();
    digest.Clear();
}

/*-------------------------------------------------------------------------*/

void
CSessionAgreementMember::ReadGrid( const DRN::CDRNDataGrid& source )
{GUCEF_TRACE;

    if ( grid == &source && updateTick == source.GetUpdateTick() )
        return;
    Clear();
    grid = &source;
    updateTick = source.GetUpdateTick();
    if ( !source.IsSnapshotComplete() )
    {
        grid = GUCEF_NULL;      // look again, whatever the tick says
        return;
    }

    // the sender is another machine: nothing is taken over that is beyond the limits
    CORE::CString publishedDigest;
    const UInt32 slotCount = source.GetKeyCount();
    if ( slotCount > CSessionAgreement::MaxValueCount + 1 )
    {
        isValid = false;
        return;
    }
    GUCEF::vector< CORE::CVariant > keys;
    source.GetKeys( keys );
    for ( size_t i=0; i<keys.size(); ++i )
    {
        CORE::CVariant value;
        if ( !source.GetValue( keys[ i ], value ) )
            continue;           // a key without a value yet: the digest tells
        CORE::CString keyText;
        CORE::CString valueText;
        if ( keys[ i ].IsString() && value.IsString() )
        {
            keyText = keys[ i ].AsString();
            valueText = value.AsString();
        }
        if ( keyText == CSessionAgreement::DigestKey )
            publishedDigest = valueText;
        else
        if ( value.IsString() && CSessionAgreement::IsValueAllowed( keyText, valueText ) )
            values[ keyText ] = valueText;
        else
        {
            values.clear();
            isValid = false;
            return;
        }
    }
    digest = CSessionAgreement::MakeDigest( values );
    // the changes of one publication can come in parts
    isComplete = digest == publishedDigest;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace DRNUTILS */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
