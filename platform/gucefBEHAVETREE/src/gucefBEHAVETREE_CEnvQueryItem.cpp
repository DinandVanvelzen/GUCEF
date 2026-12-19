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

#include "gucefBEHAVETREE_CEnvQueryItem.h"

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

CEnvQueryItem::CEnvQueryItem( void )
    : m_location()
    , m_objectId( 0 )
    , m_score( 0.0f )
    , m_valid( true )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CEnvQueryItem::CEnvQueryItem( const MATH::TFloat32Vector3D& location, const UInt64 objectId )
    : m_location( location )
    , m_objectId( objectId )
    , m_score( 0.0f )
    , m_valid( true )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

const MATH::TFloat32Vector3D&
CEnvQueryItem::GetLocation( void ) const
{GUCEF_TRACE;

    return m_location;
}

/*-------------------------------------------------------------------------*/

void
CEnvQueryItem::SetLocation( const MATH::TFloat32Vector3D& value )
{GUCEF_TRACE;

    m_location = value;
}

/*-------------------------------------------------------------------------*/

UInt64
CEnvQueryItem::GetObjectId( void ) const
{GUCEF_TRACE;

    return m_objectId;
}

/*-------------------------------------------------------------------------*/

void
CEnvQueryItem::SetObjectId( const UInt64 value )
{GUCEF_TRACE;

    m_objectId = value;
}

/*-------------------------------------------------------------------------*/

Float32
CEnvQueryItem::GetScore( void ) const
{GUCEF_TRACE;

    return m_score;
}

/*-------------------------------------------------------------------------*/

void
CEnvQueryItem::SetScore( const Float32 value )
{GUCEF_TRACE;

    m_score = value;
}

/*-------------------------------------------------------------------------*/

bool
CEnvQueryItem::IsValid( void ) const
{GUCEF_TRACE;

    return m_valid;
}

/*-------------------------------------------------------------------------*/

void
CEnvQueryItem::SetValid( const bool value )
{GUCEF_TRACE;

    m_valid = value;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace BEHAVETREE */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
