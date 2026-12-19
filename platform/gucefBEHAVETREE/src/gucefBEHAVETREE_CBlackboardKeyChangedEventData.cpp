/*
 *  GUCEF module providing artificial intelligence: blackboards, behavior trees and environment queries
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

#include "gucefBEHAVETREE_CBlackboardKeyChangedEventData.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace BEHAVETREE {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CBlackboardKeyChangedEventData::CBlackboardKeyChangedEventData( const CString& keyName, const UInt32 keyIndex, const bool isSet )
    : CORE::CICloneable()
    , m_keyName( keyName )
    , m_keyIndex( keyIndex )
    , m_isSet( isSet )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CBlackboardKeyChangedEventData::CBlackboardKeyChangedEventData( const CBlackboardKeyChangedEventData& src )
    : CORE::CICloneable( src )
    , m_keyName( src.m_keyName )
    , m_keyIndex( src.m_keyIndex )
    , m_isSet( src.m_isSet )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CBlackboardKeyChangedEventData::~CBlackboardKeyChangedEventData()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

const CString&
CBlackboardKeyChangedEventData::GetKeyName( void ) const
{GUCEF_TRACE;

    return m_keyName;
}

/*-------------------------------------------------------------------------*/

UInt32
CBlackboardKeyChangedEventData::GetKeyIndex( void ) const
{GUCEF_TRACE;

    return m_keyIndex;
}

/*-------------------------------------------------------------------------*/

bool
CBlackboardKeyChangedEventData::IsSet( void ) const
{GUCEF_TRACE;

    return m_isSet;
}

/*-------------------------------------------------------------------------*/

CORE::CICloneable*
CBlackboardKeyChangedEventData::Clone( void ) const
{GUCEF_TRACE;

    return GUCEF_NEW CBlackboardKeyChangedEventData( *this );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace BEHAVETREE */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
