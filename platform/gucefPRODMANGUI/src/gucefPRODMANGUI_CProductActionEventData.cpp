/*
 *  gucefPRODMANGUI: GUCEF module providing the product forms of a launcher and updater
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

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#include "gucefPRODMANGUI_CProductActionEventData.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace PRODMANGUI {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CProductActionEventData::CProductActionEventData( void )
    : CORE::CICloneable()
    , m_productId()
    , m_action( PRODMAN::CProductStatus::PRODUCTACTION_INSTALL )
    , m_reason()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CProductActionEventData::CProductActionEventData( const CORE::CString& productId, PRODMAN::CProductStatus::TProductAction action, const CORE::CString& reason )
    : CORE::CICloneable()
    , m_productId( productId )
    , m_action( action )
    , m_reason( reason )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CProductActionEventData::CProductActionEventData( const CProductActionEventData& src )
    : CORE::CICloneable( src )
    , m_productId( src.m_productId )
    , m_action( src.m_action )
    , m_reason( src.m_reason )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CProductActionEventData::~CProductActionEventData()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CProductActionEventData&
CProductActionEventData::operator=( const CProductActionEventData& src )
{GUCEF_TRACE;

    if ( &src != this )
    {
        CORE::CICloneable::operator=( src );
        m_productId = src.m_productId;
        m_action = src.m_action;
        m_reason = src.m_reason;
    }
    return *this;
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CProductActionEventData::GetProductId( void ) const
{GUCEF_TRACE;

    return m_productId;
}

/*-------------------------------------------------------------------------*/

PRODMAN::CProductStatus::TProductAction
CProductActionEventData::GetAction( void ) const
{GUCEF_TRACE;

    return m_action;
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CProductActionEventData::GetReason( void ) const
{GUCEF_TRACE;

    return m_reason;
}

/*-------------------------------------------------------------------------*/

CORE::CICloneable*
CProductActionEventData::Clone( void ) const
{GUCEF_TRACE;

    return GUCEF_NEW CProductActionEventData( *this );
}

/*-------------------------------------------------------------------------*/

const char*
CProductActionEventData::GetCloneableTypeName( void ) const
{GUCEF_TRACE;

    return CloneableTypeName();
}

/*-------------------------------------------------------------------------*/

const char*
CProductActionEventData::CloneableTypeName( void )
{GUCEF_TRACE;

    return "GUCEF::PRODMANGUI::CProductActionEventData";
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace PRODMANGUI */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
